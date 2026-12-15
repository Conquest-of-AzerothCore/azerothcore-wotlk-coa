#include "CombatLogCollector.h"
#include "CombatLogEligibility.h"
#include "CombatLogEvents.h"
#include "ObjectAccessor.h"
#include "ScriptMgr.h"
#include "IntegrationTestFixture.h"

#include <algorithm>
#include <atomic>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <vector>

namespace
{
using namespace CoaCombatLog;

constexpr uint32 GREENCH_VIRTUAL_MAP = 892;
constexpr uint32 NPC_GREENCH_ENTRY = 9426000;
constexpr float HOME_X = 6514.18f;
constexpr float HOME_Y = -3990.95f;
constexpr float ENCOUNTER_RADIUS = 130.0f;

struct CapturedStream
{
    MetaEvent meta;
    std::vector<CombatLogEvent> events;
    bool closed = false;
    uint32 closeCount = 0;
    EndReason closeReason = EndReason::Destroy;
    bool discard = false;
    std::mutex lock;

    template<class T>
    std::vector<T> EventsOf()
    {
        std::lock_guard guard(lock);
        std::vector<T> matched;
        for (CombatLogEvent const& ev : events)
            if (T const* item = std::get_if<T>(&ev.payload))
                matched.push_back(*item);
        return matched;
    }

    template<class T>
    std::optional<int64> FirstTimeOf()
    {
        std::lock_guard guard(lock);
        for (CombatLogEvent const& ev : events)
            if (std::holds_alternative<T>(ev.payload))
                return ev.timeMs;
        return std::nullopt;
    }
};

class RecordingSink final : public ICombatLogSink
{
public:
    explicit RecordingSink(std::shared_ptr<CapturedStream> capture, bool failEncounterStart = false)
        : _capture(std::move(capture)), _failEncounterStart(failEncounterStart) { }

    bool Push(CombatLogEvent&& ev) override
    {
        if (_failEncounterStart && std::holds_alternative<EncounterStartEvent>(ev.payload))
            return false;
        std::lock_guard guard(_capture->lock);
        _capture->events.push_back(std::move(ev));
        return true;
    }

    void Close(EndReason reason, bool discard) override
    {
        std::lock_guard guard(_capture->lock);
        _capture->closed = true;
        ++_capture->closeCount;
        _capture->closeReason = reason;
        _capture->discard = discard;
    }

private:
    std::shared_ptr<CapturedStream> _capture;
    bool _failEncounterStart = false;
};

class ScopedCreature final : public TestCreature
{
public:
    ~ScopedCreature() override { m_creatureInfo = nullptr; }

    void Configure(Map* map, ObjectGuid::LowType guidLow, uint32 entry, std::string const& name, uint32 typeFlags,
        uint32 rank, float x, float y, uint32 phaseMask = 1)
    {
        ForceInitValues(guidLow, entry);
        SetEntry(entry);
        _template = {};
        _template.Entry = entry;
        _template.Name = name;
        _template.type_flags = typeFlags;
        _template.rank = rank;
        _template.faction = TEST_FACTION_HOSTILE_TO_ALL;
        _template.minlevel = 80;
        _template.maxlevel = 80;
        _template.unit_class = CLASS_WARRIOR;
        _template.DamageModifier = 1.0f;
        _template.BaseAttackTime = 2000;
        _template.RangeAttackTime = 2000;
        _template.BaseVariance = 1.0f;
        _template.RangeVariance = 1.0f;
        _template.ModHealth = 1.0f;
        _template.ModMana = 1.0f;
        _template.ModArmor = 1.0f;
        _template.ModExperience = 1.0f;
        _template.HoverHeight = 1.0f;
        m_creatureInfo = &_template;

        SetName(name);
        SetTestMap(map);
        SetInWorld(true);
        SetAlive(true);
        SetPhase(phaseMask);
        SetFaction(TEST_FACTION_HOSTILE_TO_ALL);
        SetLevel(80);
        SetMaxHealth(100000);
        SetHealth(100000);
        Relocate(x, y, 0.0f, 0.0f);
        InitializeThreatManager();
        map->GetObjectsStore().Insert<Creature>(GetGUID(), this);
    }

private:
    CreatureTemplate _template{};
};

void EnsureCollectorScriptsRegistered()
{
    static bool registered = false;
    if (!registered)
    {
        registered = true;
        AddCoaCombatLogScripts();
    }
}

class CombatLogCollectorTest : public IntegrationTestFixture
{
protected:
    void SetUp() override
    {
        IntegrationTestFixture::SetUp();
        EnsureCollectorScriptsRegistered();
        InstallRecordingFactory();
        ApplyConfig(BaseConfig());
    }

