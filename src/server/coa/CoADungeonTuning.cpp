/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "CoADungeonTuning.h"
#include "CoADungeonTuningPolicy.h"
#include "CoADungeonSpellDamage.h"
#include "AllCreatureScript.h"
#include "AllMapScript.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "CommandScript.h"
#include "Config.h"
#include "Creature.h"
#include "DBCStores.h"
#include "DungeonModePolicy.h"
#include "ObjectAccessor.h"
#include "SpellMgr.h"
#include "Log.h"
#include "Map.h"
#include "Player.h"
#include "SpellInfo.h"
#include "StringFormat.h"
#include "TemporarySummon.h"
#include "UnitScript.h"
#include "WorldScript.h"
#include "WorldSession.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <deque>
#include <map>
#include <mutex>
#include <optional>
#include <unordered_map>
#include <unordered_set>

using namespace Acore::ChatCommands;

namespace
{
    struct Tuning
    {
        int32 physical = 0;
        int32 magic = 0;
        int32 health = 0;
    };

    enum class DifficultyTier : size_t
    {
        Heroic,
        Mythic
    };

    constexpr size_t DifficultyTiers = 2;

    enum class TuningKind : size_t
    {
        Health,
        Physical,
        Magic
    };

    constexpr size_t TuningKinds = 3;

    enum class TuningScope : size_t
    {
        All,
        Boss
    };

    constexpr size_t TuningScopes = 2;

    using TierFactors = std::array<float, TuningKinds>;
    using TierMapFactors = std::array<std::optional<float>, TuningKinds>;

    struct CompiledScopeSettings
    {
        TierFactors global = { 1.0f, 1.0f, 1.0f };
        std::unordered_map<uint32, TierMapFactors> maps;
    };

    struct CompiledTierSettings
    {
        std::array<CompiledScopeSettings, TuningScopes> scopes;
    };

    struct CompiledDifficultySettings
    {
        std::array<CompiledTierSettings, DifficultyTiers> tiers;
        bool applyToMythicPlus = true;
    };

    bool Enabled = false;
    std::mutex Lock;
    std::unordered_map<uint32, Tuning> Tunings;
    CompiledDifficultySettings Configured;
    std::optional<CompiledDifficultySettings> Override;
    std::array<std::array<std::unordered_map<uint32, TierMapFactors>, TuningScopes>, DifficultyTiers> ActiveMaps;
    std::array<std::array<std::array<std::atomic<float>, TuningKinds>, TuningScopes>, DifficultyTiers> GlobalFactors = { {
        { {
            { { { 1.0f }, { 1.0f }, { 1.0f } } },
            { { { 1.0f }, { 1.0f }, { 1.0f } } }
        } },
        { {
            { { { 1.0f }, { 1.0f }, { 1.0f } } },
            { { { 1.0f }, { 1.0f }, { 1.0f } } }
        } }
    } };
    std::array<std::array<std::atomic<bool>, TuningScopes>, DifficultyTiers> HasMaps = { {
        { { { false }, { false } } },
        { { { false }, { false } } }
    } };
    std::array<std::atomic<bool>, DifficultyTiers> HasBossTuning = { { { false }, { false } } };
    std::atomic<bool> ApplyToMythicPlusActive{ true };
    std::atomic<bool> HasMythicPlusInstances{ false };
    std::atomic<bool> HasMythicPreConfigHealth{ false };
    std::unordered_map<uint32, float> MythicPlusInstances;
    std::unordered_map<uint32, std::unordered_map<ObjectGuid, uint32>> MythicPreConfigHealth;

    size_t TierIndex(DifficultyTier tier)
    {
        return size_t(tier);
    }

    size_t KindIndex(TuningKind kind)
    {
        return size_t(kind);
    }

    size_t ScopeIndex(TuningScope scope)
    {
        return size_t(scope);
    }

    float FactorOf(float percent)
    {
        return DungeonTuning::ClampPercent(percent) / 100.0f;
    }

