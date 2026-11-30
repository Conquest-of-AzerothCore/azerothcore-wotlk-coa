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

using namespace Acore::ChatCommands;

namespace
{
    struct Tuning
    {
        int32 physical = 0;
        int32 magic = 0;
        int32 health = 0;
    };

    enum class HeroicKind : size_t
    {
        Health,
        Physical,
        Magic
    };

    constexpr size_t HeroicKinds = 3;

    using HeroicFactors = std::array<float, HeroicKinds>;
    using HeroicMapFactors = std::array<std::optional<float>, HeroicKinds>;

    struct HeroicSettings
    {
        HeroicFactors global = { 1.0f, 1.0f, 1.0f };
        std::unordered_map<uint32, HeroicMapFactors> maps;
    };

    bool Enabled = false;
    std::mutex Lock;
    std::unordered_map<uint32, Tuning> Tunings;
    HeroicSettings HeroicConfigured;
    std::optional<HeroicSettings> HeroicOverride;
    std::unordered_map<uint32, HeroicMapFactors> HeroicMaps;
    std::atomic<float> HeroicGlobal[HeroicKinds] = { { 1.0f }, { 1.0f }, { 1.0f } };
    std::atomic<bool> HeroicHasMaps{ false };

    size_t HeroicIndex(HeroicKind kind)
    {
        return size_t(kind);
    }

    float FactorOf(float percent)
    {
        return DungeonTuning::ClampPercent(percent) / 100.0f;
    }

    HeroicSettings SettingsOf(DungeonTuning::HeroicPercentages const& percentages,
        std::map<uint32, DungeonTuning::HeroicMapPercentages> const& maps)
    {
        HeroicSettings settings;
        settings.global = { FactorOf(percentages.health), FactorOf(percentages.physicalDamage),
            FactorOf(percentages.magicDamage) };
        for (auto const& [mapId, percent] : maps)
        {
            HeroicMapFactors& factors = settings.maps[mapId];
            if (percent.health)
                factors[HeroicIndex(HeroicKind::Health)] = FactorOf(*percent.health);
            if (percent.physicalDamage)
                factors[HeroicIndex(HeroicKind::Physical)] = FactorOf(*percent.physicalDamage);
            if (percent.magicDamage)
                factors[HeroicIndex(HeroicKind::Magic)] = FactorOf(*percent.magicDamage);
        }
        return settings;
    }

    void PublishHeroic()
    {
        HeroicSettings const& settings = HeroicOverride ? *HeroicOverride : HeroicConfigured;
        for (size_t kind = 0; kind < HeroicKinds; ++kind)
            HeroicGlobal[kind] = settings.global[kind];
        HeroicMaps = settings.maps;
        HeroicHasMaps = !HeroicMaps.empty();
    }

    float HeroicFactor(Map const* map, HeroicKind kind)
    {
        if (!map || !map->IsNonRaidDungeon() || map->GetDifficulty() != DUNGEON_DIFFICULTY_HEROIC)
            return 1.0f;
        if (HeroicHasMaps)
        {
            std::lock_guard<std::mutex> guard(Lock);
            auto itr = HeroicMaps.find(map->GetId());
            if (itr != HeroicMaps.end() && itr->second[HeroicIndex(kind)])
                return *itr->second[HeroicIndex(kind)];
        }
        return HeroicGlobal[HeroicIndex(kind)].load();
    }

    float ReadHeroicPercent(char const* key, float fallback)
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

    void ScaleHealth(Creature* creature, float factor)
    {
        if (!IsTunable(creature) || factor <= 0.0f || factor == 1.0f)
            return;
        float const pct = creature->GetMaxHealth() ? float(creature->GetHealth()) / creature->GetMaxHealth() : 1.0f;
        uint32 const health = std::max<uint32>(1, uint32(creature->GetCreateHealth() * factor));
        creature->SetCreateHealth(health);
        creature->SetStatFlatModifier(UNIT_MOD_HEALTH, BASE_VALUE, float(health));
        creature->UpdateMaxHealth();
        if (creature->IsAlive())
            creature->SetHealth(std::max<uint32>(1, uint32(creature->GetMaxHealth() * pct)));
    }

