#include "CombatLogCollector.h"

#include "AllMapScript.h"
#include "AscensionAverageItemLevel.h"
#include "AscensionBossControlRolesPolicy.h"
#include "AscensionCoATalentState.h"
#include "AscensionSpecialization.h"
#include "CombatLogScript.h"
#include "CombatLogSpool.h"
#include "Config.h"
#include "Creature.h"
#include "Guild.h"
#include "InstanceScript.h"
#include "Item.h"
#include "Log.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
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

namespace CoaCombatLog
{
namespace
{
    constexpr int64 ROSTER_RECHECK_INTERVAL_MS = 2000;
    constexpr int64 OPEN_WORLD_LIVENESS_INTERVAL_MS = 1000;

    static_assert(UNIT_STATE_MAX_POWERS == MAX_POWERS);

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

    bool IsUnitInScope(Unit const* unit, SpatialScope const& scope)
    {
        return unit && IsInSpatialScope(scope, unit->GetPositionX(), unit->GetPositionY(), unit->GetPhaseMask());
    }

    std::vector<RosterSnapshot> BuildMapRosters(Map* map, std::optional<SpatialScope> const& scope = std::nullopt)
    {
        std::vector<RosterSnapshot> rosters;
        for (auto const& reference : map->GetPlayers())
            if (Player const* player = reference.GetSource())
                if (!scope || IsUnitInScope(player, *scope))
                    rosters.push_back(BuildRoster(player));
        return rosters;
    }

    static_assert(WORLD_BOSS_TYPE_FLAG == CREATURE_TYPE_FLAG_BOSS_MOB);
    static_assert(WORLD_BOSS_RANK == CREATURE_ELITE_WORLDBOSS);

    bool IsWorldBossCreature(Creature const* creature)
    {
        CreatureTemplate const* tmpl = creature ? creature->GetCreatureTemplate() : nullptr;
        return tmpl && IsWorldBossTemplate(creature->IsPet(), tmpl->type_flags, tmpl->rank);
    }