    CompiledScopeSettings CompileScope(DungeonTuning::TierPercentages const& global,
        std::map<uint32, DungeonTuning::TierMapPercentages> const& maps)
    {
        CompiledScopeSettings compiled;
        compiled.global = {
            FactorOf(global.health),
            FactorOf(global.physicalDamage),
            FactorOf(global.magicDamage)
        };
        for (auto const& [mapId, percent] : maps)
        {
            TierMapFactors& factors = compiled.maps[mapId];
            if (percent.health)
                factors[KindIndex(TuningKind::Health)] = FactorOf(*percent.health);
            if (percent.physicalDamage)
                factors[KindIndex(TuningKind::Physical)] = FactorOf(*percent.physicalDamage);
            if (percent.magicDamage)
                factors[KindIndex(TuningKind::Magic)] = FactorOf(*percent.magicDamage);
        }
        return compiled;
    }

    CompiledTierSettings CompileTier(DungeonTuning::TierSettings const& tier)
    {
        CompiledTierSettings compiled;
        compiled.scopes[ScopeIndex(TuningScope::All)] = CompileScope(tier.global, tier.maps);
        compiled.scopes[ScopeIndex(TuningScope::Boss)] = CompileScope(tier.boss, tier.bossMaps);
        return compiled;
    }

    CompiledDifficultySettings CompileSettings(DungeonTuning::DifficultyOverrides const& overrides)
    {
        CompiledDifficultySettings compiled;
        compiled.tiers[TierIndex(DifficultyTier::Heroic)] = CompileTier(overrides.heroic);
        compiled.tiers[TierIndex(DifficultyTier::Mythic)] = CompileTier(overrides.mythic);
        compiled.applyToMythicPlus = overrides.applyToMythicPlus;
        return compiled;
    }

    void PublishDifficulty()
    {
        CompiledDifficultySettings const& settings = Override ? *Override : Configured;
        for (size_t tier = 0; tier < DifficultyTiers; ++tier)
        {
            for (size_t scope = 0; scope < TuningScopes; ++scope)
            {
                for (size_t kind = 0; kind < TuningKinds; ++kind)
                    GlobalFactors[tier][scope][kind] = settings.tiers[tier].scopes[scope].global[kind];
                ActiveMaps[tier][scope] = settings.tiers[tier].scopes[scope].maps;
                HasMaps[tier][scope] = !ActiveMaps[tier][scope].empty();
            }
            size_t const bossScope = ScopeIndex(TuningScope::Boss);
            bool hasBoss = HasMaps[tier][bossScope].load();
            for (size_t kind = 0; kind < TuningKinds && !hasBoss; ++kind)
                if (settings.tiers[tier].scopes[bossScope].global[kind] != 1.0f)
                    hasBoss = true;
            HasBossTuning[tier] = hasBoss;
        }
        ApplyToMythicPlusActive = settings.applyToMythicPlus;
    }

    std::optional<DifficultyTier> TierFor(Map const* map)
    {
        if (!map || !map->IsNonRaidDungeon())
            return std::nullopt;
        switch (map->GetDifficulty())
        {
            case DUNGEON_DIFFICULTY_HEROIC: return DifficultyTier::Heroic;
            case DUNGEON_DIFFICULTY_EPIC:   return DifficultyTier::Mythic;
            default:                        return std::nullopt;
        }
    }

    bool IsMythicPlusInstance(Map const* map)
    {
        if (!HasMythicPlusInstances.load())
            return false;
        std::lock_guard<std::mutex> guard(Lock);
        return MythicPlusInstances.count(map->GetInstanceId()) != 0;
    }

    bool IsBoss(Creature const* creature)
    {
        if (!creature)
            return false;
        if (creature->IsDungeonBoss())
            return true;
        CreatureTemplate const* info = creature->GetCreatureTemplate();
        if (info && info->rank == CREATURE_ELITE_WORLDBOSS)
            return true;
        return DungeonSpellDamage::IsDungeonBossEntry(creature->GetEntry());
    }

    float ScopeFactor(size_t tier, size_t scope, uint32 mapId, size_t kind)
    {
        if (HasMaps[tier][scope].load())
        {
            std::lock_guard<std::mutex> guard(Lock);
            auto itr = ActiveMaps[tier][scope].find(mapId);
            if (itr != ActiveMaps[tier][scope].end() && itr->second[kind])
                return *itr->second[kind];
        }
        return GlobalFactors[tier][scope][kind].load();
    }

