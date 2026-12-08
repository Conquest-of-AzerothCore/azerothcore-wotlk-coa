#include "CombatLogCollector.h"

#include "AllMapScript.h"
#include "AscensionAverageItemLevel.h"
#include "AscensionBossControlRolesPolicy.h"
#include "AscensionCoATalentState.h"
#include "AscensionSpecialization.h"
#include "CombatLogScript.h"
#include "Config.h"
#include "Creature.h"
#include "Guild.h"
#include "InstanceScript.h"
#include "Item.h"
#include "Log.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TypeContainerVisitor.h"
#include "UnitScript.h"
#include "WorldScript.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <mutex>
#include <random>
#include <shared_mutex>
#include <unordered_map>
#include <unordered_set>

namespace CoaCombatLog
{
namespace
{
    constexpr int64 ROSTER_RECHECK_INTERVAL_MS = 2000;

    int64 NowMs()
    {
        using namespace std::chrono;
        return duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
    }

    std::string GenerateBootId()
    {
        std::random_device device;
        uint64 value = (uint64(device()) << 32) ^ uint64(device());
        value ^= uint64(std::chrono::steady_clock::now().time_since_epoch().count());
        static constexpr char Digits[] = "0123456789abcdef";
        std::string id(16, '0');
        for (int nibble = 0; nibble < 16; ++nibble)
            id[nibble] = Digits[(value >> (60 - 4 * nibble)) & 0xF];
        return id;
    }

    Role RoleOf(uint32 specialization)
    {
        auto const listed = [specialization](auto const& specializations)
        {
            return std::find(specializations.begin(), specializations.end(), specialization) != specializations.end();
        };
        if (listed(BossControlRoles::TankSpecializations))
            return Role::Tank;
        if (listed(BossControlRoles::HealerSpecializations))
            return Role::Healer;
        return Role::Dps;
    }

    class Fnv1a
    {
    public:
        void Add(uint64 value)
        {
            for (int i = 0; i < 8; ++i)
            {
                _hash ^= (value >> (8 * i)) & 0xFF;
                _hash *= 1099511628211ULL;
            }
        }

        uint64 Value() const { return _hash; }

    private:
        uint64 _hash = 14695981039346656037ULL;
    };

    struct RosterSnapshot
    {
        RosterEvent roster;
        uint64 digest = 0;
    };

    RosterSnapshot BuildRoster(Player const* player)
    {
        RosterSnapshot snapshot;
        RosterEvent& roster = snapshot.roster;
        roster.guid = player->GetGUID().GetRawValue();
        roster.name = player->GetName();
        roster.classId = player->getClass();
        roster.specialization = GetAscensionActiveSpecialization(player);
        roster.role = RoleOf(roster.specialization);
        roster.level = player->GetLevel();
        roster.itemLevel = AscensionAverageItemLevel::Equipped(player);
        if (Guild const* guild = player->GetGuild())
            roster.guild = GuildInfo{ guild->GetId(), guild->GetName(),
                player->GetTeamId(true) == TEAM_HORDE ? "Horde" : "Alliance" };

        for (AscensionCoATalentState::KnownEntry const& entry : GetAscensionKnownTalentEntries(player))
            if (entry.Rank)
                roster.talents.push_back({ entry.EntryId, entry.Rank });

        for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
        {
            Item const* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
            if (!item)
                continue;
            roster.gear.push_back({ GearSlotNumber(slot), item->GetEntry(),
                item->GetEnchantmentId(PERM_ENCHANTMENT_SLOT),
                { item->GetEnchantmentId(SOCK_ENCHANTMENT_SLOT), item->GetEnchantmentId(SOCK_ENCHANTMENT_SLOT_2),
                    item->GetEnchantmentId(SOCK_ENCHANTMENT_SLOT_3) } });
        }

        Fnv1a digest;
        digest.Add(roster.classId);
        digest.Add(roster.specialization);
        digest.Add(roster.level);
        digest.Add(roster.guild ? roster.guild->id : 0);
        for (TalentEntry const& talent : roster.talents)
        {
            digest.Add(talent.entryId);
            digest.Add(talent.rank);
        }
        for (GearItem const& item : roster.gear)
        {
            digest.Add(item.slot);
            digest.Add(item.itemId);
            digest.Add(item.enchantId);
            for (uint32 gem : item.gems)
                digest.Add(gem);
        }
        snapshot.digest = digest.Value();
        return snapshot;
    }

    std::vector<RosterSnapshot> BuildMapRosters(Map* map)
    {
        std::vector<RosterSnapshot> rosters;
        for (auto const& reference : map->GetPlayers())
            if (Player const* player = reference.GetSource())
                rosters.push_back(BuildRoster(player));
        return rosters;
    }