    float DamageFactor(Unit const* attacker, bool physical)
    {
        Creature const* creature = attacker ? attacker->ToCreature() : nullptr;
        if (!creature)
            return 1.0f;
        Map const* map = creature->GetMap();
        float factor = HeroicFactor(map, physical ? HeroicKind::Physical : HeroicKind::Magic);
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
        DungeonTuning::HeroicPercentages percentages;
        percentages.health = ReadHeroicPercent("CoA.DungeonDifficulty.Heroic.Health", percentages.health);
        percentages.physicalDamage = ReadHeroicPercent("CoA.DungeonDifficulty.Heroic.PhysicalDamage",
            percentages.physicalDamage);
        percentages.magicDamage = ReadHeroicPercent("CoA.DungeonDifficulty.Heroic.MagicDamage",
            percentages.magicDamage);
        std::map<uint32, float> const health = ReadMapPercentages("CoA.DungeonDifficulty.Heroic.MapHealth");
        std::map<uint32, float> const physical =
            ReadMapPercentages("CoA.DungeonDifficulty.Heroic.MapPhysicalDamage");
        std::map<uint32, float> const magic = ReadMapPercentages("CoA.DungeonDifficulty.Heroic.MapMagicDamage");
        std::map<uint32, DungeonTuning::HeroicMapPercentages> maps;
        for (auto const& [mapId, percent] : health)
            maps[mapId].health = percent;
        for (auto const& [mapId, percent] : physical)
            maps[mapId].physicalDamage = percent;
        for (auto const& [mapId, percent] : magic)
            maps[mapId].magicDamage = percent;
        HeroicSettings settings = SettingsOf(percentages, maps);
        HeroicFactors const factors = settings.global;
        {
            std::lock_guard<std::mutex> guard(Lock);
            HeroicConfigured = std::move(settings);
            PublishHeroic();
        }
        LOG_INFO("server.loading",
            ">> CoA Heroic dungeon difficulty: health {}%, physical damage {}%, magic damage {}%; per map: health {},"
            " physical damage {}, magic damage {}",
            factors[HeroicIndex(HeroicKind::Health)] * 100.0f, factors[HeroicIndex(HeroicKind::Physical)] * 100.0f,
            factors[HeroicIndex(HeroicKind::Magic)] * 100.0f, DescribeMapPercentages(health),
            DescribeMapPercentages(physical), DescribeMapPercentages(magic));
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
        float factor = HeroicFactor(map, HeroicKind::Health);
        Tuning tuning;
        if (Tuned(map, tuning))
            factor *= Percent(tuning.health);
        ScaleHealth(creature, factor);
    }
};

class CoADungeonTuningInstances final : public AllMapScript
{
public:
    CoADungeonTuningInstances() : AllMapScript("CoADungeonTuningInstances", { ALLMAPHOOK_ON_DESTROY_INSTANCE }) { }

    void OnDestroyInstance(MapInstanced*, Map* map) override
    {
        std::lock_guard<std::mutex> guard(Lock);
        Tunings.erase(map->GetInstanceId());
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

DungeonTuning::TestOverride::TestOverride(HeroicPercentages const& heroic,
    std::map<std::uint32_t, HeroicMapPercentages> const& maps)
{
    std::lock_guard<std::mutex> guard(Lock);
    HeroicOverride = SettingsOf(heroic, maps);
    PublishHeroic();
}

DungeonTuning::TestOverride::~TestOverride()
{
    std::lock_guard<std::mutex> guard(Lock);
    HeroicOverride.reset();
    PublishHeroic();
}

void AddSC_CoADungeonTuning()
{
    new CoADungeonTuningWorld();
    new CoADungeonTuningDamage();
    new CoADungeonTuningHealth();
    new CoADungeonTuningInstances();
    new CoADungeonTuningCommands();
}