    float DifficultyFactor(Map const* map, TuningKind kind, Creature const* creature)
    {
        std::optional<DifficultyTier> const tier = TierFor(map);
        if (!tier)
            return 1.0f;
        if (*tier == DifficultyTier::Mythic && !ApplyToMythicPlusActive.load() && IsMythicPlusInstance(map))
            return 1.0f;
        size_t const t = TierIndex(*tier);
        size_t const k = KindIndex(kind);
        uint32 const mapId = map->GetId();
        float factor = ScopeFactor(t, ScopeIndex(TuningScope::All), mapId, k);
        if (HasBossTuning[t].load() && IsBoss(creature))
            factor *= ScopeFactor(t, ScopeIndex(TuningScope::Boss), mapId, k);
        return factor;
    }

    float ReadDifficultyPercent(char const* key, float fallback)
    {
        float const value = sConfigMgr->GetOption<float>(key, fallback);
        if (DungeonTuning::IsFinitePercent(value))
            return value;
        LOG_ERROR("server.loading", "{} is not a finite number; using {}", key, fallback);
        return fallback;
    }

    std::map<uint32, float> ReadMapPercentages(char const* key)
    {
        DungeonTuning::MapPercentages parsed =
            DungeonTuning::ParseMapPercentages(sConfigMgr->GetOption<std::string>(key, "", false));
        for (std::string const& entry : parsed.rejected)
            LOG_ERROR("server.loading", "{} entry \"{}\" is not mapId:percent with a plain positive number; ignored",
                key, entry);
        return std::move(parsed.entries);
    }

    std::string DescribeMapPercentages(std::map<uint32, float> const& entries)
    {
        return entries.empty() ? "none" : DungeonTuning::FormatMapPercentages(entries);
    }

    struct LoadedScope
    {
        CompiledScopeSettings settings;
        std::map<uint32, float> healthMaps;
        std::map<uint32, float> physicalMaps;
        std::map<uint32, float> magicMaps;
    };

    struct LoadedTier
    {
        CompiledTierSettings settings;
        LoadedScope all;
        LoadedScope boss;
    };

    LoadedScope LoadScope(std::string const& base, char const* keyPrefix, char const* mapPrefix)
    {
        std::string const globalBase = base + "." + keyPrefix;
        std::string const mapBase = base + "." + mapPrefix;
        DungeonTuning::TierPercentages global;
        global.health = ReadDifficultyPercent((globalBase + "Health").c_str(), global.health);
        global.physicalDamage = ReadDifficultyPercent((globalBase + "PhysicalDamage").c_str(),
            global.physicalDamage);
        global.magicDamage = ReadDifficultyPercent((globalBase + "MagicDamage").c_str(),
            global.magicDamage);
        LoadedScope loaded;
        loaded.healthMaps = ReadMapPercentages((mapBase + "Health").c_str());
        loaded.physicalMaps = ReadMapPercentages((mapBase + "PhysicalDamage").c_str());
        loaded.magicMaps = ReadMapPercentages((mapBase + "MagicDamage").c_str());
        std::map<uint32, DungeonTuning::TierMapPercentages> maps;
        for (auto const& [mapId, percent] : loaded.healthMaps)
            maps[mapId].health = percent;
        for (auto const& [mapId, percent] : loaded.physicalMaps)
            maps[mapId].physicalDamage = percent;
        for (auto const& [mapId, percent] : loaded.magicMaps)
            maps[mapId].magicDamage = percent;
        loaded.settings = CompileScope(global, maps);
        return loaded;
    }

    LoadedTier LoadTier(char const* prefix)
    {
        std::string const base(prefix);
        LoadedTier loaded;
        loaded.all = LoadScope(base, "", "Map");
        loaded.boss = LoadScope(base, "Boss", "MapBoss");
        loaded.settings.scopes[ScopeIndex(TuningScope::All)] = loaded.all.settings;
        loaded.settings.scopes[ScopeIndex(TuningScope::Boss)] = loaded.boss.settings;
        return loaded;
    }