    bool IsEngagedBoss(Creature const* creature)
    {
        return creature && creature->IsAlive() && creature->IsInCombat() && !creature->IsCharmedOwnedByPlayerOrPlayer()
            && (creature->IsDungeonBoss() || creature->isWorldBoss());
    }

    struct EngagedBossCollector
    {
        std::vector<Creature*> bosses;

        void Visit(std::unordered_map<ObjectGuid, Creature*>& creatures)
        {
            for (auto const& [guid, creature] : creatures)
                if (IsEngagedBoss(creature))
                    bosses.push_back(creature);
        }

        template<class T>
        void Visit(std::unordered_map<ObjectGuid, T*>&) { }
    };

    // The boss an IN_PROGRESS state without entry stands for: the instance script's creature of that id when it is
    // an engaged boss, otherwise the only engaged boss entry on the map.
    Creature const* ResolveEngagedBoss(Map* map, uint32 encounterId)
    {
        if (InstanceMap* instanceMap = map->ToInstanceMap())
            if (InstanceScript* instance = instanceMap->GetInstanceScript())
                if (Creature const* creature = instance->GetCreature(encounterId); IsEngagedBoss(creature))
                    return creature;

        EngagedBossCollector collector;
        TypeContainerVisitor<EngagedBossCollector, MapStoredObjectTypesContainer> visitor(collector);
        visitor.Visit(map->GetObjectsStore());
        if (collector.bosses.empty())
            return nullptr;
        uint32 const entry = collector.bosses.front()->GetEntry();
        for (Creature const* boss : collector.bosses)
            if (boss->GetEntry() != entry)
                return nullptr;
        return collector.bosses.front();
    }

    std::string CreatureName(uint32 entry)
    {
        CreatureTemplate const* creatureTemplate = sObjectMgr->GetCreatureTemplate(entry);
        return creatureTemplate ? creatureTemplate->Name : std::string();
    }

    uint64 RawGuid(Unit const* unit)
    {
        return unit ? unit->GetGUID().GetRawValue() : 0;
    }

    bool IsSignificantDamage(Unit const* source, ObjectGuid sourceGuid, Unit const* target, uint32 amount)
    {
        Creature const* enemy = target ? target->ToCreature() : nullptr;
        if (!amount || !enemy || enemy->IsCharmedOwnedByPlayerOrPlayer() || enemy->IsCritter() || enemy->IsTotem())
            return false;
        return sourceGuid.IsPlayer() || (source && source->IsCharmedOwnedByPlayerOrPlayer());
    }

    struct RosterRecord
    {
        uint64 digest = 0;
        int64 lastCheckMs = 0;
    };

    struct EncounterIdentity
    {
        std::optional<uint32> entry;
        std::string name;
    };

    struct InstanceState
    {
        std::mutex lock;
        Map* registryKey = nullptr;
        Map* map = nullptr;
        uint32 mapId = 0;
        bool isRaid = false;
        bool isNonRaidDungeon = false;
        uint8 spawnMode = 0;
        bool worldBossMap = false;
        bool active = true;
        std::unique_ptr<ICombatLogSink> sink;
        std::unordered_set<uint64> units;
        std::unordered_map<uint64, RosterRecord> roster;
        std::unordered_map<uint32, EncounterIdentity> encounters;
        WorldBossPullTracker worldBossPull;
        uint64 significantEvents = 0;

        void Push(int64 timeMs, CombatLogPayload&& payload)
        {
            sink->Push(CombatLogEvent{ timeMs, std::move(payload) });
        }

        void EnsureUnit(Unit const* unit, int64 timeMs)
        {
            if (!unit || unit->IsPlayer())
                return;
            uint64 const guid = unit->GetGUID().GetRawValue();
            if (!units.insert(guid).second)
                return;
            UnitEvent ev;
            ev.guid = guid;
            ev.entry = unit->GetEntry();
            ev.name = unit->GetName();
            ev.owner = unit->GetCharmerOrOwnerGUID().GetRawValue();
            ev.pet = unit->IsPet();
            if (Creature const* creature = unit->ToCreature())
                ev.boss = creature->isWorldBoss() || creature->IsDungeonBoss();
            Push(timeMs, std::move(ev));
        }

        void ApplyRoster(RosterSnapshot&& snapshot, int64 timeMs)
        {
            auto [record, inserted] = roster.try_emplace(snapshot.roster.guid);
            record->second.lastCheckMs = timeMs;
            if (!inserted && record->second.digest == snapshot.digest)
                return;
            record->second.digest = snapshot.digest;
            Push(timeMs, std::move(snapshot.roster));
        }
    };