    void TearDown() override
    {
        ApplyConfig(Config{});
        SetSinkFactory(nullptr);
        EXPECT_EQ(PendingMapUpdates(), 0);

        for (Player* player : _objectAccessorPlayers)
            HashMapHolder<Player>::Remove(player);
        _objectAccessorPlayers.clear();

        for (TestPlayer* player : _mapRefPlayers)
            player->GetMapRef().unlink();
        _mapRefPlayers.clear();

        for (auto const& creature : _creatures)
        {
            if (GetTestMap())
                GetTestMap()->GetObjectsStore().Remove<Creature>(creature->GetGUID());
        }
        _creatures.clear();

        IntegrationTestFixture::TearDown();
    }

    static Config BaseConfig()
    {
        Config cfg;
        cfg.enabled = true;
        cfg.logWorldBosses = true;
        cfg.worldBossMapIds = { GREENCH_VIRTUAL_MAP };
        cfg.stateSampleIntervalMs = 500;
        cfg.minSignificantEvents = 1;
        return cfg;
    }

    void InstallRecordingFactory(bool failEncounterStart = false)
    {
        SetSinkFactory([this, failEncounterStart](MetaEvent const& meta, Config const&)
        {
            auto capture = std::make_shared<CapturedStream>();
            capture->meta = meta;
            {
                std::lock_guard guard(_streamsLock);
                _streams.push_back(capture);
            }
            return std::make_unique<RecordingSink>(capture, failEncounterStart);
        });
    }

    std::vector<std::shared_ptr<CapturedStream>> Streams()
    {
        std::lock_guard guard(_streamsLock);
        return _streams;
    }

    TestPlayer* SpawnPlayer(ObjectGuid::LowType guidLow, std::string const& name, float x, float y,
        uint32 phaseMask = 1, bool linkToMap = false, bool registerObjectAccessor = false)
    {
        TestPlayer* player = CreateTestPlayer(guidLow, name);
        player->SetName(name);
        player->SetByteValue(UNIT_FIELD_BYTES_0, 1, CLASS_WARRIOR);
        player->SetLevel(80);
        player->SetMaxHealth(20000);
        player->SetHealth(20000);
        player->SetPhaseMask(phaseMask, false);
        player->Relocate(x, y, 0.0f, 0.0f);
        if (linkToMap)
        {
            player->GetMapRef().link(GetTestMap(), player);
            _mapRefPlayers.push_back(player);
        }
        if (registerObjectAccessor)
        {
            HashMapHolder<Player>::Insert(player);
            _objectAccessorPlayers.push_back(player);
        }
        return player;
    }

    ScopedCreature* SpawnBoss(ObjectGuid::LowType guidLow, uint32 entry, std::string const& name, float x, float y,
        uint32 typeFlags = CREATURE_TYPE_FLAG_BOSS_MOB, uint32 rank = CREATURE_ELITE_WORLDBOSS, uint32 phaseMask = 1)
    {
        auto creature = std::make_unique<ScopedCreature>();
        creature->Configure(GetTestMap(), guidLow, entry, name, typeFlags, rank, x, y, phaseMask);
        ScopedCreature* ptr = creature.get();
        _creatures.push_back(std::move(creature));
        return ptr;
    }