    void LogTierSummary(char const* tierName, LoadedScope const& all, LoadedScope const& boss, char const* suffix = "")
    {
        LOG_INFO("server.loading",
            ">> CoA {} dungeon difficulty: health {}%, physical damage {}%, magic damage {}%;"
            " bosses: health {}%, physical damage {}%, magic damage {}%;"
            " per map: health {}, physical damage {}, magic damage {};"
            " per map bosses: health {}, physical damage {}, magic damage {}{}",
            tierName,
            all.settings.global[KindIndex(TuningKind::Health)] * 100.0f,
            all.settings.global[KindIndex(TuningKind::Physical)] * 100.0f,
            all.settings.global[KindIndex(TuningKind::Magic)] * 100.0f,
            boss.settings.global[KindIndex(TuningKind::Health)] * 100.0f,
            boss.settings.global[KindIndex(TuningKind::Physical)] * 100.0f,
            boss.settings.global[KindIndex(TuningKind::Magic)] * 100.0f,
            DescribeMapPercentages(all.healthMaps),
            DescribeMapPercentages(all.physicalMaps),
            DescribeMapPercentages(all.magicMaps),
            DescribeMapPercentages(boss.healthMaps),
            DescribeMapPercentages(boss.physicalMaps),
            DescribeMapPercentages(boss.magicMaps),
            suffix);
    }

    bool Tuned(Map const* map, Tuning& out)
    {
        if (!Enabled || !map || !map->IsNonRaidDungeon())
            return false;
        std::lock_guard<std::mutex> guard(Lock);
        auto itr = Tunings.find(map->GetInstanceId());
        if (itr == Tunings.end())
            return false;
        out = itr->second;
        return true;
    }

    float Percent(int32 value)
    {
        return std::max(0.0f, 1.0f + value / 100.0f);
    }

    bool SummonedByPlayer(Creature const* creature)
    {
        TempSummon const* summon = creature->ToTempSummon();
        if (!summon)
            return false;
        if (summon->GetSummonerGUID().IsPlayer())
            return true;
        Unit const* summoner = summon->GetSummonerUnit();
        return summoner && summoner->IsControlledByPlayer();
    }

    bool IsTunable(Creature const* creature)
    {
        return creature && !creature->IsPet() && !creature->IsTotem() && !creature->IsControlledByPlayer()
            && !SummonedByPlayer(creature);
    }

    void ApplyCreateHealth(Creature* creature, uint32 health)
    {
        float const pct = creature->GetMaxHealth() ? float(creature->GetHealth()) / creature->GetMaxHealth() : 1.0f;
        creature->SetCreateHealth(health);
        creature->SetStatFlatModifier(UNIT_MOD_HEALTH, BASE_VALUE, float(health));
        creature->UpdateMaxHealth();
        if (creature->IsAlive())
            creature->SetHealth(std::max<uint32>(1, uint32(creature->GetMaxHealth() * pct)));
    }

    void ScaleHealth(Creature* creature, float factor)
    {
        if (!IsTunable(creature) || factor <= 0.0f || factor == 1.0f)
            return;
        ApplyCreateHealth(creature, std::max<uint32>(1, uint32(creature->GetCreateHealth() * factor)));
    }

    float DamageFactor(Unit const* attacker, bool physical)
    {
        Creature const* creature = attacker ? attacker->ToCreature() : nullptr;
        if (!IsTunable(creature))
            return 1.0f;
        Map const* map = creature->GetMap();
        float factor = DifficultyFactor(map, physical ? TuningKind::Physical : TuningKind::Magic, creature);
        Tuning tuning;
        if (Tuned(map, tuning))
            factor *= Percent(physical ? tuning.physical : tuning.magic);
        return factor;
    }

    bool IsPhysical(SpellInfo const* spellInfo)
    {
        return !spellInfo || (spellInfo->GetSchoolMask() & SPELL_SCHOOL_MASK_NORMAL);
    }

    char const* DifficultyName(Map const* map)
    {
        switch (map->GetDifficulty())
        {
            case DUNGEON_DIFFICULTY_NORMAL: return "Normal";
            case DUNGEON_DIFFICULTY_HEROIC: return "Heroic";
            case DUNGEON_DIFFICULTY_EPIC:   return "Mythic";
            default:                        return "?";
        }
    }

    std::string DungeonName(Map const* map)
    {
        for (LFGDungeonEntry const* entry : sLFGDungeonStore)
            if (entry && entry->MapID == map->GetId() && entry->Difficulty == uint32(map->GetDifficulty()) && entry->Name[0][0])
                return entry->Name[0];
        return map->GetMapName();
    }
}