    using StatePtr = std::shared_ptr<InstanceState>;

    enum class RosterCheck : uint8
    {
        FirstSight,
        Recheck,
        Force
    };

    class Collector
    {
    public:
        static Collector& Instance()
        {
            static Collector collector;
            return collector;
        }

        std::string const& GetBootId() const { return _bootId; }

        std::shared_ptr<Config const> GetConfig() const
        {
            std::shared_lock guard(_registryLock);
            return _config;
        }

        void SetSinkFactory(SinkFactory factory)
        {
            std::unique_lock guard(_registryLock);
            _factory = std::move(factory);
        }

        void SetShuttingDown()
        {
            _shuttingDown.store(true, std::memory_order_relaxed);
        }

        void ApplyConfig(Config cfg)
        {
            std::shared_ptr<Config const> applied = std::make_shared<Config const>(std::move(cfg));
            std::vector<StatePtr> states;
            {
                std::unique_lock guard(_registryLock);
                _config = applied;
                for (auto const& [key, state] : _states)
                    states.push_back(state);
            }
            for (StatePtr const& state : states)
                if (!IsEligibleMap(state->mapId, state->isRaid, state->isNonRaidDungeon, state->spawnMode, *applied))
                    Retire(state, EndReason::Destroy, true);
        }

        void TryActivate(Map* map)
        {
            if (!map || Find(map))
                return;
            if (map->Instanceable() && !map->GetInstanceId())
                return;

            std::shared_ptr<Config const> const cfg = GetConfig();
            if (!IsEligible(map, *cfg))
                return;
            SinkFactory factory;
            {
                std::shared_lock guard(_registryLock);
                factory = _factory;
            }
            if (!factory)
            {
                if (!_missingFactoryLogged.exchange(true))
                    LOG_WARN("module", "CoaCombatLog: enabled but no combat log sink is registered, nothing is logged");
                return;
            }

            int64 const createdMs = NowMs();
            MetaEvent meta;
            meta.realm = cfg->realmName;
            meta.boot = _bootId;
            meta.mapId = map->GetId();
            meta.instanceId = map->GetInstanceId();
            meta.uid = BuildInstanceUid(meta.realm, meta.boot, meta.mapId, meta.instanceId, uint64(createdMs));
            meta.difficulty = map->GetSpawnMode();
            meta.kind = ClassifyMap(meta.mapId, map->IsRaid(), *cfg);

            std::unique_ptr<ICombatLogSink> sink = factory(meta, *cfg);
            if (!sink)
                return;
            sink->Push(CombatLogEvent{ createdMs, meta });

            StatePtr state = std::make_shared<InstanceState>();
            state->registryKey = map;
            state->map = map;
            state->mapId = meta.mapId;
            state->isRaid = map->IsRaid();
            state->isNonRaidDungeon = map->IsNonRaidDungeon();
            state->spawnMode = map->GetSpawnMode();
            state->worldBossMap = meta.kind == InstanceKind::WorldBoss;
            state->sink = std::move(sink);

            bool inserted = false;
            {
                std::unique_lock guard(_registryLock);
                if (IsEligible(map, *_config) && !_states.contains(map))
                {
                    _states.emplace(map, state);
                    _generation.fetch_add(1, std::memory_order_acq_rel);
                    inserted = true;
                }
            }
            if (!inserted)
            {
                state->sink->Close(EndReason::Destroy, true);
                return;
            }

            std::lock_guard guard(state->lock);
            if (state->active)
                map->SetCombatLoggingEnabled(true);
        }

        void Deactivate(Map* map)
        {
            StatePtr state;
            {
                std::unique_lock guard(_registryLock);
                auto const itr = _states.find(map);
                if (itr == _states.end())
                    return;
                state = itr->second;
                _states.erase(itr);
                _generation.fetch_add(1, std::memory_order_acq_rel);
            }
            Retire(state, _shuttingDown.load(std::memory_order_relaxed) ? EndReason::Shutdown : EndReason::Destroy,
                false);
        }

        void DeactivateAll(EndReason reason)
        {
            std::vector<StatePtr> states;
            {
                std::unique_lock guard(_registryLock);
                for (auto const& [key, state] : _states)
                    states.push_back(state);
                _states.clear();
                _generation.fetch_add(1, std::memory_order_acq_rel);
            }
            for (StatePtr const& state : states)
                Retire(state, reason, true);
        }