    std::mutex _streamsLock;
    std::vector<std::shared_ptr<CapturedStream>> _streams;
    std::vector<TestPlayer*> _mapRefPlayers;
    std::vector<Player*> _objectAccessorPlayers;
    std::vector<std::unique_ptr<ScopedCreature>> _creatures;
};
}

TEST_F(CombatLogCollectorTest, OpenWorldLifecycleSurrenderAndConsecutivePulls)
{
    TestMap* map = GetTestMap();
    TestPlayer* nearPlayer = SpawnPlayer(1001, "NearHero", HOME_X + 20.0f, HOME_Y, 1, true);
    TestPlayer* farPlayer = SpawnPlayer(1002, "FarBystander", HOME_X + 400.0f, HOME_Y, 1, true);
    ScopedCreature* boss = SpawnBoss(2001, NPC_GREENCH_ENTRY, "The Abominable Greench", HOME_X, HOME_Y);

    boss->SetUnitFlag(UNIT_FLAG_IN_COMBAT);
    sScriptMgr->OnCombatLogOpenWorldEncounterStart(map, GREENCH_VIRTUAL_MAP, boss, HOME_X, HOME_Y, ENCOUNTER_RADIUS);
    EXPECT_TRUE(map->IsCombatLoggingEnabled());
    EXPECT_EQ(PendingMapUpdates(), 1);

    // Generic WorldBossPullTracker hooks must ignore a world-boss-flagged creature during a scoped open-world pull.
    sScriptMgr->OnUnitEnterCombat(boss, nearPlayer);
    sScriptMgr->OnCombatLogDamage(map, nearPlayer, nearPlayer->GetGUID(), boss, 6603, SPELL_SCHOOL_MASK_NORMAL,
        CombatLogDamageKind::Swing, 1500, 0, 0, 0, 0, false);
    sScriptMgr->OnUnitEnterEvadeMode(boss, 0);
    sScriptMgr->OnMapUpdate(map, 50);
    EXPECT_TRUE(map->IsCombatLoggingEnabled());
    EXPECT_EQ(Streams().size(), 1u);

    boss->SetHealth(1000);
    boss->RemoveUnitFlag(UNIT_FLAG_IN_COMBAT);
    sScriptMgr->OnCombatLogOpenWorldEncounterEnd(map, GREENCH_VIRTUAL_MAP, boss, true);
    EXPECT_FALSE(map->IsCombatLoggingEnabled());
    EXPECT_EQ(PendingMapUpdates(), 0);

    std::shared_ptr<CapturedStream> first = Streams().at(0);
    {
        std::lock_guard guard(first->lock);
        EXPECT_TRUE(first->closed);
        EXPECT_EQ(first->closeCount, 1u);
        EXPECT_FALSE(first->discard);
        EXPECT_EQ(first->closeReason, EndReason::Destroy);
        EXPECT_EQ(first->meta.mapId, GREENCH_VIRTUAL_MAP);
        EXPECT_EQ(first->meta.instanceId, 0u);
        EXPECT_EQ(first->meta.kind, InstanceKind::WorldBoss);
        EXPECT_FALSE(first->meta.mythicPlus);
        EXPECT_FALSE(first->meta.keystoneLevel.has_value());
    }

    auto const metas = first->EventsOf<MetaEvent>();
    ASSERT_EQ(metas.size(), 1u);
    auto const starts = first->EventsOf<EncounterStartEvent>();
    ASSERT_EQ(starts.size(), 1u);
    EXPECT_EQ(starts[0].encounterId, NPC_GREENCH_ENTRY);
    EXPECT_EQ(starts[0].entry, std::optional<uint32>(NPC_GREENCH_ENTRY));
    EXPECT_EQ(starts[0].name, "The Abominable Greench");

    auto const metaTime = first->FirstTimeOf<MetaEvent>();
    auto const startTime = first->FirstTimeOf<EncounterStartEvent>();
    ASSERT_TRUE(metaTime.has_value() && startTime.has_value());
    EXPECT_GE(*startTime, *metaTime);

    auto const ends = first->EventsOf<EncounterEndEvent>();
    ASSERT_EQ(ends.size(), 1u);
    EXPECT_EQ(ends[0].encounterId, NPC_GREENCH_ENTRY);
    EXPECT_EQ(ends[0].entry, std::optional<uint32>(NPC_GREENCH_ENTRY));
    EXPECT_TRUE(ends[0].kill);

    auto const endTime = first->FirstTimeOf<EncounterEndEvent>();
    ASSERT_TRUE(endTime.has_value());
    EXPECT_GE(*endTime, *startTime);

    auto const rosters = first->EventsOf<RosterEvent>();
    EXPECT_EQ(rosters.size(), 1u);
    if (!rosters.empty())
        EXPECT_EQ(rosters[0].guid, nearPlayer->GetGUID().GetRawValue());

    auto const units = first->EventsOf<UnitEvent>();
    bool foundBossUnit = false;
    for (UnitEvent const& unit : units)
    {
        EXPECT_NE(unit.guid, farPlayer->GetGUID().GetRawValue());
        if (unit.guid == boss->GetGUID().GetRawValue())
        {
            foundBossUnit = true;
            EXPECT_TRUE(unit.boss);
        }
    }
    EXPECT_TRUE(foundBossUnit);

    auto const states = first->EventsOf<UnitStateEvent>();
    bool foundFinalBossHp = false;
    for (UnitStateEvent const& state : states)
        if (state.guid == boss->GetGUID().GetRawValue() && state.health == 1000u)
            foundFinalBossHp = true;
    EXPECT_TRUE(foundFinalBossHp);

    // Consecutive pull on the same map produces a fresh unique uid and can close as a wipe (kill = false).
    boss->RemoveUnitFlag(UNIT_FLAG_IN_COMBAT);
    boss->SetHealth(100000);
    sScriptMgr->OnCombatLogOpenWorldEncounterStart(map, GREENCH_VIRTUAL_MAP, boss, HOME_X, HOME_Y, ENCOUNTER_RADIUS);
    EXPECT_TRUE(map->IsCombatLoggingEnabled());
    sScriptMgr->OnCombatLogOpenWorldEncounterEnd(map, GREENCH_VIRTUAL_MAP, boss, false);
    EXPECT_FALSE(map->IsCombatLoggingEnabled());
    EXPECT_EQ(PendingMapUpdates(), 0);

    ASSERT_EQ(Streams().size(), 2u);
    std::shared_ptr<CapturedStream> second = Streams().at(1);
    EXPECT_NE(second->meta.uid, first->meta.uid);
    auto const secondStarts = second->EventsOf<EncounterStartEvent>();
    ASSERT_EQ(secondStarts.size(), 1u);
    auto const secondStartTime = second->FirstTimeOf<EncounterStartEvent>();
    auto const secondEndTime = second->FirstTimeOf<EncounterEndEvent>();
    ASSERT_TRUE(secondStartTime.has_value() && secondEndTime.has_value());
    EXPECT_GE(*secondEndTime, *secondStartTime);
    auto const secondEnds = second->EventsOf<EncounterEndEvent>();
    ASSERT_EQ(secondEnds.size(), 1u);
    EXPECT_FALSE(secondEnds[0].kill);
}