class CoADungeonTuningWorld final : public WorldScript
{
public:
    CoADungeonTuningWorld() : WorldScript("CoADungeonTuningWorld", { WORLDHOOK_ON_AFTER_CONFIG_LOAD }) { }

    void OnAfterConfigLoad(bool) override
    {
        Enabled = sConfigMgr->GetOption<bool>("CoA.DungeonTuning.Enable", true);
        LoadedTier heroic = LoadTier("CoA.DungeonDifficulty.Heroic");
        LoadedTier mythic = LoadTier("CoA.DungeonDifficulty.Mythic");
        bool const applyToMythicPlus = sConfigMgr->GetOption<bool>(
            "CoA.DungeonDifficulty.Mythic.ApplyToMythicPlus", true);
        {
            std::lock_guard<std::mutex> guard(Lock);
            Configured.tiers[TierIndex(DifficultyTier::Heroic)] = std::move(heroic.settings);
            Configured.tiers[TierIndex(DifficultyTier::Mythic)] = std::move(mythic.settings);
            Configured.applyToMythicPlus = applyToMythicPlus;
            PublishDifficulty();
        }
        LogTierSummary("Heroic", heroic.all, heroic.boss);
        LogTierSummary("Mythic", mythic.all, mythic.boss,
            applyToMythicPlus ? " (apply to Mythic+: yes)" : " (apply to Mythic+: no)");
    }
};

namespace
{
    constexpr char HealCheckKey[] = "coa.dungeon.healcheck";

    struct DelayedHit
    {
        ObjectGuid source;
        uint32 spell;
        SpellSchoolMask school;
        uint32 remaining;
        uint64 next;
        uint32 ticks = 4;
    };

    struct HealCheck final : DataMap::Base
    {
        uint32 instance = 0;
        DungeonTuning::SpellBurstWindow window;
        std::deque<DelayedHit> pending;
        bool scheduled = false;
    };

    float KeystoneDamageFactor(Map const* map)
    {
        if (!HasMythicPlusInstances.load())
            return 1.0f;
        std::lock_guard<std::mutex> guard(Lock);
        auto const itr = MythicPlusInstances.find(map->GetInstanceId());
        return itr != MythicPlusInstances.end() ? itr->second : 1.0f;
    }

    void ScheduleHealCheck(Player* player, HealCheck& state)
    {
        if (state.scheduled || state.pending.empty())
            return;
        state.scheduled = true;
        player->m_Events.AddEventAtOffset([player]
        {
            HealCheck* check = player->CustomData.Get<HealCheck>(HealCheckKey);
            if (!check)
                return;
            check->scheduled = false;
            if (!player->IsAlive() || !player->IsInWorld() || player->GetInstanceId() != check->instance
                || !DungeonTuning::UseHealChecks(player->GetMap()))
            {
                player->CustomData.Erase(HealCheckKey);
                return;
            }

            uint64 const now = player->m_Events.CalculateTime(0);
            uint32 const limit = DungeonTuning::SpellBurstWindow::Limit(player->GetMaxHealth(),
                KeystoneDamageFactor(player->GetMap()));
            uint32 budget = std::min(check->window.Available(now, limit), (limit + 1) / 2);
            size_t count = check->pending.size();
            while (count-- && budget && !check->pending.empty())
            {
                DelayedHit hit = check->pending.front();
                check->pending.pop_front();
                Creature* source = ObjectAccessor::GetCreature(*player, hit.source);
                SpellInfo const* info = sSpellMgr->GetSpellInfo(hit.spell);
                if (!source || !source->IsAlive() || source->IsInEvadeMode() || !info
                    || !source->IsInCombat() || source->IsControlledByPlayer())
                    continue;
                if (hit.next > now)
                {
                    check->pending.push_back(hit);
                    continue;
                }

                uint32 const portion = DungeonTuning::SpellBurstWindow::Portion(hit.remaining, hit.ticks, budget);
                hit.remaining -= portion;
                if (hit.remaining)
                {
                    hit.ticks = std::max(1u, hit.ticks - 1);
                    hit.next = now + 1000;
                    check->pending.push_back(hit);
                }
                if (player->IsImmunedToDamageOrSchool(hit.school))
                    continue;
                budget -= portion;
                check->window.Record(now, portion);
                SpellNonMeleeDamage log(source, player, info, hit.school);
                log.damage = portion;
                Unit::DealDamageMods(player, log.damage, &log.absorb);
                source->SendSpellNonMeleeDamageLog(&log);
                Unit::DealDamage(source, player, log.damage, nullptr, DOT, hit.school, info, true);
                check = player->CustomData.Get<HealCheck>(HealCheckKey);
                if (!check || !player->IsAlive())
                    return;
            }
            ScheduleHealCheck(player, *check);
        }, Milliseconds(1000));
    }
}

