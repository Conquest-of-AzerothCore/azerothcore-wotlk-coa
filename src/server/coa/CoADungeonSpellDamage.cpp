/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "CoADungeonSpellDamage.h"
#include "CoADungeonTuningPolicy.h"
#include "Config.h"
#include "Creature.h"
#include "DatabaseEnv.h"
#include "Field.h"
#include "QueryResult.h"
#include "Log.h"
#include "Map.h"
#include "SpellInfo.h"
#include "UnitScript.h"
#include "WorldScript.h"
#include <algorithm>
#include <atomic>
#include <map>
#include <mutex>
#include <optional>
#include <unordered_map>
#include <unordered_set>

namespace
{
    std::unordered_map<uint32, float> Multipliers;
    std::unordered_set<uint32> Bosses;
    std::unordered_map<uint32, float> CreatureMultipliers;
    std::map<std::pair<uint32, uint32>, float> CreatureSpellMultipliers;
    std::unordered_map<uint32, float> HealShares;

    constexpr int32 DefaultTrashCapHeroic = 460;
    constexpr int32 DefaultTrashCapMythic = 600;

    std::mutex CapLock;
    int32 ConfiguredTrashCapHeroic = DefaultTrashCapHeroic;
    int32 ConfiguredTrashCapMythic = DefaultTrashCapMythic;
    std::optional<DungeonSpellDamage::TrashCaps> OverrideTrashCaps;
    std::atomic<int32> ActiveTrashCapHeroic{ DefaultTrashCapHeroic };
    std::atomic<int32> ActiveTrashCapMythic{ DefaultTrashCapMythic };

    void PublishTrashCaps()
    {
        ActiveTrashCapHeroic = OverrideTrashCaps && OverrideTrashCaps->heroic
            ? DungeonTuning::ClampTrashSpellCap(*OverrideTrashCaps->heroic)
            : ConfiguredTrashCapHeroic;
        ActiveTrashCapMythic = OverrideTrashCaps && OverrideTrashCaps->mythic
            ? DungeonTuning::ClampTrashSpellCap(*OverrideTrashCaps->mythic)
            : ConfiguredTrashCapMythic;
    }

    int32 TrashCap(Unit const* attacker, SpellInfo const* spellInfo)
    {
        if (!attacker || !spellInfo || Multipliers.count(spellInfo->Id))
            return 0;
        Creature const* creature = attacker->ToCreature();
        if (!creature || creature->GetCharmerOrOwnerPlayerOrPlayerItself() || creature->IsSummon() || Bosses.count(creature->GetEntry()))
            return 0;
        Map const* map = creature->GetMap();
        if (!map || !map->IsNonRaidDungeon() || map->GetDifficulty() == DUNGEON_DIFFICULTY_NORMAL)
            return 0;
        return map->GetDifficulty() == DUNGEON_DIFFICULTY_HEROIC
            ? ActiveTrashCapHeroic.load()
            : ActiveTrashCapMythic.load();
    }

    float Multiplier(Unit const* attacker, SpellInfo const* spellInfo)
    {
        if (Multipliers.empty() || !attacker || !spellInfo)
            return 1.0f;
        Creature const* creature = attacker->ToCreature();
        if (!creature || creature->GetCharmerOrOwnerPlayerOrPlayerItself())
            return 1.0f;
        Map const* map = creature->GetMap();
        if (!map || !map->IsDungeon() || map->GetDifficulty() == DUNGEON_DIFFICULTY_NORMAL)
            return 1.0f;
        auto itr = Multipliers.find(spellInfo->Id);
        return itr == Multipliers.end() ? 1.0f : itr->second;
    }

    float CreatureMultiplier(Unit const* attacker, SpellInfo const* spellInfo = nullptr)
    {
        if ((CreatureMultipliers.empty() && CreatureSpellMultipliers.empty()) || !attacker)
            return 1.0f;
        Creature const* creature = attacker->ToCreature();
        if (!creature || creature->IsControlledByPlayer())
            return 1.0f;
        Map const* map = creature->GetMap();
        if (!map || !map->IsDungeon())
            return 1.0f;
        auto itr = CreatureMultipliers.find(creature->GetEntry());
        float multiplier = itr == CreatureMultipliers.end() ? 1.0f : itr->second;
        if (spellInfo)
            if (auto spell = CreatureSpellMultipliers.find({ creature->GetEntry(), spellInfo->Id });
                spell != CreatureSpellMultipliers.end())
                multiplier *= spell->second;
        return multiplier;
    }
}

class CoADungeonSpellDamageWorld final : public WorldScript
{
public:
    CoADungeonSpellDamageWorld() : WorldScript("CoADungeonSpellDamageWorld",
        { WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_AFTER_CONFIG_LOAD }) { }

    void OnAfterConfigLoad(bool) override
    {
        int32 const heroic = DungeonTuning::ClampTrashSpellCap(
            sConfigMgr->GetOption<int32>("CoA.DungeonDifficulty.Heroic.TrashSpellCap", DefaultTrashCapHeroic));
        int32 const mythic = DungeonTuning::ClampTrashSpellCap(
            sConfigMgr->GetOption<int32>("CoA.DungeonDifficulty.Mythic.TrashSpellCap", DefaultTrashCapMythic));
        {
            std::lock_guard<std::mutex> guard(CapLock);
            ConfiguredTrashCapHeroic = heroic;
            ConfiguredTrashCapMythic = mythic;
            PublishTrashCaps();
        }
        LOG_INFO("server.loading", ">> CoA dungeon trash spell caps: Heroic {}, Mythic {} (0 = off)", heroic, mythic);
    }

