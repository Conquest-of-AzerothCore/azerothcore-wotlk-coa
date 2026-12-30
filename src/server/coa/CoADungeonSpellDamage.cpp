/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "CoADungeonSpellDamage.h"
#include "CoAShareDamage.h"
#include "CoADungeonTuningPolicy.h"
#include "CoAFierceBlow.h"
#include "Config.h"
#include "Creature.h"
#include "DatabaseEnv.h"
#include "DungeonMode.h"
#include "Field.h"
#include "QueryResult.h"
#include "Log.h"
#include "Map.h"
#include "Player.h"
#include "SpellAuraDefines.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include "UnitScript.h"
#include "WorldScript.h"
#include <algorithm>
#include <atomic>
#include <map>
#include <mutex>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace
{
    std::unordered_map<uint32, float> Multipliers;
    std::unordered_set<uint32> Bosses;
    struct ModeMultiplier
    {
        uint8 modes = DungeonMode::All;
        float multiplier = 1.0f;
    };

    std::unordered_map<uint32, std::vector<ModeMultiplier>> CreatureMultipliers;
    std::map<std::pair<uint32, uint32>, std::vector<ModeMultiplier>> CreatureSpellMultipliers;
    std::unordered_map<uint32, float> HealShares;

    constexpr int32 DefaultTrashCapHeroic = 460;
    constexpr int32 DefaultTrashCapMythic = 600;

    std::mutex SettingLock;
    int32 ConfiguredTrashCapHeroic = DefaultTrashCapHeroic;
    int32 ConfiguredTrashCapMythic = DefaultTrashCapMythic;
    bool ConfiguredBossSpellHealthScaling = true;
    DungeonSpellDamage::SettingOverrides Overrides;
    std::atomic<int32> ActiveTrashCapHeroic{ DefaultTrashCapHeroic };
    std::atomic<int32> ActiveTrashCapMythic{ DefaultTrashCapMythic };
    std::atomic<bool> ActiveBossSpellHealthScaling{ true };

    void PublishSettings()
    {
        ActiveTrashCapHeroic = Overrides.heroicTrashCap
            ? DungeonTuning::ClampTrashSpellCap(*Overrides.heroicTrashCap)
            : ConfiguredTrashCapHeroic;
        ActiveTrashCapMythic = Overrides.mythicTrashCap
            ? DungeonTuning::ClampTrashSpellCap(*Overrides.mythicTrashCap)
            : ConfiguredTrashCapMythic;
        ActiveBossSpellHealthScaling = Overrides.bossSpellHealthScaling.value_or(ConfiguredBossSpellHealthScaling);
    }

    int32 TrashCap(Unit const* attacker, SpellInfo const* spellInfo)
    {
        if (!attacker || !spellInfo || Multipliers.count(spellInfo->Id) || CoAFierceBlowSpell::Is(spellInfo))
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

    std::atomic<uint32 (*)(Map*)> KeystoneLevelSource{ nullptr };

    constexpr uint32 MapVaultsOfInquisition = 936;
    constexpr uint32 MapRoadToDeOtherSide = 937;
    constexpr float ReferenceHealth = 6000.0f;
    constexpr float HighestReferenceHealth = 20000.0f;

    float GrownBossSpell(Unit const* target, Unit const* attacker, SpellInfo const* spellInfo, float damage)
    {
        if (!spellInfo || DungeonSpellDamage::IsHealthShare(spellInfo)
            || !DungeonSpellDamage::IsMythicBossSpell(target, attacker, spellInfo))
            return damage;
        float const cap = CoADamage::SpreadDebuff(spellInfo->Id)
            ? DungeonSpellDamage::KeystoneHitCap / CoADamage::SpreadTicks : DungeonSpellDamage::KeystoneHitCap;
        return DungeonSpellDamage::GrowWithKeystone(attacker, target, damage, cap);
    }

    float ForMode(std::vector<ModeMultiplier> const& rows, uint8 mode)
    {
        for (ModeMultiplier const& row : rows)
            if (DungeonMode::Allows(row.modes, mode))
                return row.multiplier;
        return 1.0f;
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
        uint8 const mode = DungeonMode::Of(map);
        auto itr = CreatureMultipliers.find(creature->GetEntry());
        float multiplier = itr == CreatureMultipliers.end() ? 1.0f : ForMode(itr->second, mode);
        if (spellInfo)
            if (auto spell = CreatureSpellMultipliers.find({ creature->GetEntry(), spellInfo->Id });
                spell != CreatureSpellMultipliers.end())
                multiplier *= ForMode(spell->second, mode);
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
        bool const bossScaling =
            sConfigMgr->GetOption<bool>("CoA.DungeonDifficulty.Mythic.BossSpellHealthScaling", true);
        {
            std::lock_guard<std::mutex> guard(SettingLock);
            ConfiguredTrashCapHeroic = heroic;
            ConfiguredTrashCapMythic = mythic;
            ConfiguredBossSpellHealthScaling = bossScaling;
            PublishSettings();
        }
        LOG_INFO("server.loading", ">> CoA dungeon trash spell caps: Heroic {}, Mythic {} (0 = off)", heroic, mythic);
        LOG_INFO("server.loading", ">> CoA Mythic boss spell health scaling: {}", bossScaling ? "on" : "off");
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
        uint32 creatureRows = 0;
        if (PreparedQueryResult result = WorldDatabase.Query(WorldDatabase.GetPreparedStatement(WORLD_SEL_COA_DUNGEON_CREATURE_DAMAGE)))
        {
            do
            {
                Field* fields = result->Fetch();
                uint32 const entry = fields[0].Get<uint32>();
                uint32 const spellId = fields[1].Get<uint32>();
                ModeMultiplier row{ fields[3].Get<uint8>(), fields[2].Get<float>() };
                if (!DungeonMode::IsValid(row.modes))
                {
                    LOG_ERROR("sql.sql", "coa_dungeon_creature_damage entry {} spell {} has invalid modes {}, using all modes",
                        entry, spellId, row.modes);
                    row.modes = DungeonMode::All;
                }
                if (spellId)
                    CreatureSpellMultipliers[{ entry, spellId }].push_back(row);
                else
                    CreatureMultipliers[entry].push_back(row);
                ++creatureRows;
            } while (result->NextRow());
        }
        LOG_INFO("server.loading", ">> Loaded {} CoA dungeon creature damage multipliers", creatureRows);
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

    void ModifySpellDamageTaken(Unit* target, Unit* attacker, int32& damage, SpellInfo const* spellInfo) override
    {
        float multiplier = Multiplier(attacker, spellInfo) * CreatureMultiplier(attacker, spellInfo);
        if (!DungeonSpellDamage::IsHealthShare(spellInfo))
            multiplier *= DungeonSpellDamage::HealthFactor(target, attacker, spellInfo);
        float const dealt = GrownBossSpell(target, attacker, spellInfo, damage * multiplier);
        if (dealt != float(damage))
            damage = int32(dealt);
        if (int32 cap = TrashCap(attacker, spellInfo); cap && damage > cap)
            damage = cap + (damage - cap) / 20;
    }

    void ModifyPeriodicDamageAurasTick(
        Unit* target, Unit* attacker, uint32& damage, SpellInfo const* spellInfo) override
    {
        float multiplier = Multiplier(attacker, spellInfo) * CreatureMultiplier(attacker, spellInfo);
        if (spellInfo && !spellInfo->HasAura(SPELL_AURA_PERIODIC_DAMAGE_PERCENT))
            multiplier *= DungeonSpellDamage::HealthFactor(target, attacker, spellInfo);
        float const dealt = GrownBossSpell(target, attacker, spellInfo, damage * multiplier);
        if (dealt != float(damage))
            damage = uint32(dealt);
    }
};

DungeonSpellDamage::TestOverride::TestOverride(SettingOverrides const& overrides)
{
    std::lock_guard<std::mutex> guard(SettingLock);
    Overrides = overrides;
    PublishSettings();
}

DungeonSpellDamage::TestOverride::~TestOverride()
{
    std::lock_guard<std::mutex> guard(SettingLock);
    Overrides = {};
    PublishSettings();
}

void DungeonSpellDamage::TestOverride::SetBossSpellHealthScaling(bool enabled)
{
    std::lock_guard<std::mutex> guard(SettingLock);
    Overrides.bossSpellHealthScaling = enabled;
    PublishSettings();
}

bool DungeonSpellDamage::BossSpellHealthScaling()
{
    return ActiveBossSpellHealthScaling;
}

bool DungeonSpellDamage::IsDungeonBossEntry(std::uint32_t entry)
{
    return Bosses.count(entry) != 0;
}

bool DungeonSpellDamage::IsHealthShare(SpellInfo const* spellInfo)
{
    if (!spellInfo)
        return false;
    for (SpellEffectInfo const& effect : spellInfo->Effects)
        if (effect.Effect == 174 && effect.MiscValue != 1)
            return true;
    return false;
}

Creature const* DungeonSpellDamage::MythicBossBehind(Unit const* attacker)
{
    Creature const* creature = attacker ? attacker->ToCreature() : nullptr;
    if (!creature || creature->IsControlledByPlayer())
        return nullptr;
    Map const* map = creature->FindMap();
    if (!map || !map->IsNonRaidDungeon() || map->GetDifficulty() != DUNGEON_DIFFICULTY_EPIC
        || map->GetId() == MapVaultsOfInquisition || map->GetId() == MapRoadToDeOtherSide)
        return nullptr;
    if (Bosses.count(creature->GetEntry()))
        return creature;
    TempSummon const* summon = creature->ToTempSummon();
    Unit const* summoner = summon ? summon->GetSummonerUnit() : nullptr;
    Creature const* boss = summoner ? summoner->ToCreature() : nullptr;
    return boss && Bosses.count(boss->GetEntry()) ? boss : nullptr;
}

bool DungeonSpellDamage::IsMythicBossSpell(Unit const* target, Unit const* attacker, SpellInfo const* spellInfo)
{
    return !CoAFierceBlowSpell::Is(spellInfo) && BossSpellHealthScaling() && target && target->IsPlayer()
        && MythicBossBehind(attacker);
}

float DungeonSpellDamage::HealthFactor(Unit const* target, Unit const* attacker, SpellInfo const* spellInfo)
{
    if (!IsMythicBossSpell(target, attacker, spellInfo) || MythicBossBehind(attacker)->GetVictim() == target)
        return 1.0f;
    return std::min(float(target->GetMaxHealth()), HighestReferenceHealth) / ReferenceHealth;
}

void DungeonSpellDamage::SetKeystoneLevelSource(std::uint32_t (*source)(Map*))
{
    KeystoneLevelSource = source;
}

float DungeonSpellDamage::GrowWithKeystone(Unit const* attacker, Unit const* target, float damage, float cap)
{
    uint32 (*source)(Map*) = KeystoneLevelSource;
    Map* map = attacker ? attacker->FindMap() : nullptr;
    if (!BossSpellHealthScaling() || !source || !map || !target || damage <= 0.0f)
        return damage;
    uint32 const level = source(map);
    if (!level)
        return damage;
    float const grown = damage * (1.0f + KeystoneGrowthPerLevel * float(level));
    return std::max(damage, std::min(grown, float(target->GetMaxHealth()) * cap));
}

void AddSC_CoADungeonSpellDamage()
{
    new CoADungeonSpellDamageWorld();
    new CoADungeonSpellDamage();
}