TEST_F(CombatLogCollectorTest, SpatialScopeFiltersDamageHealsDepartedCastersPhasesAndPetOwners)
{
    TestMap* map = GetTestMap();
    constexpr float CENTER_X = 1000.0f;
    constexpr float CENTER_Y = 1000.0f;

    TestPlayer* inScopePlayer = SpawnPlayer(1010, "InScope", CENTER_X + 10.0f, CENTER_Y, 1, true);
    TestPlayer* farPlayer = SpawnPlayer(1011, "FarDps", CENTER_X + 300.0f, CENTER_Y, 1, false);
    TestPlayer* phase2Player = SpawnPlayer(1012, "PhaseTwo", CENTER_X + 5.0f, CENTER_Y, 2, false);
    TestPlayer* farHealer = SpawnPlayer(1013, "FarHealer", CENTER_X + 145.0f, CENTER_Y, 1, false);
    TestPlayer* farOwner = SpawnPlayer(1014, "FarPetOwner", CENTER_X + 150.0f, CENTER_Y, 1, false, true);
    TestPlayer* lateInScope = SpawnPlayer(1015, "LateInScope", CENTER_X + 20.0f, CENTER_Y, 1, false);

    ScopedCreature* boss = SpawnBoss(2010, NPC_GREENCH_ENTRY, "Greench", CENTER_X, CENTER_Y,
        CREATURE_TYPE_FLAG_BOSS_MOB, CREATURE_ELITE_WORLDBOSS, 1);
    ScopedCreature* farMob = SpawnBoss(2011, 9426005, "FarMob", CENTER_X + 305.0f, CENTER_Y, 0, 0, 1);
    ScopedCreature* phase2Mob = SpawnBoss(2012, 9426006, "PhaseTwoMob", CENTER_X + 10.0f, CENTER_Y, 0, 0, 2);
    ScopedCreature* inScopePet = SpawnBoss(2013, 9426007, "OwnerPet", CENTER_X + 15.0f, CENTER_Y, 0, 0, 1);
    inScopePet->AddUnitTypeMask(UNIT_MASK_PET);
    inScopePet->SetOwnerGUID(farOwner->GetGUID());

    sScriptMgr->OnCombatLogOpenWorldEncounterStart(map, GREENCH_VIRTUAL_MAP, boss, CENTER_X, CENTER_Y,
        ENCOUNTER_RADIUS);
    ASSERT_TRUE(map->IsCombatLoggingEnabled());

    // 1. Out-of-scope combat event must be dropped without creating any roster or unit entries.
    sScriptMgr->OnCombatLogDamage(map, farPlayer, farPlayer->GetGUID(), farMob, 133, SPELL_SCHOOL_MASK_FIRE,
        CombatLogDamageKind::Spell, 500, 0, 0, 0, 0, false);

    // 2. Wrong phaseMask inside X/Y circle must also be dropped.
    sScriptMgr->OnCombatLogDamage(map, phase2Player, phase2Player->GetGUID(), phase2Mob, 133, SPELL_SCHOOL_MASK_FIRE,
        CombatLogDamageKind::Spell, 700, 0, 0, 0, 0, false);

    // 3. Departed caster (source == nullptr) hitting an in-scope target must be kept.
    ObjectGuid const departedGuid = ObjectGuid::Create<HighGuid::Player>(9999);
    sScriptMgr->OnCombatLogDamage(map, nullptr, departedGuid, boss, 589, SPELL_SCHOOL_MASK_SHADOW,
        CombatLogDamageKind::Periodic, 321, 0, 0, 0, 0, false);

    // 4. Out-of-scope healer healing an in-scope player must be kept with the healer's roster.
    sScriptMgr->OnCombatLogHeal(map, farHealer, farHealer->GetGUID(), inScopePlayer, 2061, false, 999, 0, 0, true);

    // 5. In-scope pet with an out-of-scope owner must be kept and resolve the owner's roster on the same map.
    sScriptMgr->OnCombatLogDamage(map, inScopePet, inScopePet->GetGUID(), boss, 16827, SPELL_SCHOOL_MASK_NORMAL,
        CombatLogDamageKind::Swing, 444, 0, 0, 0, 0, false);

    // 6. OnPlayerEnterAll (via OnPlayerEnterMap) routes through spatial filtering.
    sScriptMgr->OnPlayerEnterMap(map, farPlayer);
    sScriptMgr->OnPlayerEnterMap(map, lateInScope);

    sScriptMgr->OnCombatLogOpenWorldEncounterEnd(map, GREENCH_VIRTUAL_MAP, boss, true);
    ASSERT_EQ(Streams().size(), 1u);
    std::shared_ptr<CapturedStream> stream = Streams().at(0);

    auto const damages = stream->EventsOf<DamageEvent>();
    ASSERT_EQ(damages.size(), 2u);
    EXPECT_EQ(damages[0].source, departedGuid.GetRawValue());
    EXPECT_EQ(damages[0].amount, 321u);
    EXPECT_EQ(damages[1].source, inScopePet->GetGUID().GetRawValue());
    EXPECT_EQ(damages[1].amount, 444u);

    auto const heals = stream->EventsOf<HealEvent>();
    ASSERT_EQ(heals.size(), 1u);
    EXPECT_EQ(heals[0].source, farHealer->GetGUID().GetRawValue());
    EXPECT_EQ(heals[0].amount, 999u);

    auto const rosters = stream->EventsOf<RosterEvent>();
    auto hasRoster = [&](TestPlayer const* p)
    {
        return std::any_of(rosters.begin(), rosters.end(), [&](RosterEvent const& r)
        {
            return r.guid == p->GetGUID().GetRawValue();
        });
    };
    EXPECT_TRUE(hasRoster(inScopePlayer));
    EXPECT_TRUE(hasRoster(farHealer));
    EXPECT_TRUE(hasRoster(farOwner));
    EXPECT_TRUE(hasRoster(lateInScope));
    EXPECT_FALSE(hasRoster(farPlayer));
    EXPECT_FALSE(hasRoster(phase2Player));

    auto const units = stream->EventsOf<UnitEvent>();
    bool foundPet = false;
    for (UnitEvent const& u : units)
    {
        EXPECT_NE(u.guid, farMob->GetGUID().GetRawValue());
        EXPECT_NE(u.guid, phase2Mob->GetGUID().GetRawValue());
        if (u.guid == inScopePet->GetGUID().GetRawValue())
        {
            foundPet = true;
            EXPECT_TRUE(u.pet);
            EXPECT_EQ(u.owner, farOwner->GetGUID().GetRawValue());
        }
    }
    EXPECT_TRUE(foundPet);
}