        StatePtr Find(Map* map)
        {
            struct Cache
            {
                Map* map = nullptr;
                uint64 generation = 0;
                StatePtr state;
            };
            thread_local Cache cache;

            uint64 const generation = _generation.load(std::memory_order_acquire);
            if (cache.map == map && cache.generation == generation)
                return cache.state;

            StatePtr state;
            {
                std::shared_lock guard(_registryLock);
                auto const itr = _states.find(map);
                if (itr != _states.end())
                    state = itr->second;
            }
            cache.map = map;
            cache.generation = generation;
            cache.state = state;
            return state;
        }

        // Records one combat event: roster lines for the players involved are built outside the instance lock, then
        // the unit lines and the event itself are pushed under it.
        template<class Emit>
        void Record(Map* map, std::array<Unit const*, 2> units, RosterCheck check, Emit&& emit)
        {
            StatePtr const state = map ? Find(map) : nullptr;
            if (!state)
                return;

            int64 const now = NowMs();
            std::array<Player const*, 2> due = { };
            std::size_t dueCount = 0;
            {
                std::lock_guard guard(state->lock);
                if (!state->active)
                    return;
                for (Unit const* unit : units)
                {
                    Player const* player = unit ? unit->ToPlayer() : nullptr;
                    if (!player || (dueCount && due[0] == player))
                        continue;
                    auto const record = state->roster.find(player->GetGUID().GetRawValue());
                    bool const known = record != state->roster.end();
                    bool const recheck = known && (check == RosterCheck::Force || (check == RosterCheck::Recheck &&
                        now - record->second.lastCheckMs >= ROSTER_RECHECK_INTERVAL_MS));
                    if (!known || recheck)
                    {
                        if (recheck)
                            record->second.lastCheckMs = now;
                        due[dueCount++] = player;
                    }
                }
                if (!dueCount)
                {
                    EmitLocked(*state, units, now, emit);
                    return;
                }
            }

            std::array<RosterSnapshot, 2> snapshots;
            for (std::size_t i = 0; i < dueCount; ++i)
                snapshots[i] = BuildRoster(due[i]);

            std::lock_guard guard(state->lock);
            if (!state->active)
                return;
            for (std::size_t i = 0; i < dueCount; ++i)
                state->ApplyRoster(std::move(snapshots[i]), now);
            EmitLocked(*state, units, now, emit);
        }

        void StartEncounter(Map* map, uint32 encounterId, uint32 bossEntry, char const* bossName)
        {
            StatePtr const state = Find(map);
            if (!state || state->worldBossMap)
                return;

            EncounterIdentity identity;
            Creature const* boss = nullptr;
            if (bossEntry)
            {
                identity.entry = bossEntry;
                identity.name = bossName ? std::string(bossName) : CreatureName(bossEntry);
            }
            else if ((boss = ResolveEngagedBoss(map, encounterId)))
            {
                identity.entry = boss->GetEntry();
                identity.name = boss->GetName();
            }
            else if (bossName)
                identity.name = bossName;

            std::vector<RosterSnapshot> rosters = BuildMapRosters(map);
            int64 const now = NowMs();
            std::lock_guard guard(state->lock);
            if (!state->active)
                return;
            for (RosterSnapshot& roster : rosters)
                state->ApplyRoster(std::move(roster), now);
            state->EnsureUnit(boss, now);
            state->encounters[encounterId] = identity;
            ++state->significantEvents;
            state->Push(now, EncounterStartEvent{ encounterId, identity.entry, identity.name });
        }

        void EndEncounter(Map* map, uint32 encounterId, uint32 bossEntry, char const* bossName, bool kill)
        {
            StatePtr const state = Find(map);
            if (!state || state->worldBossMap)
                return;

            int64 const now = NowMs();
            std::lock_guard guard(state->lock);
            if (!state->active)
                return;
            EncounterIdentity identity;
            if (auto const itr = state->encounters.find(encounterId); itr != state->encounters.end())
            {
                identity = std::move(itr->second);
                state->encounters.erase(itr);
            }
            if (bossEntry)
                identity.entry = bossEntry;
            if (bossName && identity.name.empty())
                identity.name = bossName;
            state->Push(now, EncounterEndEvent{ encounterId, identity.entry, identity.name, kill });
        }

        void StartWorldBossPull(Creature const* boss)
        {
            Map* map = boss->FindMap();
            if (!map || !map->IsCombatLoggingEnabled())
                return;
            StatePtr const state = Find(map);
            if (!state || !state->worldBossMap)
                return;

            {
                std::lock_guard guard(state->lock);
                if (!state->active || state->worldBossPull.IsOpen())
                    return;
            }

            std::vector<RosterSnapshot> rosters = BuildMapRosters(map);
            int64 const now = NowMs();
            std::lock_guard guard(state->lock);
            if (!state->active ||
                !state->worldBossPull.TryStart(boss->GetGUID().GetRawValue(), boss->GetEntry(), boss->GetName()))
                return;
            for (RosterSnapshot& roster : rosters)
                state->ApplyRoster(std::move(roster), now);
            state->EnsureUnit(boss, now);
            ++state->significantEvents;
            state->Push(now, EncounterStartEvent{ boss->GetEntry(), boss->GetEntry(), boss->GetName() });
        }