bool DungeonTuning::UseHealChecks(Map const* map)
{
    return map && map->IsNonRaidDungeon() && map->GetSpawnMode() == DungeonMode::SpawnModeMythic;
}

uint32 DungeonTuning::HealCheckDamage(Unit* attacker, Unit* victim, SpellInfo const* spell, uint32 school, uint32 damage)
{
    if (!damage || !spell || !attacker || !attacker->IsCreature() || !victim || !victim->IsPlayer()
        || !victim->IsAlive() || !victim->IsInWorld() || !UseHealChecks(victim->GetMap())
        || attacker->GetMap() != victim->GetMap() || attacker->IsControlledByPlayer()
        || attacker->GetCharmerOrOwnerPlayerOrPlayerItself() || DungeonSpellDamage::IsHealthShare(spell))
        return damage;

    Player* player = victim->ToPlayer();
    HealCheck& state = *player->CustomData.GetDefault<HealCheck>(HealCheckKey);
    if (state.instance != player->GetInstanceId())
    {
        state.pending.clear();
        state.window.recent.clear();
        state.instance = player->GetInstanceId();
    }
    uint64 const now = player->m_Events.CalculateTime(0);
    uint32 queued = 0;
    for (DelayedHit const& hit : state.pending)
        queued += hit.remaining;
    auto const [immediate, deferred] = state.window.Resolve(now, player->GetMaxHealth(), damage, queued,
        KeystoneDamageFactor(player->GetMap()));
    if (deferred)
    {
        Unit* source = attacker;
        if (TempSummon* summon = attacker->ToTempSummon())
            if (Unit* owner = summon->GetSummonerUnit(); owner && owner->IsCreature())
                source = owner;
        state.pending.push_back({ source->GetGUID(), spell->Id, SpellSchoolMask(school), deferred, now + 1000 });
        ScheduleHealCheck(player, state);
    }
    return immediate;
}

class CoADungeonTuningDamage final : public UnitScript
{
public:
    CoADungeonTuningDamage() : UnitScript("CoADungeonTuningDamage", true,
        { UNITHOOK_MODIFY_MELEE_DAMAGE, UNITHOOK_MODIFY_SPELL_DAMAGE_TAKEN, UNITHOOK_MODIFY_PERIODIC_DAMAGE_AURAS_TICK,
          UNITHOOK_MODIFY_RESOLVED_SPELL_DAMAGE, UNITHOOK_ON_UNIT_DEATH }) { }

    void ModifyResolvedSpellDamage(DamageInfo& damage) override
    {
        damage.LimitDamage(DungeonTuning::HealCheckDamage(damage.GetAttacker(), damage.GetVictim(),
            damage.GetSpellInfo(), damage.GetSchoolMask(), damage.GetDamage()));
    }

    void OnUnitDeath(Unit* unit, Unit*) override
    {
        if (unit && unit->IsPlayer())
            if (HealCheck* state = unit->CustomData.Get<HealCheck>(HealCheckKey))
            {
                state->pending.clear();
                state->window.recent.clear();
            }
    }

    void ModifyMeleeDamage(Unit*, Unit* attacker, uint32& damage) override
    {
        if (float f = DamageFactor(attacker, true); f != 1.0f)
            damage = uint32(damage * f);
    }

    void ModifySpellDamageTaken(Unit*, Unit* attacker, int32& damage, SpellInfo const* spellInfo) override
    {
        if (DungeonSpellDamage::IsHealthShare(spellInfo))
            return;
        if (float f = DamageFactor(attacker, IsPhysical(spellInfo)); f != 1.0f)
            damage = int32(damage * f);
    }