TEST_F(CombatLogCollectorTest, ApplyConfigPreservesEligibleAndRetiresIneligibleScopedOpenWorld)
{
    TestMap* map = GetTestMap();
    ScopedCreature* boss = SpawnBoss(2020, NPC_GREENCH_ENTRY, "Greench", HOME_X, HOME_Y);

    sScriptMgr->OnCombatLogOpenWorldEncounterStart(map, GREENCH_VIRTUAL_MAP, boss, HOME_X, HOME_Y, ENCOUNTER_RADIUS);
    ASSERT_TRUE(map->IsCombatLoggingEnabled());
    ASSERT_EQ(PendingMapUpdates(), 1);
    ASSERT_EQ(Streams().size(), 1u);

    Config unrelatedReload = BaseConfig();
    unrelatedReload.realmName = "Updated Realm";
    ApplyConfig(unrelatedReload);
    EXPECT_TRUE(map->IsCombatLoggingEnabled());
    EXPECT_EQ(PendingMapUpdates(), 1);
    {
        std::lock_guard guard(Streams().at(0)->lock);
        EXPECT_FALSE(Streams().at(0)->closed);
    }

    Config droppedReload = BaseConfig();
    droppedReload.worldBossMapIds = { 884 };
    ApplyConfig(droppedReload);
    EXPECT_FALSE(map->IsCombatLoggingEnabled());
    EXPECT_EQ(PendingMapUpdates(), 0);
    {
        std::lock_guard guard(Streams().at(0)->lock);
        EXPECT_TRUE(Streams().at(0)->closed);
        EXPECT_EQ(Streams().at(0)->closeReason, EndReason::Destroy);
    }
}