        void EndWorldBossPull(Creature const* boss, bool kill)
        {
            Map* map = boss->FindMap();
            if (!map || !map->IsCombatLoggingEnabled())
                return;
            StatePtr const state = Find(map);
            if (!state || !state->worldBossMap)
                return;

            int64 const now = NowMs();
            std::lock_guard guard(state->lock);
            if (!state->active)
                return;
            // enc_end repeats the identity of enc_start: the decoder drops an end whose id does not match.
            if (std::optional<ActiveWorldBossPull> const pull = state->worldBossPull.End(boss->GetGUID().GetRawValue()))
                state->Push(now, EncounterEndEvent{ pull->entry, pull->entry, pull->name, kill });
        }

    private:
        Collector() : _config(std::make_shared<Config const>()), _bootId(GenerateBootId()) { }

        static bool IsEligible(Map* map, Config const& cfg)
        {
            return IsEligibleMap(map->GetId(), map->IsRaid(), map->IsNonRaidDungeon(), map->GetSpawnMode(), cfg);
        }

        template<class Emit>
        static void EmitLocked(InstanceState& state, std::array<Unit const*, 2> const& units, int64 now, Emit& emit)
        {
            for (Unit const* unit : units)
                state.EnsureUnit(unit, now);
            emit(state, now);
        }

        // Stops logging an instance; the sink is closed outside the instance lock. When unregister is set the state
        // is also removed from the registry if it is still the one registered for its map.
        void Retire(StatePtr const& state, EndReason reason, bool unregister)
        {
            std::unique_ptr<ICombatLogSink> sink;
            uint64 significantEvents = 0;
            {
                std::lock_guard guard(state->lock);
                if (!unregister)
                    state->map = nullptr;
                if (!state->active)
                    return;
                state->active = false;
                if (state->map)
                    state->map->SetCombatLoggingEnabled(false);
                sink = std::move(state->sink);
                significantEvents = state->significantEvents;
            }
            if (unregister)
            {
                std::unique_lock guard(_registryLock);
                auto const itr = _states.find(state->registryKey);
                if (itr != _states.end() && itr->second == state)
                {
                    _states.erase(itr);
                    _generation.fetch_add(1, std::memory_order_acq_rel);
                }
            }
            if (sink)
                sink->Close(reason, significantEvents < GetConfig()->minSignificantEvents);
        }

        mutable std::shared_mutex _registryLock;
        std::shared_ptr<Config const> _config;
        SinkFactory _factory;
        std::unordered_map<Map*, StatePtr> _states;
        std::atomic<uint64> _generation{ 1 };
        std::string const _bootId;
        std::atomic<bool> _shuttingDown{ false };
        std::atomic<bool> _missingFactoryLogged{ false };
    };

    std::set<uint32> LoadMapIdList(char const* option, char const* fallback)
    {
        std::string const text = sConfigMgr->GetOption<std::string>(option, fallback);
        std::set<uint32> ids = ParseMapIdList(text);
        if (ids.empty() && text.find_first_not_of(" \t\r\n") != std::string::npos)
            LOG_WARN("module", "CoaCombatLog: {} \"{}\" holds no valid map id, using an empty list", option, text);
        return ids;
    }