    void ModifyPeriodicDamageAurasTick(Unit*, Unit* attacker, uint32& damage, SpellInfo const* spellInfo) override
    {
        if (float f = DamageFactor(attacker, IsPhysical(spellInfo)); f != 1.0f)
            damage = uint32(damage * f);
    }
};

class CoADungeonTuningHealth final : public AllCreatureScript
{
public:
    CoADungeonTuningHealth() : AllCreatureScript("CoADungeonTuningHealth") { }

    void OnCreatureSelectLevel(CreatureTemplate const*, Creature* creature) override
    {
        Map const* map = creature->FindMap();
        bool const tunable = IsTunable(creature);
        float const difficultyFactor = tunable ? DifficultyFactor(map, TuningKind::Health, creature) : 1.0f;
        Tuning tuning;
        float const tuningFactor = Tuned(map, tuning) ? Percent(tuning.health) : 1.0f;
        if (tunable && TierFor(map) == DifficultyTier::Mythic)
        {
            uint32 const instanceId = map->GetInstanceId();
            if (difficultyFactor != 1.0f)
            {
                std::lock_guard<std::mutex> guard(Lock);
                if (!MythicPlusInstances.count(instanceId))
                {
                    MythicPreConfigHealth[instanceId][creature->GetGUID()] = creature->GetCreateHealth();
                    HasMythicPreConfigHealth = true;
                }
            }
            else if (HasMythicPreConfigHealth.load())
            {
                std::lock_guard<std::mutex> guard(Lock);
                if (auto instItr = MythicPreConfigHealth.find(instanceId); instItr != MythicPreConfigHealth.end())
                {
                    instItr->second.erase(creature->GetGUID());
                    if (instItr->second.empty())
                        MythicPreConfigHealth.erase(instItr);
                    HasMythicPreConfigHealth = !MythicPreConfigHealth.empty();
                }
            }
        }
        ScaleHealth(creature, difficultyFactor * tuningFactor);
    }
};

class CoADungeonTuningInstances final : public AllMapScript
{
public:
    CoADungeonTuningInstances() : AllMapScript("CoADungeonTuningInstances", { ALLMAPHOOK_ON_DESTROY_INSTANCE }) { }

    void OnDestroyInstance(MapInstanced*, Map* map) override
    {
        std::lock_guard<std::mutex> guard(Lock);
        uint32 const instanceId = map->GetInstanceId();
        Tunings.erase(instanceId);
        MythicPlusInstances.erase(instanceId);
        MythicPreConfigHealth.erase(instanceId);
        HasMythicPlusInstances = !MythicPlusInstances.empty();
        HasMythicPreConfigHealth = !MythicPreConfigHealth.empty();
    }
};

class CoADungeonTuningCommands final : public CommandScript
{
public:
    CoADungeonTuningCommands() : CommandScript("CoADungeonTuningCommands") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable mythicTable =
        {
            { "damage", HandleDamage, SEC_PLAYER, Console::No },
            { "health", HandleHealth, SEC_PLAYER, Console::No },
        };
        static ChatCommandTable commandTable =
        {
            { "mythic", mythicTable },
        };
        return commandTable;
    }

    static bool HandleDamage(ChatHandler* handler, Optional<int32> percent, Optional<std::string> type)
    {
        Map* map = TuningMap(handler);
        if (!map)
            return false;
        if (!percent)
            return Report(handler, map, false);

        bool physical = true;
        bool magic = true;
        if (type)
        {
            physical = type->starts_with("p") || type->starts_with("me");
            magic = type->starts_with("ma") || type->starts_with("s");
            if (!physical && !magic)
            {
                handler->SendErrorMessage("Type: physical or magic.");
                return false;
            }
        }
        {
            std::lock_guard<std::mutex> guard(Lock);
            Tuning& tuning = Tunings[map->GetInstanceId()];
            int32 const value = std::clamp<int32>(*percent, -95, 1000);
            if (physical)
                tuning.physical = value;
            if (magic)
                tuning.magic = value;
        }
        return Report(handler, map, true);
    }

    static bool HandleHealth(ChatHandler* handler, Optional<int32> percent)
    {
        Map* map = TuningMap(handler);
        if (!map)
            return false;
        if (!percent)
            return Report(handler, map, false);

        float ratio;
        {
            std::lock_guard<std::mutex> guard(Lock);
            Tuning& tuning = Tunings[map->GetInstanceId()];
            float const before = Percent(tuning.health);
            tuning.health = std::clamp<int32>(*percent, -95, 1000);
            ratio = Percent(tuning.health) / before;
        }
        for (auto const& [spawnId, creature] : map->GetCreatureBySpawnIdStore())
            ScaleHealth(creature, ratio);
        return Report(handler, map, true);
    }