TEST_F(CombatLogCollectorTest, OnMapUpdateRetiresStaleBossWithoutEndHook)
{
    TestMap* map = GetTestMap();
    ScopedCreature* boss = SpawnBoss(2030, NPC_GREENCH_ENTRY, "Greench", HOME_X, HOME_Y);

    // Live boss stays open across OnMapUpdate.
    sScriptMgr->OnCombatLogOpenWorldEncounterStart(map, GREENCH_VIRTUAL_MAP, boss, HOME_X, HOME_Y, ENCOUNTER_RADIUS);
    sScriptMgr->OnMapUpdate(map, 50);
    EXPECT_TRUE(map->IsCombatLoggingEnabled());
    EXPECT_EQ(PendingMapUpdates(), 1);
    sScriptMgr->OnCombatLogOpenWorldEncounterEnd(map, GREENCH_VIRTUAL_MAP, boss, true);
    EXPECT_FALSE(map->IsCombatLoggingEnabled());
    EXPECT_EQ(PendingMapUpdates(), 0);

    // Despawning the boss without invoking OnDespawn triggers liveness retirement on OnMapUpdate.
    sScriptMgr->OnCombatLogOpenWorldEncounterStart(map, GREENCH_VIRTUAL_MAP, boss, HOME_X, HOME_Y, ENCOUNTER_RADIUS);
    ASSERT_TRUE(map->IsCombatLoggingEnabled());
    boss->SetInWorld(false);
    map->GetObjectsStore().Remove<Creature>(boss->GetGUID());
    sScriptMgr->OnMapUpdate(map, 50);

    EXPECT_FALSE(map->IsCombatLoggingEnabled());
    EXPECT_EQ(PendingMapUpdates(), 0);
    ASSERT_EQ(Streams().size(), 2u);
    std::shared_ptr<CapturedStream> stale = Streams().at(1);
    {
        std::lock_guard guard(stale->lock);
        EXPECT_TRUE(stale->closed);
    }
    auto const ends = stale->EventsOf<EncounterEndEvent>();
    ASSERT_EQ(ends.size(), 1u);
    EXPECT_FALSE(ends[0].kill);
}