    Config LoadConfig()
    {
        Config defaults;
        Config cfg;
        cfg.enabled = sConfigMgr->GetOption<bool>("CoaCombatLog.Enable", defaults.enabled);
        cfg.logDungeons = sConfigMgr->GetOption<bool>("CoaCombatLog.LogDungeons", defaults.logDungeons);
        cfg.logRaids = sConfigMgr->GetOption<bool>("CoaCombatLog.LogRaids", defaults.logRaids);
        cfg.logWorldBosses = sConfigMgr->GetOption<bool>("CoaCombatLog.LogWorldBosses", defaults.logWorldBosses);
        cfg.dungeonMinSpawnMode = sConfigMgr->GetOption<uint8>("CoaCombatLog.DungeonMinSpawnMode",
            defaults.dungeonMinSpawnMode);
        cfg.realmName = sConfigMgr->GetOption<std::string>("CoaCombatLog.RealmName", defaults.realmName);
        cfg.spoolDir = sConfigMgr->GetOption<std::string>("CoaCombatLog.SpoolDir", defaults.spoolDir);
        cfg.spoolMaxBytes = sConfigMgr->GetOption<uint64>("CoaCombatLog.SpoolMaxBytes", defaults.spoolMaxBytes);
        cfg.flushIntervalMs = sConfigMgr->GetOption<uint32>("CoaCombatLog.FlushIntervalMs", defaults.flushIntervalMs);
        cfg.queueCapacity = sConfigMgr->GetOption<uint32>("CoaCombatLog.QueueCapacity", defaults.queueCapacity);
        cfg.worldBossMapIds = LoadMapIdList("CoaCombatLog.WorldBossMapIds", "880,881,882,883,884,889,890");
        cfg.raidMapIds = LoadMapIdList("CoaCombatLog.RaidMapIds", "249,309,409,469,509,531,533");
        cfg.minSignificantEvents = sConfigMgr->GetOption<uint32>("CoaCombatLog.MinSignificantEvents",
            defaults.minSignificantEvents);

        if (cfg.realmName.empty())
        {
            LOG_WARN("module", "CoaCombatLog: RealmName is empty, using \"{}\"", defaults.realmName);
            cfg.realmName = defaults.realmName;
        }
        if (cfg.spoolDir.empty())
        {
            LOG_WARN("module", "CoaCombatLog: SpoolDir is empty, using \"{}\"", defaults.spoolDir);
            cfg.spoolDir = defaults.spoolDir;
        }
        if (!cfg.spoolMaxBytes)
        {
            LOG_WARN("module", "CoaCombatLog: SpoolMaxBytes must be positive, using {}", defaults.spoolMaxBytes);
            cfg.spoolMaxBytes = defaults.spoolMaxBytes;
        }
        if (!cfg.flushIntervalMs)
        {
            LOG_WARN("module", "CoaCombatLog: FlushIntervalMs must be positive, using {}", defaults.flushIntervalMs);
            cfg.flushIntervalMs = defaults.flushIntervalMs;
        }
        if (!cfg.queueCapacity)
        {
            LOG_WARN("module", "CoaCombatLog: QueueCapacity must be positive, using {}", defaults.queueCapacity);
            cfg.queueCapacity = defaults.queueCapacity;
        }
        if (cfg.dungeonMinSpawnMode > 3)
            LOG_WARN("module", "CoaCombatLog: DungeonMinSpawnMode {} is above every dungeon difficulty, "
                "no dungeon is logged", cfg.dungeonMinSpawnMode);
        return cfg;
    }

    class coa_combatlog_world : public WorldScript
    {
    public:
        coa_combatlog_world() : WorldScript("coa_combatlog_world",
            { WORLDHOOK_ON_AFTER_CONFIG_LOAD, WORLDHOOK_ON_SHUTDOWN, WORLDHOOK_ON_AFTER_UNLOAD_ALL_MAPS }) { }

        void OnAfterConfigLoad(bool reload) override
        {
            Config cfg = LoadConfig();
            LOG_INFO("module", "CoaCombatLog: {} (dungeons {} from spawn mode {}, raids {}, world bosses {}), boot {}",
                cfg.enabled ? "enabled" : "disabled", cfg.logDungeons, cfg.dungeonMinSpawnMode, cfg.logRaids,
                cfg.logWorldBosses, Collector::Instance().GetBootId());
            Collector::Instance().ApplyConfig(std::move(cfg));
            if (reload)
                LOG_INFO("module", "CoaCombatLog: configuration reloaded");
        }

        void OnShutdown() override
        {
            Collector::Instance().SetShuttingDown();
        }

        void OnAfterUnloadAllMaps() override
        {
            Collector::Instance().DeactivateAll(EndReason::Shutdown);
        }
    };

    class coa_combatlog_maps : public AllMapScript
    {
    public:
        coa_combatlog_maps() : AllMapScript("coa_combatlog_maps",
            { ALLMAPHOOK_ON_CREATE_MAP, ALLMAPHOOK_ON_DESTROY_MAP, ALLMAPHOOK_ON_PLAYER_ENTER_ALL }) { }

        void OnCreateMap(Map* map) override
        {
            Collector::Instance().TryActivate(map);
        }

        void OnDestroyMap(Map* map) override
        {
            Collector::Instance().Deactivate(map);
        }

        void OnPlayerEnterAll(Map* map, Player* player) override
        {
            Collector& collector = Collector::Instance();
            collector.TryActivate(map);
            if (map->IsCombatLoggingEnabled())
                collector.Record(map, { player, nullptr }, RosterCheck::Force, [](InstanceState&, int64) { });
        }
    };

