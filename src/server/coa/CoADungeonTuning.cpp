/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "CoADungeonTuning.h"
#include "CoADungeonTuningPolicy.h"
#include "AllCreatureScript.h"
#include "AllMapScript.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "CommandScript.h"
#include "Config.h"
#include "Creature.h"
#include "DBCStores.h"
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

    using TierFactors = std::array<float, TuningKinds>;
    using TierMapFactors = std::array<std::optional<float>, TuningKinds>;

    struct CompiledTierSettings
    {
        TierFactors global = { 1.0f, 1.0f, 1.0f };
        std::unordered_map<uint32, TierMapFactors> maps;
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
    std::array<std::unordered_map<uint32, TierMapFactors>, DifficultyTiers> ActiveMaps;
    std::array<std::array<std::atomic<float>, TuningKinds>, DifficultyTiers> GlobalFactors = { {
        { { { 1.0f }, { 1.0f }, { 1.0f } } },
        { { { 1.0f }, { 1.0f }, { 1.0f } } }
    } };
    std::array<std::atomic<bool>, DifficultyTiers> HasMaps = { { { false }, { false } } };
    std::atomic<bool> ApplyToMythicPlusActive{ true };
    std::atomic<bool> HasMythicPlusInstances{ false };
    std::unordered_set<uint32> MythicPlusInstances;
    std::unordered_map<uint32, std::unordered_map<ObjectGuid, uint32>> MythicPreConfigHealth;

    size_t TierIndex(DifficultyTier tier)
    {
        return size_t(tier);
    }

    size_t KindIndex(TuningKind kind)
    {
        return size_t(kind);
    }

    float FactorOf(float percent)
    {
        return DungeonTuning::ClampPercent(percent) / 100.0f;
    }

    CompiledTierSettings CompileTier(DungeonTuning::TierSettings const& tier)
    {
        CompiledTierSettings compiled;
        compiled.global = {
            FactorOf(tier.global.health),
            FactorOf(tier.global.physicalDamage),
            FactorOf(tier.global.magicDamage)
        };
        for (auto const& [mapId, percent] : tier.maps)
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
            for (size_t kind = 0; kind < TuningKinds; ++kind)
                GlobalFactors[tier][kind] = settings.tiers[tier].global[kind];
            ActiveMaps[tier] = settings.tiers[tier].maps;
            HasMaps[tier] = !ActiveMaps[tier].empty();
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

    float DifficultyFactor(Map const* map, TuningKind kind)
    {
        std::optional<DifficultyTier> const tier = TierFor(map);
        if (!tier)
            return 1.0f;
        if (*tier == DifficultyTier::Mythic && !ApplyToMythicPlusActive.load() && IsMythicPlusInstance(map))
            return 1.0f;
        size_t const t = TierIndex(*tier);
        size_t const k = KindIndex(kind);
        if (HasMaps[t].load())
        {
            std::lock_guard<std::mutex> guard(Lock);
            auto itr = ActiveMaps[t].find(map->GetId());
            if (itr != ActiveMaps[t].end() && itr->second[k])
                return *itr->second[k];
        }
        return GlobalFactors[t][k].load();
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

    struct LoadedTier
    {
        CompiledTierSettings settings;
        std::map<uint32, float> healthMaps;
        std::map<uint32, float> physicalMaps;
        std::map<uint32, float> magicMaps;
    };

    LoadedTier LoadTier(char const* prefix)
    {
        std::string const base(prefix);
        DungeonTuning::TierSettings tier;
        tier.global.health = ReadDifficultyPercent((base + ".Health").c_str(), tier.global.health);
        tier.global.physicalDamage = ReadDifficultyPercent((base + ".PhysicalDamage").c_str(),
            tier.global.physicalDamage);
        tier.global.magicDamage = ReadDifficultyPercent((base + ".MagicDamage").c_str(),
            tier.global.magicDamage);
        LoadedTier loaded;
        loaded.healthMaps = ReadMapPercentages((base + ".MapHealth").c_str());
        loaded.physicalMaps = ReadMapPercentages((base + ".MapPhysicalDamage").c_str());
        loaded.magicMaps = ReadMapPercentages((base + ".MapMagicDamage").c_str());
        for (auto const& [mapId, percent] : loaded.healthMaps)
            tier.maps[mapId].health = percent;
        for (auto const& [mapId, percent] : loaded.physicalMaps)
            tier.maps[mapId].physicalDamage = percent;
        for (auto const& [mapId, percent] : loaded.magicMaps)
            tier.maps[mapId].magicDamage = percent;
        loaded.settings = CompileTier(tier);
        return loaded;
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

    bool IsHealthShare(SpellInfo const* spellInfo)
    {
        if (!spellInfo)
            return false;
        for (SpellEffectInfo const& effect : spellInfo->Effects)
            if (effect.Effect == 174 && effect.MiscValue != 1)
                return true;
        return false;
    }

    float DamageFactor(Unit const* attacker, bool physical)
    {
        Creature const* creature = attacker ? attacker->ToCreature() : nullptr;
        if (!creature)
            return 1.0f;
        Map const* map = creature->GetMap();
        float factor = DifficultyFactor(map, physical ? TuningKind::Physical : TuningKind::Magic);
        Tuning tuning;
        if (Tuned(map, tuning))
            factor *= Percent(physical ? tuning.physical : tuning.magic);
        return factor != 1.0f && IsTunable(creature) ? factor : 1.0f;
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
        TierFactors const heroicFactors = heroic.settings.global;
        TierFactors const mythicFactors = mythic.settings.global;
        {
            std::lock_guard<std::mutex> guard(Lock);
            Configured.tiers[TierIndex(DifficultyTier::Heroic)] = std::move(heroic.settings);
            Configured.tiers[TierIndex(DifficultyTier::Mythic)] = std::move(mythic.settings);
            Configured.applyToMythicPlus = applyToMythicPlus;
            PublishDifficulty();
        }
        LOG_INFO("server.loading",
            ">> CoA Heroic dungeon difficulty: health {}%, physical damage {}%, magic damage {}%; per map: health {},"
            " physical damage {}, magic damage {}",
            heroicFactors[KindIndex(TuningKind::Health)] * 100.0f,
            heroicFactors[KindIndex(TuningKind::Physical)] * 100.0f,
            heroicFactors[KindIndex(TuningKind::Magic)] * 100.0f,
            DescribeMapPercentages(heroic.healthMaps),
            DescribeMapPercentages(heroic.physicalMaps),
            DescribeMapPercentages(heroic.magicMaps));
        LOG_INFO("server.loading",
            ">> CoA Mythic dungeon difficulty: health {}%, physical damage {}%, magic damage {}%; per map: health {},"
            " physical damage {}, magic damage {} (apply to Mythic+: {})",
            mythicFactors[KindIndex(TuningKind::Health)] * 100.0f,
            mythicFactors[KindIndex(TuningKind::Physical)] * 100.0f,
            mythicFactors[KindIndex(TuningKind::Magic)] * 100.0f,
            DescribeMapPercentages(mythic.healthMaps),
            DescribeMapPercentages(mythic.physicalMaps),
            DescribeMapPercentages(mythic.magicMaps),
            applyToMythicPlus ? "yes" : "no");
    }
};

class CoADungeonTuningDamage final : public UnitScript
{
public:
    CoADungeonTuningDamage() : UnitScript("CoADungeonTuningDamage", true,
        { UNITHOOK_MODIFY_MELEE_DAMAGE, UNITHOOK_MODIFY_SPELL_DAMAGE_TAKEN, UNITHOOK_MODIFY_PERIODIC_DAMAGE_AURAS_TICK }) { }

    void ModifyMeleeDamage(Unit*, Unit* attacker, uint32& damage) override
    {
        if (float f = DamageFactor(attacker, true); f != 1.0f)
            damage = uint32(damage * f);
    }

    void ModifySpellDamageTaken(Unit*, Unit* attacker, int32& damage, SpellInfo const* spellInfo) override
    {
        if (IsHealthShare(spellInfo))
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
        float const difficultyFactor = DifficultyFactor(map, TuningKind::Health);
        Tuning tuning;
        float const tuningFactor = Tuned(map, tuning) ? Percent(tuning.health) : 1.0f;
        if (difficultyFactor != 1.0f && IsTunable(creature) && TierFor(map) == DifficultyTier::Mythic)
        {
            std::lock_guard<std::mutex> guard(Lock);
            uint32 const instanceId = map->GetInstanceId();
            if (!MythicPlusInstances.count(instanceId))
                MythicPreConfigHealth[instanceId][creature->GetGUID()] = creature->GetCreateHealth();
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

void DungeonTuning::OnMythicPlusStart(Map* map)
{
    if (!map || !map->IsNonRaidDungeon() || map->GetDifficulty() != DUNGEON_DIFFICULTY_EPIC)
        return;

    std::unordered_map<ObjectGuid, uint32> toRestore;
    float tuningFactor = 1.0f;
    {
        std::lock_guard<std::mutex> guard(Lock);
        uint32 const instanceId = map->GetInstanceId();
        MythicPlusInstances.insert(instanceId);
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