TEST_F(CombatLogCollectorTest, FailingEncounterStartPushAndNonRank3BossAndReplacement)
{
    TestMap* map = GetTestMap();
    ScopedCreature* regularBoss = SpawnBoss(2040, 9426050, "Rank0EventBoss", HOME_X, HOME_Y, 0, 0, 1);
    ScopedCreature* secondBoss = SpawnBoss(2041, NPC_GREENCH_ENTRY, "Greench", HOME_X, HOME_Y);

    // 1. Failing Push(EncounterStartEvent) discards unconditionally even with MinSignificantEvents = 0.
    Config zeroMinSig = BaseConfig();
    zeroMinSig.minSignificantEvents = 0;
    ApplyConfig(zeroMinSig);
    InstallRecordingFactory(true);
    sScriptMgr->OnCombatLogOpenWorldEncounterStart(map, GREENCH_VIRTUAL_MAP, regularBoss, HOME_X, HOME_Y,
        ENCOUNTER_RADIUS);
    EXPECT_FALSE(map->IsCombatLoggingEnabled());
    EXPECT_EQ(PendingMapUpdates(), 0);
    ASSERT_EQ(Streams().size(), 1u);
    {
        std::lock_guard guard(Streams().at(0)->lock);
        EXPECT_TRUE(Streams().at(0)->closed);
        EXPECT_TRUE(Streams().at(0)->discard);
    }

    // 2. Non-rank-3 creature still receives boss = true when passed as the open-world encounter boss.
    ApplyConfig(BaseConfig());
    InstallRecordingFactory(false);
    sScriptMgr->OnCombatLogOpenWorldEncounterStart(map, GREENCH_VIRTUAL_MAP, regularBoss, HOME_X, HOME_Y,
        ENCOUNTER_RADIUS);
    EXPECT_TRUE(map->IsCombatLoggingEnabled());

    // 3. Starting a different open-world boss retires the first cleanly as kill = false and starts the second.
    sScriptMgr->OnCombatLogOpenWorldEncounterStart(map, GREENCH_VIRTUAL_MAP, secondBoss, HOME_X, HOME_Y,
        ENCOUNTER_RADIUS);
    EXPECT_TRUE(map->IsCombatLoggingEnabled());
    EXPECT_EQ(PendingMapUpdates(), 1);

    ASSERT_EQ(Streams().size(), 3u);
    auto const firstUnits = Streams().at(1)->EventsOf<UnitEvent>();
    bool foundRegularBoss = false;
    for (UnitEvent const& u : firstUnits)
    {
        if (u.guid == regularBoss->GetGUID().GetRawValue())
        {
            foundRegularBoss = true;
            EXPECT_TRUE(u.boss);
        }
    }
    EXPECT_TRUE(foundRegularBoss);
    auto const firstEnds = Streams().at(1)->EventsOf<EncounterEndEvent>();
    ASSERT_EQ(firstEnds.size(), 1u);
    EXPECT_FALSE(firstEnds[0].kill);

    sScriptMgr->OnCombatLogOpenWorldEncounterEnd(map, GREENCH_VIRTUAL_MAP, secondBoss, true);
    EXPECT_FALSE(map->IsCombatLoggingEnabled());
    EXPECT_EQ(PendingMapUpdates(), 0);
}