    class coa_combatlog_world_bosses : public UnitScript
    {
    public:
        coa_combatlog_world_bosses() : UnitScript("coa_combatlog_world_bosses", true,
            { UNITHOOK_ON_UNIT_ENTER_COMBAT, UNITHOOK_ON_UNIT_ENTER_EVADE_MODE }) { }

        void OnUnitEnterCombat(Unit* unit, Unit* /*victim*/) override
        {
            if (Creature const* boss = WorldBoss(unit))
                Collector::Instance().StartWorldBossPull(boss);
        }

        void OnUnitEnterEvadeMode(Unit* unit, uint8 /*evadeReason*/) override
        {
            if (Creature const* boss = WorldBoss(unit))
                Collector::Instance().EndWorldBossPull(boss, false);
        }

    private:
        static Creature const* WorldBoss(Unit const* unit)
        {
            Creature const* creature = unit ? unit->ToCreature() : nullptr;
            return creature && creature->isWorldBoss() ? creature : nullptr;
        }
    };

    Creature const* WorldBossOf(Unit const* unit)
    {
        Creature const* creature = unit ? unit->ToCreature() : nullptr;
        return creature && creature->isWorldBoss() && creature->IsAlive() ? creature : nullptr;
    }

    class coa_combatlog_events : public CombatLogScript
    {
    public:
        coa_combatlog_events() : CombatLogScript("coa_combatlog_events",
            { COMBATLOGHOOK_ON_DAMAGE, COMBATLOGHOOK_ON_MISS, COMBATLOGHOOK_ON_HEAL, COMBATLOGHOOK_ON_AURA,
              COMBATLOGHOOK_ON_CAST, COMBATLOGHOOK_ON_DISPEL, COMBATLOGHOOK_ON_ENERGIZE, COMBATLOGHOOK_ON_DEATH,
              COMBATLOGHOOK_ON_ENCOUNTER_STATE, COMBATLOGHOOK_ON_MYTHIC_PLUS_START,
              COMBATLOGHOOK_ON_MYTHIC_PLUS_END }) { }

        void OnCombatLogDamage(Map* map, Unit const* source, ObjectGuid sourceGuid, Unit const* target, uint32 spellId,
            uint32 schoolMask, CombatLogDamageKind kind, uint32 amount, uint32 overkill, uint32 absorbed,
            uint32 resisted, uint32 blocked, bool crit) override
        {
            if (!target)
                return;
            Collector& collector = Collector::Instance();
            if (Creature const* boss = WorldBossOf(target))
                collector.StartWorldBossPull(boss);
            else if (Creature const* attacker = WorldBossOf(source))
                collector.StartWorldBossPull(attacker);

            bool const significant = IsSignificantDamage(source, sourceGuid, target, amount);
            DamageEvent ev{ sourceGuid.GetRawValue(), RawGuid(target), spellId, schoolMask, kind, amount, overkill,
                absorbed, resisted, blocked, crit };
            collector.Record(map, { source, target }, RosterCheck::FirstSight, [&](InstanceState& state, int64 now)
            {
                if (significant)
                    ++state.significantEvents;
                state.Push(now, std::move(ev));
            });
        }

        void OnCombatLogMiss(Map* map, Unit const* source, Unit const* target, uint32 spellId, bool isSpell,
            uint8 missInfo, uint32 absorbed) override
        {
            if (!target || missInfo == SPELL_MISS_NONE || missInfo > SPELL_MISS_REFLECT)
                return;
            MissEvent ev{ RawGuid(source), RawGuid(target), spellId, isSpell, missInfo,
                missInfo == SPELL_MISS_ABSORB ? absorbed : 0 };
            Collector::Instance().Record(map, { source, target }, RosterCheck::FirstSight,
                [&](InstanceState& state, int64 now) { state.Push(now, std::move(ev)); });
        }

        void OnCombatLogHeal(Map* map, Unit const* source, ObjectGuid sourceGuid, Unit const* target, uint32 spellId,
            bool isPeriodic, uint32 amount, uint32 overheal, uint32 absorbed, bool crit) override
        {
            if (!target)
                return;
            HealEvent ev{ sourceGuid.GetRawValue(), RawGuid(target), spellId, isPeriodic, amount, overheal, absorbed,
                crit };
            Collector::Instance().Record(map, { source, target }, RosterCheck::FirstSight,
                [&](InstanceState& state, int64 now) { state.Push(now, std::move(ev)); });
        }