    bool IsEngagedBoss(Creature const* creature)
    {
        return creature && creature->IsAlive() && creature->IsInCombat() && !creature->IsCharmedOwnedByPlayerOrPlayer()
            && (creature->IsDungeonBoss() || IsWorldBossCreature(creature));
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

    ObjectGuid ResolveUnitOwnerGuid(Unit const* unit)
    {
        if (!unit)
            return ObjectGuid::Empty;
        ObjectGuid const self = unit->GetGUID();
        if (ObjectGuid const owner = unit->GetCharmerOrOwnerGUID(); owner && owner != self)
            return owner;
        if (ObjectGuid const creator = unit->GetCreatorGUID(); creator && creator != self)
            return creator;
        if (TempSummon const* summon = unit->ToTempSummon())
            if (ObjectGuid const summoner = summon->GetSummonerGUID(); summoner && summoner != self)
                return summoner;
        return ObjectGuid::Empty;
    }

    bool IsSignificantDamage(Unit const* source, ObjectGuid sourceGuid, Unit const* target, uint32 amount)
    {
        Creature const* enemy = target ? target->ToCreature() : nullptr;
        if (!amount || !enemy || enemy->IsCharmedOwnedByPlayerOrPlayer() || ResolveUnitOwnerGuid(enemy).IsPlayer()
            || enemy->IsCritter() || enemy->IsTotem())
            return false;
        return sourceGuid.IsPlayer()
            || (source && (source->IsCharmedOwnedByPlayerOrPlayer() || ResolveUnitOwnerGuid(source).IsPlayer()));
    }

    UnitStateSample SampleUnitState(Unit const* unit)
    {
        UnitStateSample sample;
        sample.health = unit->GetHealth();
        sample.maxHealth = unit->GetMaxHealth();
        for (uint8 power = 0; power < MAX_POWERS; ++power)
        {
            uint32 const current = unit->GetPower(Powers(power));
            uint32 const maximum = unit->GetMaxPower(Powers(power));
            if (current || maximum)
                sample.AddPower(power, current, maximum);
        }
        return sample;
    }

    struct RosterRecord
    {
        uint64 digest = 0;
        int64 lastCheckMs = 0;
        bool retry = false;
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
        bool scopedOpenWorld = false;
        std::optional<SpatialScope> spatialScope;
        uint64 openWorldBossGuid = 0;
        uint32 openWorldBossEntry = 0;
        std::string openWorldBossName;
        bool active = true;
        bool openWorldEncounterOpen = false;
        std::unique_ptr<ICombatLogSink> sink;
        UnitRegistry units;
        std::vector<uint64> bossGuids;
        std::vector<uint64> encounterBossGuids;
        UnitStateTracker unitStates;
        int64 lastStateSampleMs = 0;
        int64 openWorldStartMs = 0;
        std::optional<std::chrono::steady_clock::time_point> lastOpenWorldLivenessAt;
        std::atomic<bool> needsMapUpdates{ false };
        std::unordered_map<uint64, RosterRecord> roster;
        std::unordered_map<uint32, EncounterIdentity> encounters;
        struct PendingWorldBossEnd
        {
            uint64 guid = 0;
            bool kill = false;
        };

        WorldBossPullTracker worldBossPull;
        std::optional<PendingWorldBossEnd> pendingWorldBossEnd;
        std::optional<std::chrono::steady_clock::time_point> pendingRotateAt;
        uint64 significantEvents = 0;

        bool HasPendingWork() const { return pendingWorldBossEnd.has_value() || pendingRotateAt.has_value(); }

        bool HasOpenEncounter() const
        {
            return !encounters.empty() || worldBossPull.IsOpen() || openWorldEncounterOpen;
        }

        bool NeedsMapUpdates() const { return HasPendingWork() || HasOpenEncounter(); }

        bool Push(int64 timeMs, CombatLogPayload&& payload)
        {
            return sink->Push(CombatLogEvent{ timeMs, std::move(payload) });
        }

        bool EnsureUnit(Unit const* unit, int64 timeMs)
        {
            if (!unit)
                return true;
            uint64 const guid = unit->GetGUID().GetRawValue();
            if (unit->IsPlayer())
            {
                auto const record = roster.find(guid);
                return record != roster.end() && !record->second.retry;
            }
            ObjectGuid const ownerGuid = ResolveUnitOwnerGuid(unit);
            bool boss = false;
            if (Creature const* creature = unit->ToCreature())
                boss = IsWorldBossCreature(creature) || creature->IsDungeonBoss() ||
                    (scopedOpenWorld && guid == openWorldBossGuid);
            UnitSnapshot const snapshot{ unit->GetEntry(), ownerGuid.GetRawValue(), unit->IsPet(), boss };
            if (snapshot.boss && std::find(bossGuids.begin(), bossGuids.end(), guid) == bossGuids.end())
                bossGuids.push_back(guid);
            if (!units.NeedsEmit(guid, snapshot))
                return true;
            UnitEvent ev;
            ev.guid = guid;
            ev.entry = snapshot.entry;
            ev.name = unit->GetName();
            ev.owner = snapshot.owner;
            ev.pet = snapshot.pet;
            ev.boss = snapshot.boss;
            if (!Push(timeMs, std::move(ev)))
                return false;
            units.MarkEmitted(guid, snapshot);
            return true;
        }

        void ForgetUnits()
        {
            units.Clear();
            bossGuids.clear();
            encounterBossGuids.clear();
            unitStates.Clear();
        }

        bool IsStateSampleDue(int64 timeMs, uint32 intervalMs) const
        {
            return intervalMs && HasOpenEncounter() && timeMs - lastStateSampleMs >= int64(intervalMs);
        }

        // Writes the state of the players of the map and of its engaged bosses that differs from their last line.
        // Runs on the map's update thread only.
        void SampleUnitStates(Map* map, int64 timeMs, uint32 intervalMs)
        {
            if (!intervalMs || !map)
                return;
            lastStateSampleMs = timeMs;
            auto const sample = [&](Unit const* unit)
            {
                uint64 const guid = unit->GetGUID().GetRawValue();
                UnitStateSample const state = SampleUnitState(unit);
                if (std::optional<UnitStateEvent> ev = unitStates.Diff(guid, state))
                    if (Push(timeMs, std::move(*ev)))
                        unitStates.MarkEmitted(guid, state);
            };
            for (auto const& reference : map->GetPlayers())
            {
                Player const* player = reference.GetSource();
                if (!player || (spatialScope && !IsUnitInScope(player, *spatialScope)))
                    continue;
                if (!EnsureUnit(player, timeMs))
                    ApplyRoster(BuildRoster(player), timeMs);
                if (EnsureUnit(player, timeMs))
                    sample(player);
            }
            for (uint64 guid : bossGuids)
            {
                Creature const* boss = map->GetCreature(ObjectGuid(guid));
                if (!boss || (spatialScope && guid != openWorldBossGuid && !IsUnitInScope(boss, *spatialScope)))
                    continue;
                bool engaged = std::find(encounterBossGuids.begin(), encounterBossGuids.end(), guid)
                    != encounterBossGuids.end();
                if (!engaged && boss->IsAlive() && boss->IsInCombat())
                {
                    encounterBossGuids.push_back(guid);
                    engaged = true;
                }
                if (engaged && EnsureUnit(boss, timeMs))
                    sample(boss);
            }
        }

        // Every encounter starts from a full line per unit, so that a fight never depends on an earlier one. The
        // bosses engaged so far are kept while another encounter is still open.
        void BeginUnitStates(Map* map, int64 timeMs, uint32 intervalMs, bool otherEncounterOpen)
        {
            unitStates.Clear();
            if (!otherEncounterOpen)
                encounterBossGuids.clear();
            SampleUnitStates(map, timeMs, intervalMs);
        }

        void ApplyRoster(RosterSnapshot&& snapshot, int64 timeMs)
        {
            auto [record, inserted] = roster.try_emplace(snapshot.roster.guid);
            record->second.lastCheckMs = timeMs;
            if (!inserted && !record->second.retry && record->second.digest == snapshot.digest)
                return;
            record->second.retry = !Push(timeMs, std::move(snapshot.roster));
            if (!record->second.retry)
                record->second.digest = snapshot.digest;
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

        uint32 StateSampleIntervalMs() const { return _stateSampleIntervalMs.load(std::memory_order_relaxed); }

        int32 PendingMapUpdates() const { return _pendingMapUpdates.load(std::memory_order_relaxed); }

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
                _stateSampleIntervalMs.store(applied->stateSampleIntervalMs, std::memory_order_relaxed);
                for (auto const& [key, state] : _states)
                    states.push_back(state);
            }
            for (StatePtr const& state : states)
            {
                bool const keep = state->scopedOpenWorld
                    ? IsOpenWorldEncounterEligible(state->mapId, *applied)
                    : (IsEligibleMap(state->mapId, state->isRaid, state->isNonRaidDungeon, state->spawnMode,
                        *applied) && state->worldBossMap == IsWorldBossMap(state->mapId, *applied));
                if (!keep)
                    Retire(state, EndReason::Destroy, true);
            }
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
                    LOG_WARN("module.combatlog",
                        "CoaCombatLog: enabled but no combat log sink is registered, nothing is logged");
                return;
            }

            int64 const createdMs = _createdMs.Next(NowMs());
            MetaEvent const meta = BuildMeta(map, *cfg, createdMs);
            std::unique_ptr<ICombatLogSink> sink = factory(meta, *cfg);
            if (!sink)
                return;
            if (!sink->Push(CombatLogEvent{ createdMs, meta }))
            {
                sink->Close(EndReason::Destroy, true);
                return;
            }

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
                if (IsEligible(map, *_config) && state->worldBossMap == IsWorldBossMap(state->mapId, *_config) &&
                    !_states.contains(map))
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
        void Record(Map* map, std::array<Unit const*, 3> units, RosterCheck check, Emit&& emit)
        {
            StatePtr const state = map ? Find(map) : nullptr;
            if (!state)
                return;
            if (state->spatialScope)
            {
                uint64 const bossGuid = state->openWorldBossGuid;
                bool const anyInScope = std::any_of(units.begin(), units.end(), [&](Unit const* unit)
                {
                    return IsUnitInScope(unit, *state->spatialScope) ||
                        (unit && bossGuid && unit->GetGUID().GetRawValue() == bossGuid);
                });
                if (!anyInScope)
                    return;
            }

            std::array<Player const*, 3> candidates = { };
            std::size_t candidateCount = 0;
            bool const resolvePetOwners = state->spatialScope.has_value();
            for (Unit const* unit : units)
            {
                if (!unit)
                    continue;
                Player const* player = unit->ToPlayer();
                if (!player && resolvePetOwners)
                    if (ObjectGuid const ownerGuid = ResolveUnitOwnerGuid(unit); ownerGuid.IsPlayer())
                        player = ObjectAccessor::GetPlayer(map, ownerGuid);
                if (player && std::find(candidates.begin(), candidates.begin() + candidateCount, player) ==
                    candidates.begin() + candidateCount)
                    candidates[candidateCount++] = player;
            }

            int64 const now = NowMs();
            std::array<Player const*, 3> due = { };
            std::size_t dueCount = 0;
            {
                std::lock_guard guard(state->lock);
                if (!state->active)
                    return;
                for (std::size_t i = 0; i < candidateCount; ++i)
                {
                    Player const* player = candidates[i];
                    auto const record = state->roster.find(player->GetGUID().GetRawValue());
                    bool const known = record != state->roster.end();
                    bool const recheck = known && (check == RosterCheck::Force || (check == RosterCheck::Recheck &&
                        now - record->second.lastCheckMs >= ROSTER_RECHECK_INTERVAL_MS));
                    if (!known || record->second.retry || recheck)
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

            std::array<RosterSnapshot, 3> snapshots;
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
            if (!state || state->worldBossMap || state->scopedOpenWorld)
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
            bool const wasOpen = state->HasOpenEncounter();
            EncounterStartEvent start{ encounterId, identity.entry, identity.name };
            MutatePending(*state, [&](InstanceState& s) { s.encounters[encounterId] = std::move(identity); });
            if (state->Push(now, std::move(start)))
                ++state->significantEvents;
            state->BeginUnitStates(map, now, StateSampleIntervalMs(), wasOpen);
        }

        void EndEncounter(Map* map, uint32 encounterId, uint32 bossEntry, char const* bossName, bool kill)
        {
            StatePtr const state = Find(map);
            if (!state || state->worldBossMap || state->scopedOpenWorld)
                return;

            int64 const now = NowMs();
            std::lock_guard guard(state->lock);
            if (!state->active)
                return;
            EncounterIdentity identity;
            if (auto const itr = state->encounters.find(encounterId); itr != state->encounters.end())
            {
                state->SampleUnitStates(map, now, StateSampleIntervalMs());
                identity = std::move(itr->second);
                MutatePending(*state, [&](InstanceState& s) { s.encounters.erase(itr); });
            }
            if (bossEntry)
                identity.entry = bossEntry;
            if (bossName && identity.name.empty())
                identity.name = bossName;
            state->Push(now, EncounterEndEvent{ encounterId, identity.entry, identity.name, kill });
        }

        void StartOpenWorldEncounter(Map* map, uint32 virtualMapId, Creature const* boss, float centerX, float centerY,
            float radius)
        {
            if (!map || !boss || !virtualMapId)
                return;
            std::shared_ptr<Config const> const cfg = GetConfig();
            if (!IsOpenWorldEncounterEligible(virtualMapId, *cfg))
                return;

            uint64 const bossGuid = boss->GetGUID().GetRawValue();
            if (StatePtr existing = Find(map))
            {
                if (!existing->scopedOpenWorld)
                    return;
                if (existing->openWorldBossGuid == bossGuid && existing->mapId == virtualMapId)
                {
                    bool active = false;
                    {
                        std::lock_guard guard(existing->lock);
                        active = existing->active;
                    }
                    if (active)
                        return;
                    UnregisterIfCurrent(existing);
                }
                else
                    RetireImpl(existing, EndReason::Destroy, true, map, false);
            }

            SinkFactory factory;
            {
                std::shared_lock guard(_registryLock);
                factory = _factory;
            }
            if (!factory)
            {
                if (!_missingFactoryLogged.exchange(true))
                    LOG_WARN("module.combatlog",
                        "CoaCombatLog: enabled but no combat log sink is registered, nothing is logged");
                return;
            }

            int64 const createdMs = _createdMs.Next(NowMs());
            MetaEvent const meta = BuildMetaFor(map, virtualMapId, InstanceKind::WorldBoss, *cfg, createdMs);
            std::unique_ptr<ICombatLogSink> sink = factory(meta, *cfg);
            if (!sink)
                return;
            if (!sink->Push(CombatLogEvent{ createdMs, meta }))
            {
                sink->Close(EndReason::Destroy, true);
                return;
            }

            SpatialScope const scope = MakeSpatialScope(centerX, centerY, radius, boss->GetPhaseMask());
            std::vector<RosterSnapshot> rosters = BuildMapRosters(map, scope);

            StatePtr state = std::make_shared<InstanceState>();
            state->registryKey = map;
            state->map = map;
            state->mapId = virtualMapId;
            state->isRaid = false;
            state->isNonRaidDungeon = false;
            state->spawnMode = map->GetSpawnMode();
            state->worldBossMap = false;
            state->scopedOpenWorld = true;
            state->spatialScope = scope;
            state->openWorldBossGuid = bossGuid;
            state->openWorldBossEntry = boss->GetEntry();
            state->openWorldBossName = boss->GetName();
            state->sink = std::move(sink);

            bool inserted = false;
            {
                std::unique_lock guard(_registryLock);
                if (IsOpenWorldEncounterEligible(virtualMapId, *_config) && !_states.contains(map))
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

            bool pushFailed = false;
            {
                std::lock_guard guard(state->lock);
                if (!state->active)
                    return;
                int64 const now = std::max(NowMs(), createdMs);
                for (RosterSnapshot& roster : rosters)
                    state->ApplyRoster(std::move(roster), now);
                state->EnsureUnit(boss, now);
                if (state->Push(now, EncounterStartEvent{ state->openWorldBossEntry, state->openWorldBossEntry,
                    state->openWorldBossName }))
                {
                    state->openWorldStartMs = now;
                    ++state->significantEvents;
                    MutatePending(*state, [](InstanceState& s) { s.openWorldEncounterOpen = true; });
                    state->BeginUnitStates(map, now, StateSampleIntervalMs(), false);
                    map->SetCombatLoggingEnabled(true);
                }
                else
                    pushFailed = true;
            }
            if (pushFailed)
                RetireImpl(state, EndReason::Destroy, true, nullptr, false, true);
        }

        void EndOpenWorldEncounter(Map* map, uint32 virtualMapId, Creature const* boss, bool kill)
        {
            if (!map || !boss || !virtualMapId)
                return;
            StatePtr const state = Find(map);
            if (!state || !state->scopedOpenWorld || state->mapId != virtualMapId ||
                state->openWorldBossGuid != boss->GetGUID().GetRawValue())
                return;
            RetireImpl(state, EndReason::Destroy, true, map, kill);
        }

        void StartWorldBossPull(Creature const* boss)
        {
            if (!boss || !boss->IsAlive() || boss->IsInEvadeMode())
                return;
            Map* map = boss->FindMap();
            if (!map || !map->IsCombatLoggingEnabled())
                return;
            StatePtr const state = Find(map);
            if (!state || !state->worldBossMap)
                return;

            uint64 const guid = boss->GetGUID().GetRawValue();
            uint64 owner = 0;
            bool rotatePending = false;
            {
                std::lock_guard guard(state->lock);
                if (!state->active)
                    return;
                if (!map->Instanceable())
                {
                    if (state->pendingWorldBossEnd)
                        return;
                    if (state->pendingRotateAt)
                    {
                        if (std::chrono::steady_clock::now() < *state->pendingRotateAt)
                            return;
                        MutatePending(*state, [](InstanceState& s) { s.pendingRotateAt.reset(); });
                        rotatePending = true;
                    }
                }
                else if (state->pendingWorldBossEnd)
                    MutatePending(*state, [&](InstanceState& s)
                    {
                        FlushPendingEndLocked(s, NowMs(), map, StateSampleIntervalMs());
                    });
                owner = state->worldBossPull.OwnerGuid();
                if (!rotatePending && owner == guid)
                    return;
            }

            if (rotatePending)
            {
                if (!Rotate(state, map))
                    return;
                owner = 0;
            }

            // The window belongs to another boss: keep it while that boss is still there, otherwise it was removed
            // without dying or evading (scripted despawn) and its window is closed as a wipe before this pull opens.
            if (owner)
            {
                Creature const* current = map->GetCreature(ObjectGuid(owner));
                if (current && current->IsInWorld() && current->IsAlive())
                    return;
                if (!CloseWorldBossPull(state, map, owner, false))
                    return;
            }

            std::vector<RosterSnapshot> rosters = BuildMapRosters(map);
            int64 const now = NowMs();
            std::lock_guard guard(state->lock);
            if (!state->active)
                return;
            bool started = false;
            MutatePending(*state, [&](InstanceState& s)
            {
                started = s.worldBossPull.TryStart(boss->GetGUID().GetRawValue(), boss->GetEntry(), boss->GetName());
            });
            if (!started)
                return;
            for (RosterSnapshot& roster : rosters)
                state->ApplyRoster(std::move(roster), now);
            state->EnsureUnit(boss, now);
            if (state->Push(now, EncounterStartEvent{ boss->GetEntry(), boss->GetEntry(), boss->GetName() }))
                ++state->significantEvents;
            state->BeginUnitStates(map, now, StateSampleIntervalMs(), false);
        }

        // Defers enc_end and stream rotation to OnMapUpdate so the killing blow dmg emitted after Unit::Kill
        // in the same tick lands inside the fight before enc_end, and trailing ticks land before Rotate().
        void ScheduleWorldBossEnd(Creature const* boss, bool kill)
        {
            Map* map = boss ? boss->FindMap() : nullptr;
            if (!map || !map->IsCombatLoggingEnabled())
                return;
            StatePtr const state = Find(map);
            if (!state || !state->worldBossMap)
                return;
            uint64 const guid = boss->GetGUID().GetRawValue();
            std::lock_guard guard(state->lock);
            if (!state->active || state->worldBossPull.OwnerGuid() != guid)
                return;
            MutatePending(*state, [&](InstanceState& s)
            {
                if (s.pendingWorldBossEnd)
                {
                    if (kill)
                        s.pendingWorldBossEnd->kill = true;
                    return;
                }
                s.pendingWorldBossEnd = InstanceState::PendingWorldBossEnd{ guid, kill };
            });
        }

        void OnMapUpdate(Map* map)
        {
            if (_pendingMapUpdates.load(std::memory_order_relaxed) == 0 || !map || !map->IsCombatLoggingEnabled())
                return;
            StatePtr const state = Find(map);
            if (!state || !state->needsMapUpdates.load(std::memory_order_relaxed))
                return;

            int64 const now = NowMs();
            bool rotateNow = false;
            bool retireStaleOpenWorld = false;
            {
                std::lock_guard guard(state->lock);
                if (!state->active)
                {
                    ClearPendingLocked(*state);
                    return;
                }
                if (state->scopedOpenWorld && state->openWorldEncounterOpen)
                {
                    auto const steadyNow = std::chrono::steady_clock::now();
                    if (!state->lastOpenWorldLivenessAt || steadyNow - *state->lastOpenWorldLivenessAt >=
                        std::chrono::milliseconds(OPEN_WORLD_LIVENESS_INTERVAL_MS))
                    {
                        state->lastOpenWorldLivenessAt = steadyNow;
                        Creature const* boss = map->GetCreature(ObjectGuid(state->openWorldBossGuid));
                        if (!boss || !boss->IsInWorld())
                            retireStaleOpenWorld = true;
                    }
                }
                if (!retireStaleOpenWorld)
                {
                    if (uint32 const intervalMs = StateSampleIntervalMs(); state->IsStateSampleDue(now, intervalMs))
                        state->SampleUnitStates(map, now, intervalMs);
                    if (!state->HasPendingWork())
                        return;

                    MutatePending(*state, [&](InstanceState& s)
                    {
                        if (FlushPendingEndLocked(s, now, map, StateSampleIntervalMs()))
                        {
                            if (!map->Instanceable() && !s.pendingRotateAt)
                                s.pendingRotateAt = std::chrono::steady_clock::now() +
                                    std::chrono::milliseconds(WORLD_BOSS_ROTATE_GRACE_MS);
                        }
                        else if (s.pendingRotateAt && std::chrono::steady_clock::now() >= *s.pendingRotateAt)
                        {
                            s.pendingRotateAt.reset();
                            rotateNow = true;
                        }
                    });
                }
            }
            if (retireStaleOpenWorld)
            {
                RetireImpl(state, EndReason::Destroy, true, map, false);
                return;
            }
            if (rotateNow)
                Rotate(state, map);
        }

    private:
        Collector() : _config(std::make_shared<Config const>()), _bootId(GenerateBootId()) { }

        MetaEvent BuildMeta(Map* map, Config const& cfg, int64 createdMs) const
        {
            return BuildMetaFor(map, map->GetId(), ClassifyMap(map->GetId(), map->IsRaid(), cfg), cfg, createdMs);
        }

        MetaEvent BuildMetaFor(Map* map, uint32 mapId, InstanceKind kind, Config const& cfg, int64 createdMs) const
        {
            MetaEvent meta;
            meta.realm = cfg.realmName;
            meta.boot = _bootId;
            meta.mapId = mapId;
            meta.instanceId = map->GetInstanceId();
            meta.uid = BuildInstanceUid(meta.realm, meta.boot, meta.mapId, meta.instanceId, uint64(createdMs));
            meta.difficulty = map->GetSpawnMode();
            meta.kind = kind;
            return meta;
        }

        // Ends the World Boss window owned by guid (enc_end repeats the identity of enc_start: the decoder drops an
        // end whose id does not match). On a world boss map that is never destroyed (map 884) the stream is then
        // rotated. Returns false when the instance is no longer logged.
        bool CloseWorldBossPull(StatePtr const& state, Map* map, uint64 guid, bool kill)
        {
            bool ended = false;
            {
                int64 const now = NowMs();
                std::lock_guard guard(state->lock);
                if (!state->active)
                    return false;
                if (state->worldBossPull.OwnerGuid() == guid)
                    state->SampleUnitStates(map, now, StateSampleIntervalMs());
                std::optional<ActiveWorldBossPull> pull;
                MutatePending(*state, [&](InstanceState& s) { pull = s.worldBossPull.End(guid); });
                if (pull)
                {
                    state->Push(now, EncounterEndEvent{ pull->entry, pull->entry, pull->name, kill });
                    ended = true;
                }
            }
            if (ended && !map->Instanceable())
                return Rotate(state, map);
            return true;
        }

        // Closes the stream of a persistent world boss map and continues on a new self-contained one: new uid and
        // meta, empty unit/roster/encounter tables, no significant event yet, rosters of the players present pushed
        // again. Every pull of map 884 thus reaches ready/ on its own instead of waiting for the server shutdown.
        bool Rotate(StatePtr const& state, Map* map)
        {
            std::shared_ptr<Config const> const cfg = GetConfig();
            SinkFactory factory;
            {
                std::shared_lock guard(_registryLock);
                factory = _factory;
            }
            std::vector<RosterSnapshot> rosters = BuildMapRosters(map);
            int64 const createdMs = _createdMs.Next(NowMs());
            MetaEvent const meta = BuildMeta(map, *cfg, createdMs);
            std::unique_ptr<ICombatLogSink> sink = factory ? factory(meta, *cfg) : nullptr;
            if (!sink || !sink->Push(CombatLogEvent{ createdMs, meta }))
            {
                if (sink)
                    sink->Close(EndReason::Destroy, true);
                Retire(state, EndReason::Destroy, true);
                return false;
            }

            std::unique_ptr<ICombatLogSink> previous;
            uint64 previousSignificantEvents = 0;
            {
                std::lock_guard guard(state->lock);
                if (state->active)
                {
                    previous = std::move(state->sink);
                    previousSignificantEvents = state->significantEvents;
                    state->sink = std::move(sink);
                    state->ForgetUnits();
                    state->roster.clear();
                    MutatePending(*state, [](InstanceState& s)
                    {
                        s.encounters.clear();
                        s.worldBossPull = WorldBossPullTracker();
                        s.pendingWorldBossEnd.reset();
                        s.pendingRotateAt.reset();
                        s.openWorldEncounterOpen = false;
                    });
                    state->significantEvents = 0;
                    for (RosterSnapshot& roster : rosters)
                        state->ApplyRoster(std::move(roster), createdMs);
                }
            }
            if (sink)
            {
                sink->Close(EndReason::Destroy, true);
                return false;
            }
            if (previous)
                previous->Close(EndReason::Destroy, previousSignificantEvents < cfg->minSignificantEvents);
            return true;
        }

        static bool IsEligible(Map* map, Config const& cfg)
        {
            return IsEligibleMap(map->GetId(), map->IsRaid(), map->IsNonRaidDungeon(), map->GetSpawnMode(), cfg);
        }

        template<class Emit>
        static void EmitLocked(InstanceState& state, std::array<Unit const*, 3> const& units, int64 now, Emit& emit)
        {
            for (Unit const* unit : units)
                if (!state.EnsureUnit(unit, now))
                    return;
            emit(state, now);
        }

        void UnregisterIfCurrent(StatePtr const& state)
        {
            std::unique_lock guard(_registryLock);
            auto const itr = _states.find(state->registryKey);
            if (itr != _states.end() && itr->second == state)
            {
                _states.erase(itr);
                _generation.fetch_add(1, std::memory_order_acq_rel);
            }
        }

        // Stops logging an instance; the sink is closed outside the instance lock. When unregister is set the state
        // is also removed from the registry if it is still the one registered for its map.
        void Retire(StatePtr const& state, EndReason reason, bool unregister)
        {
            RetireImpl(state, reason, unregister, nullptr, false);
        }

        void RetireImpl(StatePtr const& state, EndReason reason, bool unregister, Map* openWorldMap, bool openWorldKill,
            bool forceDiscard = false)
        {
            std::unique_ptr<ICombatLogSink> sink;
            uint64 significantEvents = 0;
            bool retiredHere = false;
            {
                std::lock_guard guard(state->lock);
                if (!unregister)
                    state->map = nullptr;
                if (state->active)
                {
                    if (openWorldMap && state->openWorldEncounterOpen)
                    {
                        int64 const now = std::max(NowMs(), state->openWorldStartMs);
                        state->SampleUnitStates(openWorldMap, now, StateSampleIntervalMs());
                        state->Push(now, EncounterEndEvent{ state->openWorldBossEntry, state->openWorldBossEntry,
                            state->openWorldBossName, openWorldKill });
                    }
                    state->active = false;
                    if (state->map)
                        state->map->SetCombatLoggingEnabled(false);
                    MutatePending(*state, [&](InstanceState& s)
                    {
                        FlushPendingEndLocked(s, NowMs(), nullptr, 0);
                        s.pendingRotateAt.reset();
                        s.encounters.clear();
                        s.worldBossPull = WorldBossPullTracker();
                        s.openWorldEncounterOpen = false;
                    });
                    sink = std::move(state->sink);
                    significantEvents = state->significantEvents;
                    retiredHere = true;
                }
            }
            if (unregister)
                UnregisterIfCurrent(state);
            if (retiredHere && sink)
                sink->Close(reason, forceDiscard || significantEvents < GetConfig()->minSignificantEvents);
        }

        template<class Fn>
        void MutatePending(InstanceState& state, Fn&& fn)
        {
            bool const hadPending = state.NeedsMapUpdates();
            fn(state);
            bool const hasPending = state.NeedsMapUpdates();
            state.needsMapUpdates.store(hasPending, std::memory_order_relaxed);
            if (!hadPending && hasPending)
                _pendingMapUpdates.fetch_add(1, std::memory_order_relaxed);
            else if (hadPending && !hasPending)
                _pendingMapUpdates.fetch_sub(1, std::memory_order_relaxed);
        }

        void ClearPendingLocked(InstanceState& state)
        {
            MutatePending(state, [](InstanceState& s)
            {
                s.pendingWorldBossEnd.reset();
                s.pendingRotateAt.reset();
                s.openWorldEncounterOpen = false;
            });
        }

        // map is the instance's map when the caller runs on its update thread, and null otherwise: the last unit
        // states of the encounter are then left out.
        static bool FlushPendingEndLocked(InstanceState& state, int64 now, Map* map, uint32 stateSampleIntervalMs)
        {
            if (!state.pendingWorldBossEnd)
                return false;
            InstanceState::PendingWorldBossEnd const pending = *state.pendingWorldBossEnd;
            state.pendingWorldBossEnd.reset();
            if (state.worldBossPull.OwnerGuid() == pending.guid)
                state.SampleUnitStates(map, now, stateSampleIntervalMs);
            if (std::optional<ActiveWorldBossPull> const pull = state.worldBossPull.End(pending.guid))
            {
                state.Push(now, EncounterEndEvent{ pull->entry, pull->entry, pull->name, pending.kill });
                return true;
            }
            return false;
        }

        mutable std::shared_mutex _registryLock;
        std::shared_ptr<Config const> _config;
        SinkFactory _factory;
        std::unordered_map<Map*, StatePtr> _states;
        std::atomic<uint64> _generation{ 1 };
        std::atomic<int32> _pendingMapUpdates{ 0 };
        std::atomic<uint32> _stateSampleIntervalMs{ 0 };
        std::string const _bootId;
        std::atomic<bool> _shuttingDown{ false };
        std::atomic<bool> _missingFactoryLogged{ false };
        CreatedMsSequence _createdMs;
    };

    // Owns the SpoolManager while CoaCombatLog.Enable is 1. With Enable = 0 no spool exists and nothing is created on
    // disk.
    class SpoolLifecycle
    {
    public:
        static SpoolLifecycle& Instance()
        {
            static SpoolLifecycle lifecycle;
            return lifecycle;
        }

        // Starts the spool and registers its sink factory; returns false when it was already running, in which case
        // only the reloadable limits are applied.
        bool Start(Config const& cfg)
        {
            std::shared_ptr<SpoolManager> spool;
            {
                std::lock_guard guard(_lock);
                if (_spool)
                {
                    _spool->UpdateLimits(cfg);
                    if (cfg.spoolDir != _directory)
                        LOG_WARN("module.combatlog",
                            "CoaCombatLog: SpoolDir changes apply after a restart, still using \"{}\"", _directory);
                    return false;
                }
                _spool = std::make_shared<SpoolManager>(SpoolSettings::FromConfig(cfg, BootId()));
                _directory = cfg.spoolDir;
                _spool->Start();
                spool = _spool;
            }
            SetSinkFactory([spool](MetaEvent const& meta, Config const& current)
            {
                return spool->OpenInstance(meta, current);
            });
            LOG_INFO("module.combatlog", "CoaCombatLog: spool started in \"{}\"", cfg.spoolDir);
            return true;
        }

        void RecoverCrashedActiveFiles()
        {
            std::shared_ptr<SpoolManager> spool;
            {
                std::lock_guard guard(_lock);
                spool = _spool;
            }
            if (spool)
                spool->RecoverCrashedActiveFiles(BootId());
        }

        // Unregisters the factory, then drains and finalizes every stream already handed to the spool.
        void Stop()
        {
            std::shared_ptr<SpoolManager> spool;
            {
                std::lock_guard guard(_lock);
                spool = std::move(_spool);
            }
            if (!spool)
                return;
            SetSinkFactory(nullptr);
            spool->FlushAndShutdown();
            LOG_INFO("module.combatlog", "CoaCombatLog: spool flushed and stopped");
        }

    private:
        std::mutex _lock;
        std::shared_ptr<SpoolManager> _spool;
        std::string _directory;
    };

    std::set<uint32> LoadMapIdList(char const* option, char const* fallback, bool useDefaultOnMalformed = false)
    {
        std::string const text = sConfigMgr->GetOption<std::string>(option, fallback);
        if (auto ids = ParseConfiguredMapIdList(text))
            return std::move(*ids);
        LOG_WARN("module.combatlog", "CoaCombatLog: {} \"{}\" holds no valid map id, using {}",
            option, text, useDefaultOnMalformed ? fallback : "an empty list");
        return useDefaultOnMalformed ? ParseMapIdList(fallback) : std::set<uint32>{};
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
        cfg.worldBossMapIds = LoadMapIdList("CoaCombatLog.WorldBossMapIds", "880,881,882,883,884,889,890,892");
        cfg.raidMapIds = LoadMapIdList("CoaCombatLog.RaidMapIds", "249,309,409,469,509,531,533", true);
        cfg.minSignificantEvents = sConfigMgr->GetOption<uint32>("CoaCombatLog.MinSignificantEvents",
            defaults.minSignificantEvents);
        uint32 const stateSampleIntervalMs = sConfigMgr->GetOption<uint32>("CoaCombatLog.StateSampleIntervalMs",
            defaults.stateSampleIntervalMs);
        cfg.stateSampleIntervalMs = NormalizeStateSampleIntervalMs(stateSampleIntervalMs);
        if (cfg.stateSampleIntervalMs != stateSampleIntervalMs)
            LOG_WARN("module.combatlog", "CoaCombatLog: StateSampleIntervalMs {} is below {}, using {}",
                stateSampleIntervalMs, STATE_SAMPLE_MIN_INTERVAL_MS, cfg.stateSampleIntervalMs);

        if (cfg.realmName.empty())
        {
            LOG_WARN("module.combatlog", "CoaCombatLog: RealmName is empty, using \"{}\"", defaults.realmName);
            cfg.realmName = defaults.realmName;
        }
        if (cfg.spoolDir.empty())
        {
            LOG_WARN("module.combatlog", "CoaCombatLog: SpoolDir is empty, using \"{}\"", defaults.spoolDir);
            cfg.spoolDir = defaults.spoolDir;
        }
        if (!cfg.spoolMaxBytes)
        {
            LOG_WARN("module.combatlog", "CoaCombatLog: SpoolMaxBytes must be positive, using {}", defaults.spoolMaxBytes);
            cfg.spoolMaxBytes = defaults.spoolMaxBytes;
        }
        if (!cfg.flushIntervalMs)
        {
            LOG_WARN("module.combatlog", "CoaCombatLog: FlushIntervalMs must be positive, using {}", defaults.flushIntervalMs);
            cfg.flushIntervalMs = defaults.flushIntervalMs;
        }
        if (!cfg.queueCapacity)
        {
            LOG_WARN("module.combatlog", "CoaCombatLog: QueueCapacity must be positive, using {}", defaults.queueCapacity);
            cfg.queueCapacity = defaults.queueCapacity;
        }
        if (cfg.dungeonMinSpawnMode > 3)
            LOG_WARN("module.combatlog", "CoaCombatLog: DungeonMinSpawnMode {} is above every dungeon difficulty, "
                "no dungeon is logged", cfg.dungeonMinSpawnMode);
        return cfg;
    }

    class coa_combatlog_world : public WorldScript
    {
    public:
        coa_combatlog_world() : WorldScript("coa_combatlog_world", { WORLDHOOK_ON_AFTER_CONFIG_LOAD,
            WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_SHUTDOWN, WORLDHOOK_ON_AFTER_UNLOAD_ALL_MAPS }) { }

        // The spool starts before the configuration is applied, so that maps created right after (startup) or
        // activated by it find the sink factory; it stops after, once ApplyConfig has closed every instance.
        void OnAfterConfigLoad(bool reload) override
        {
            Config cfg = LoadConfig();
            LOG_INFO("module.combatlog", "CoaCombatLog: {} (dungeons {} from spawn mode {}, raids {}, world bosses {}), boot {}",
                cfg.enabled ? "enabled" : "disabled", cfg.logDungeons, cfg.dungeonMinSpawnMode, cfg.logRaids,
                cfg.logWorldBosses, Collector::Instance().GetBootId());
            bool const enabled = cfg.enabled;
            bool const started = enabled && SpoolLifecycle::Instance().Start(cfg);
            Collector::Instance().ApplyConfig(std::move(cfg));
            if (!enabled)
                SpoolLifecycle::Instance().Stop();
            // At startup the recovery waits for OnStartup; a hot 0 -> 1 reload runs it at once.
            if (started && reload)
                SpoolLifecycle::Instance().RecoverCrashedActiveFiles();
            if (reload)
                LOG_INFO("module.combatlog", "CoaCombatLog: configuration reloaded");
        }

        void OnStartup() override
        {
            SpoolLifecycle::Instance().RecoverCrashedActiveFiles();
        }

        // The world loop has stopped: every logged instance ends with reason "shutdown" and the spool is drained
        // before the maps are unloaded.
        void OnShutdown() override
        {
            Collector::Instance().SetShuttingDown();
            Collector::Instance().DeactivateAll(EndReason::Shutdown);
            SpoolLifecycle::Instance().Stop();
        }

        void OnAfterUnloadAllMaps() override
        {
            Collector::Instance().DeactivateAll(EndReason::Shutdown);
            SpoolLifecycle::Instance().Stop();
        }
    };

    class coa_combatlog_maps : public AllMapScript
    {
    public:
        coa_combatlog_maps() : AllMapScript("coa_combatlog_maps",
            { ALLMAPHOOK_ON_CREATE_MAP, ALLMAPHOOK_ON_DESTROY_MAP, ALLMAPHOOK_ON_PLAYER_ENTER_ALL,
              ALLMAPHOOK_ON_MAP_UPDATE }) { }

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

        void OnMapUpdate(Map* map, uint32 /*diff*/) override
        {
            Collector::Instance().OnMapUpdate(map);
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
                Collector::Instance().ScheduleWorldBossEnd(boss, false);
        }

    private:
        static Creature const* WorldBoss(Unit const* unit)
        {
            Creature const* creature = unit ? unit->ToCreature() : nullptr;
            return IsWorldBossCreature(creature) ? creature : nullptr;
        }
    };

    Creature const* WorldBossOf(Unit const* unit)
    {
        Creature const* creature = unit ? unit->ToCreature() : nullptr;
        return IsWorldBossCreature(creature) && creature->IsAlive() && !creature->IsInEvadeMode() ? creature : nullptr;
    }

    class coa_combatlog_events : public CombatLogScript
    {
    public:
        coa_combatlog_events() : CombatLogScript("coa_combatlog_events",
            { COMBATLOGHOOK_ON_DAMAGE, COMBATLOGHOOK_ON_MISS, COMBATLOGHOOK_ON_HEAL, COMBATLOGHOOK_ON_AURA,
              COMBATLOGHOOK_ON_CAST, COMBATLOGHOOK_ON_DISPEL, COMBATLOGHOOK_ON_ENERGIZE, COMBATLOGHOOK_ON_DEATH,
              COMBATLOGHOOK_ON_ENCOUNTER_STATE, COMBATLOGHOOK_ON_MYTHIC_PLUS_START,
              COMBATLOGHOOK_ON_MYTHIC_PLUS_END, COMBATLOGHOOK_ON_ABSORB,
              COMBATLOGHOOK_ON_OPEN_WORLD_ENCOUNTER_START, COMBATLOGHOOK_ON_OPEN_WORLD_ENCOUNTER_END }) { }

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

            DamageEvent ev{ sourceGuid.GetRawValue(), RawGuid(target), spellId, schoolMask, kind, amount, overkill,
                absorbed, resisted, blocked, crit };
            collector.Record(map, { source, target }, RosterCheck::FirstSight, [&](InstanceState& state, int64 now)
            {
                if (state.Push(now, std::move(ev)) && IsSignificantDamage(source, sourceGuid, target, amount))
                    ++state.significantEvents;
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

        void OnCombatLogAbsorb(Map* map, Unit const* shieldCaster, ObjectGuid shieldCasterGuid, Unit const* victim,
            uint32 shieldSpellId, uint32 absorbed, Unit const* attacker, ObjectGuid attackerGuid,
            uint32 attackSpellId) override
        {
            if (!victim || !absorbed)
                return;
            AbsorbEvent ev{ shieldCasterGuid.GetRawValue(), RawGuid(victim), shieldSpellId, absorbed,
                attackerGuid.GetRawValue(), attackSpellId };
            Collector::Instance().Record(map, { shieldCaster, victim, attacker }, RosterCheck::FirstSight,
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
            if (IsWorldBossCreature(creature))
                collector.ScheduleWorldBossEnd(creature, true);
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

        void OnCombatLogOpenWorldEncounterStart(Map* map, uint32 virtualMapId, Creature const* boss, float centerX,
            float centerY, float radius) override
        {
            Collector::Instance().StartOpenWorldEncounter(map, virtualMapId, boss, centerX, centerY, radius);
        }

        void OnCombatLogOpenWorldEncounterEnd(Map* map, uint32 virtualMapId, Creature const* boss, bool kill) override
        {
            Collector::Instance().EndOpenWorldEncounter(map, virtualMapId, boss, kill);
        }
    };
}

void SetSinkFactory(SinkFactory factory)
{
    Collector::Instance().SetSinkFactory(std::move(factory));
}

void ApplyConfig(Config cfg)
{
    Collector::Instance().ApplyConfig(std::move(cfg));
}

int32 PendingMapUpdates()
{
    return Collector::Instance().PendingMapUpdates();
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