TEST_F(CombatLogCollectorTest, ConcurrentEndAndRestartDoesNotDropOrLeak)
{
    TestMap* map = GetTestMap();
    ScopedCreature* bossA = SpawnBoss(2050, NPC_GREENCH_ENTRY, "GreenchA", HOME_X, HOME_Y);
    ScopedCreature* bossB = SpawnBoss(2051, 9426051, "GreenchB", HOME_X, HOME_Y);

    std::atomic<bool> go{ false };
    std::thread starter([&]
    {
        while (!go.load(std::memory_order_acquire))
            std::this_thread::yield();
        for (int i = 0; i < 60; ++i)
        {
            ScopedCreature* boss = (i % 3 == 0) ? bossB : bossA;
            sScriptMgr->OnCombatLogOpenWorldEncounterStart(map, GREENCH_VIRTUAL_MAP, boss, HOME_X, HOME_Y,
                ENCOUNTER_RADIUS);
        }
    });
    std::thread ender([&]
    {
        while (!go.load(std::memory_order_acquire))
            std::this_thread::yield();
        for (int i = 0; i < 60; ++i)
        {
            sScriptMgr->OnCombatLogOpenWorldEncounterEnd(map, GREENCH_VIRTUAL_MAP, bossA, false);
            sScriptMgr->OnCombatLogOpenWorldEncounterEnd(map, GREENCH_VIRTUAL_MAP, bossB, false);
        }
    });

    go.store(true, std::memory_order_release);
    starter.join();
    ender.join();

    sScriptMgr->OnCombatLogOpenWorldEncounterEnd(map, GREENCH_VIRTUAL_MAP, bossA, false);
    sScriptMgr->OnCombatLogOpenWorldEncounterEnd(map, GREENCH_VIRTUAL_MAP, bossB, false);

    EXPECT_FALSE(map->IsCombatLoggingEnabled());
    EXPECT_EQ(PendingMapUpdates(), 0);
    for (std::shared_ptr<CapturedStream> const& s : Streams())
    {
        std::lock_guard guard(s->lock);
        EXPECT_TRUE(s->closed);
        EXPECT_EQ(s->closeCount, 1u);
    }

    // Verify a clean sequential pull succeeds immediately after the concurrent stress run.
    std::size_t const beforeClean = Streams().size();
    sScriptMgr->OnCombatLogOpenWorldEncounterStart(map, GREENCH_VIRTUAL_MAP, bossA, HOME_X, HOME_Y, ENCOUNTER_RADIUS);
    EXPECT_TRUE(map->IsCombatLoggingEnabled());
    sScriptMgr->OnCombatLogOpenWorldEncounterEnd(map, GREENCH_VIRTUAL_MAP, bossA, true);
    EXPECT_FALSE(map->IsCombatLoggingEnabled());
    EXPECT_EQ(PendingMapUpdates(), 0);
    ASSERT_EQ(Streams().size(), beforeClean + 1u);
    auto const cleanEnds = Streams().back()->EventsOf<EncounterEndEvent>();
    ASSERT_EQ(cleanEnds.size(), 1u);
    EXPECT_TRUE(cleanEnds[0].kill);
}