        void OnCombatLogAura(Map* map, Unit const* caster, ObjectGuid casterGuid, Unit const* target, uint32 spellId,
            CombatLogAuraOp op, uint16 stacks, bool isDebuff) override
        {
            if (!target)
                return;
            AuraEvent ev{ casterGuid.GetRawValue(), RawGuid(target), spellId, op, stacks, isDebuff };
            Collector::Instance().Record(map, { caster, target }, RosterCheck::FirstSight,
                [&](InstanceState& state, int64 now) { state.Push(now, std::move(ev)); });
        }

        void OnCombatLogCast(Map* map, Unit const* caster, Unit const* target, uint32 spellId, bool isGo) override
        {
            if (!caster)
                return;
            CastEvent ev{ RawGuid(caster), RawGuid(target), spellId, isGo };
            Collector::Instance().Record(map, { caster, target }, RosterCheck::Recheck,
                [&](InstanceState& state, int64 now) { state.Push(now, std::move(ev)); });
        }

        void OnCombatLogDispel(Map* map, Unit const* caster, Unit const* target, uint32 spellId, uint32 extraSpellId,
            CombatLogDispelOp op) override
        {
            if (!caster || !target)
                return;
            DispelEvent ev{ RawGuid(caster), RawGuid(target), spellId, extraSpellId, op };
            Collector::Instance().Record(map, { caster, target }, RosterCheck::FirstSight,
                [&](InstanceState& state, int64 now) { state.Push(now, std::move(ev)); });
        }

        void OnCombatLogEnergize(Map* map, Unit const* source, ObjectGuid sourceGuid, Unit const* target,
            uint32 spellId, uint8 powerType, uint32 amount) override
        {
            if (!target)
                return;
            PowerEvent ev{ sourceGuid.GetRawValue(), RawGuid(target), spellId, powerType, amount };
            Collector::Instance().Record(map, { source, target }, RosterCheck::FirstSight,
                [&](InstanceState& state, int64 now) { state.Push(now, std::move(ev)); });
        }

        void OnCombatLogDeath(Map* map, Unit const* victim, Unit const* killer) override
        {
            if (!victim)
                return;
            DeathEvent ev{ RawGuid(victim), RawGuid(killer) };
            Collector& collector = Collector::Instance();
            collector.Record(map, { victim, killer }, RosterCheck::FirstSight,
                [&](InstanceState& state, int64 now) { state.Push(now, std::move(ev)); });

            Creature const* creature = victim->ToCreature();
            if (creature && creature->isWorldBoss())
                collector.EndWorldBossPull(creature, true);
        }

        void OnCombatLogEncounterState(Map* map, uint32 encounterId, uint32 bossEntry, char const* bossName,
            uint8 state) override
        {
            switch (state)
            {
                case IN_PROGRESS:
                    Collector::Instance().StartEncounter(map, encounterId, bossEntry, bossName);
                    break;
                case DONE:
                case FAIL:
                case NOT_STARTED:
                    Collector::Instance().EndEncounter(map, encounterId, bossEntry, bossName, state == DONE);
                    break;
                default:
                    break;
            }
        }

        void OnCombatLogMythicPlusStart(Map* map, uint32 lfgId, uint32 level, std::vector<uint32> const& affixes,
            uint32 timeLimitMs, uint32 forcesReq) override
        {
            MythicPlusStartEvent ev{ lfgId, uint16(std::min<uint32>(level, 0xFFFF)), affixes, timeLimitMs,
                forcesReq };
            Collector::Instance().Record(map, { nullptr, nullptr }, RosterCheck::FirstSight,
                [&](InstanceState& state, int64 now) { state.Push(now, std::move(ev)); });
        }

        void OnCombatLogMythicPlusEnd(Map* map, bool completed, bool timed, uint32 elapsedMs, uint32 forces,
            uint32 forcesReq) override
        {
            MythicPlusEndEvent ev{ completed, timed, elapsedMs, forces, forcesReq };
            Collector::Instance().Record(map, { nullptr, nullptr }, RosterCheck::FirstSight,
                [&](InstanceState& state, int64 now) { state.Push(now, std::move(ev)); });
        }
    };
}

void SetSinkFactory(SinkFactory factory)
{
    Collector::Instance().SetSinkFactory(std::move(factory));
}

std::shared_ptr<Config const> CurrentConfig()
{
    return Collector::Instance().GetConfig();
}

std::string const& BootId()
{
    return Collector::Instance().GetBootId();
}
}

void AddCoaCombatLogScripts()
{
    new CoaCombatLog::coa_combatlog_world();
    new CoaCombatLog::coa_combatlog_maps();
    new CoaCombatLog::coa_combatlog_world_bosses();
    new CoaCombatLog::coa_combatlog_events();
}