private:
    static Map* TuningMap(ChatHandler* handler)
    {
        if (!Enabled)
        {
            handler->SendErrorMessage("Dungeon test tuning is switched off (CoA.DungeonTuning.Enable).");
            return nullptr;
        }
        Player* player = handler->GetPlayer();
        Map* map = player ? player->GetMap() : nullptr;
        if (!map || !map->IsNonRaidDungeon())
        {
            handler->SendErrorMessage("Only inside a 5-man dungeon.");
            return nullptr;
        }
        return map;
    }

    static bool Report(ChatHandler* handler, Map* map, bool changed)
    {
        Tuning tuning;
        Tuned(map, tuning);
        std::string const text = Acore::StringFormat(
            "Test tuning {} ({}): physical {:+}% ({}%), magic {:+}% ({}%), health {:+}% ({}%)", DungeonName(map),
            DifficultyName(map), tuning.physical, 100 + tuning.physical, tuning.magic, 100 + tuning.magic,
            tuning.health, 100 + tuning.health);
        if (!changed)
        {
            handler->SendSysMessage(text);
            return true;
        }
        map->DoForAllPlayers([&text](Player* player) { ChatHandler(player->GetSession()).SendSysMessage(text); });
        LOG_INFO("server.dungeontuning", "TUNING map={} difficulty={} instance={} by={} physical={} magic={} health={}",
            map->GetId(), uint32(map->GetDifficulty()), map->GetInstanceId(), handler->GetPlayer()->GetName(),
            tuning.physical, tuning.magic, tuning.health);
        return true;
    }
};

DungeonTuning::TestOverride::TestOverride(DifficultyOverrides const& overrides)
{
    std::lock_guard<std::mutex> guard(Lock);
    Override = CompileSettings(overrides);
    PublishDifficulty();
}

DungeonTuning::TestOverride::~TestOverride()
{
    std::lock_guard<std::mutex> guard(Lock);
    Override.reset();
    PublishDifficulty();
}

bool DungeonTuning::IsMythicPlusRun(Map const* map)
{
    return map && IsMythicPlusInstance(map);
}

void DungeonTuning::OnMythicPlusStart(Map* map, float damageFactor)
{
    if (!map || !map->IsNonRaidDungeon() || map->GetDifficulty() != DUNGEON_DIFFICULTY_EPIC)
        return;

    std::unordered_map<ObjectGuid, uint32> toRestore;
    float tuningFactor = 1.0f;
    {
        std::lock_guard<std::mutex> guard(Lock);
        uint32 const instanceId = map->GetInstanceId();
        MythicPlusInstances[instanceId] = damageFactor;
        HasMythicPlusInstances = true;
        auto preItr = MythicPreConfigHealth.find(instanceId);
        if (preItr != MythicPreConfigHealth.end())
        {
            if (!ApplyToMythicPlusActive.load())
            {
                toRestore = std::move(preItr->second);
                if (Enabled)
                    if (auto tItr = Tunings.find(instanceId); tItr != Tunings.end())
                        tuningFactor = Percent(tItr->second.health);
            }
            MythicPreConfigHealth.erase(preItr);
            HasMythicPreConfigHealth = !MythicPreConfigHealth.empty();
        }
    }

    for (auto const& [guid, baseHealth] : toRestore)
    {
        Creature* creature = map->GetCreature(guid);
        if (creature && IsTunable(creature))
            ApplyCreateHealth(creature, std::max<uint32>(1, uint32(baseHealth * tuningFactor)));
    }
}

void AddSC_CoADungeonTuning()
{
    new CoADungeonTuningWorld();
    new CoADungeonTuningDamage();
    new CoADungeonTuningHealth();
    new CoADungeonTuningInstances();
    new CoADungeonTuningCommands();
}