    void OnStartup() override
    {
        Multipliers.clear();
        if (QueryResult result = WorldDatabase.Query("SELECT spell_id, multiplier FROM coa_dungeon_spell_damage"))
        {
            do
            {
                Field* fields = result->Fetch();
                Multipliers[fields[0].Get<uint32>()] = fields[1].Get<float>();
            } while (result->NextRow());
        }
        LOG_INFO("server.loading", ">> Loaded {} CoA dungeon spell damage multipliers", Multipliers.size());
        Bosses.clear();
        if (QueryResult result = WorldDatabase.Query("SELECT entry FROM coa_dungeon_bosses"))
        {
            do
            {
                Bosses.insert(result->Fetch()[0].Get<uint32>());
            } while (result->NextRow());
        }
        LOG_INFO("server.loading", ">> Loaded {} CoA dungeon boss entries (trash spell cap exempt)", Bosses.size());
        CreatureMultipliers.clear();
        CreatureSpellMultipliers.clear();
        if (PreparedQueryResult result = WorldDatabase.Query(WorldDatabase.GetPreparedStatement(WORLD_SEL_COA_DUNGEON_CREATURE_DAMAGE)))
        {
            do
            {
                Field* fields = result->Fetch();
                uint32 const entry = fields[0].Get<uint32>();
                if (uint32 const spellId = fields[1].Get<uint32>())
                    CreatureSpellMultipliers[{ entry, spellId }] = fields[2].Get<float>();
                else
                    CreatureMultipliers[entry] = fields[2].Get<float>();
            } while (result->NextRow());
        }
        LOG_INFO("server.loading", ">> Loaded {} CoA dungeon creature damage multipliers",
            CreatureMultipliers.size() + CreatureSpellMultipliers.size());
        HealShares.clear();
        if (QueryResult result = WorldDatabase.Query("SELECT entry, heal_pct FROM coa_dungeon_creature_heal"))
        {
            do
            {
                Field* fields = result->Fetch();
                HealShares[fields[0].Get<uint32>()] = fields[1].Get<float>();
            } while (result->NextRow());
        }
        LOG_INFO("server.loading", ">> Loaded {} CoA dungeon creature heal shares", HealShares.size());
    }
};

class CoADungeonSpellDamage final : public UnitScript
{
public:
    CoADungeonSpellDamage() : UnitScript("CoADungeonSpellDamage", true,
        { UNITHOOK_MODIFY_SPELL_DAMAGE_TAKEN, UNITHOOK_MODIFY_PERIODIC_DAMAGE_AURAS_TICK, UNITHOOK_MODIFY_MELEE_DAMAGE, UNITHOOK_MODIFY_HEAL_RECEIVED }) { }

    void ModifyHealReceived(Unit* healer, Unit* receiver, uint32& gain, SpellInfo const*) override
    {
        if (HealShares.empty() || !healer || !receiver)
            return;
        Creature const* creature = healer->ToCreature();
        if (!creature || creature->GetCharmerOrOwnerPlayerOrPlayerItself() || !creature->GetMap() || !creature->GetMap()->IsDungeon())
            return;
        auto itr = HealShares.find(creature->GetEntry());
        if (itr == HealShares.end())
            return;
        gain = uint32(receiver->GetMaxHealth() * itr->second);
    }

    void ModifyMeleeDamage(Unit*, Unit* attacker, uint32& damage) override
    {
        if (float multiplier = CreatureMultiplier(attacker); multiplier != 1.0f)
            damage = uint32(damage * multiplier);
    }

    void ModifySpellDamageTaken(Unit*, Unit* attacker, int32& damage, SpellInfo const* spellInfo) override
    {
        if (float multiplier = Multiplier(attacker, spellInfo) * CreatureMultiplier(attacker, spellInfo);
            multiplier != 1.0f)
            damage = int32(damage * multiplier);
        if (int32 cap = TrashCap(attacker, spellInfo); cap && damage > cap)
            damage = cap + (damage - cap) / 20;
    }

    void ModifyPeriodicDamageAurasTick(Unit*, Unit* attacker, uint32& damage, SpellInfo const* spellInfo) override
    {
        if (float multiplier = Multiplier(attacker, spellInfo) * CreatureMultiplier(attacker, spellInfo);
            multiplier != 1.0f)
            damage = uint32(damage * multiplier);
    }
};

DungeonSpellDamage::TestOverride::TestOverride(TrashCaps const& caps)
{
    std::lock_guard<std::mutex> guard(CapLock);
    OverrideTrashCaps = caps;
    PublishTrashCaps();
}

DungeonSpellDamage::TestOverride::~TestOverride()
{
    std::lock_guard<std::mutex> guard(CapLock);
    OverrideTrashCaps.reset();
    PublishTrashCaps();
}

bool DungeonSpellDamage::IsDungeonBossEntry(std::uint32_t entry)
{
    return Bosses.count(entry) != 0;
}

void AddSC_CoADungeonSpellDamage()
{
    new CoADungeonSpellDamageWorld();
    new CoADungeonSpellDamage();
}
