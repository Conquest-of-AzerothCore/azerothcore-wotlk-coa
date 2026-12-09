import os
from pathlib import Path
import shutil
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
MODULE = ROOT / 'modules/mod-manastorm-endless/src'


def method(source, signature):
    start = source.index(signature)
    i = source.index('{', start) + 1
    depth = 1
    n = len(source)
    while i < n and depth:
        ch = source[i]
        if ch == '/' and i + 1 < n and source[i + 1] == '/':
            j = source.find('\n', i + 2)
            i = n if j == -1 else j + 1
            continue
        if ch == '/' and i + 1 < n and source[i + 1] == '*':
            j = source.find('*/', i + 2)
            i = n if j == -1 else j + 2
            continue
        if ch == '"' or ch == "'":
            quote = ch
            i += 1
            while i < n:
                if source[i] == '\\':
                    i += 2
                    continue
                if source[i] == quote:
                    i += 1
                    break
                i += 1
            continue
        if ch == '{':
            depth += 1
        elif ch == '}':
            depth -= 1
        i += 1
    assert depth == 0, signature
    return source[start:i]


def extract_until(source, start_marker, end_marker):
    start = source.index(start_marker)
    end = source.index(end_marker, start)
    return source[start:end]


def check_sources():
    run_h = (MODULE / 'ManastormRun.h').read_text(encoding='utf-8')
    run_cpp = (MODULE / 'ManastormRun.cpp').read_text(encoding='utf-8')
    affix_cpp = (MODULE / 'ManastormAffixEngine.cpp').read_text(encoding='utf-8')
    mgr_h = (MODULE / 'ManastormMgr.h').read_text(encoding='utf-8')
    mgr_cpp = (MODULE / 'ManastormMgr.cpp').read_text(encoding='utf-8')
    entry_cpp = (MODULE / 'Manastorm.cpp').read_text(encoding='utf-8')

    assert 'struct AffixHelperLock' in run_h
    assert 'void RegisterActiveAffixHelper(' in run_h
    assert 'void UnregisterActiveAffixHelper(' in run_h
    assert 'std::size_t GetActiveAffixHelperCount() const' in run_h
    assert 'std::size_t GetActiveAffixHelperCount(uint32 entry) const' in run_h
    assert 'void ClearActiveAffixHelpers()' in run_h

    prep_stage = method(run_cpp, 'void ManastormRun::PrepareNextStage(')
    assert 'ClearActiveAffixHelpers();' in prep_stage

    init_stage = method(affix_cpp, 'void ManastormAffixEngine::InitializeStage(')
    assert '!definition.BoundedRuntime ||' in init_stage
    assert 'affixes=[{}]' in init_stage

    on_added = method(affix_cpp, 'void ManastormAffixEngine::OnCreatureAdded(')
    assert 'run.RegisterActiveAffixHelper(' in on_added
    assert 'case NPC_OVERWHELMING_ENERGY:' in on_added
    assert 'DespawnOrUnsummon(' in on_added
    assert '1500' in on_added

    on_removed = method(affix_cpp, 'void ManastormAffixEngine::OnCreatureRemoved(')
    assert 'run.UnregisterActiveAffixHelper(' in on_removed

    assert 'ManastormRun const* FindActiveRunForMap(Map const* map) const;' in mgr_h
    assert 'ManastormRun* FindStageRun(' in mgr_h
    assert 'constexpr std::size_t MAX_ACTIVE_HEARTS_PER_RUN = 24;' in mgr_cpp

    try_heart = method(mgr_cpp, 'bool ManastormMgr::TrySpawnTrashHeart(')
    assert 'GetActiveHeartGuids().size() >=' in try_heart
    assert 'MAX_ACTIVE_HEARTS_PER_RUN' in try_heart

    sched_fn = method(mgr_cpp, 'void ManastormMgr::ScheduleStageCreatureActivation(')
    assert 'STAGE_ACTIVATION_IMMEDIATE_CAP = 32;' in sched_fn
    assert 'WithinImmediateRange' in sched_fn
    norm_sched = ' '.join(sched_fn.split())
    assert 'if (ActivateStageCreature(creature, run)) { ++healthScaledCount; ++immediateActivated; }' in norm_sched

    guard_section = extract_until(
        entry_cpp,
        '    constexpr char const* MANASTORM_AFFIX_THROTTLE_KEY',
        'void AddSC_',
    )
    assert 'WILD_MAGICS_SEQUENCE_MIN_INTERVAL_MS' in guard_section
    assert 'CHAOTIC_DISCHARGE' not in guard_section
    assert '115391' in guard_section and '115410' in guard_section
    assert '115471' in guard_section and '115490' in guard_section
    assert '115551' in guard_section and '115570' in guard_section
    assert '115571' in guard_section and '115590' in guard_section
    assert 'case 93364:' in guard_section and '663028' in guard_section
    guard_cls = method(entry_cpp, 'class manastorm_affix_spell_guard : public AllSpellScript')
    assert '293370' in guard_cls and '293371' in guard_cls
    assert 'IsCombatGatedLivingAffixSpell' in guard_cls
    assert 'MAX_ACTIVE_AFFIX_HELPERS_PER_RUN' in guard_cls
    assert 'MAX_ACTIVE_AFFIX_HELPERS_PER_ENTRY' in guard_cls
    assert 'CatchupMinIntervalMsForAffixSpell' in guard_cls
    assert 'casterUnit->ToPlayer()' in guard_cls


def build_cpp_fixture():
    run_h = (MODULE / 'ManastormRun.h').read_text(encoding='utf-8')
    mgr_cpp = (MODULE / 'ManastormMgr.cpp').read_text(encoding='utf-8')
    entry_cpp = (MODULE / 'Manastorm.cpp').read_text(encoding='utf-8')

    reg_fn = method(run_h, 'void RegisterActiveAffixHelper(')
    unreg_fn = method(run_h, 'void UnregisterActiveAffixHelper(')
    cnt_all_fn = method(run_h, 'std::size_t GetActiveAffixHelperCount() const')
    cnt_entry_fn = method(run_h, 'std::size_t GetActiveAffixHelperCount(uint32 entry) const')
    clear_fn = method(run_h, 'void ClearActiveAffixHelpers()')
    lock_struct = extract_until(run_h, '    struct AffixHelperLock', '    // Exact runtime Heart GUIDs')

    sched_fn = method(mgr_cpp, 'void ManastormMgr::ScheduleStageCreatureActivation(')
    guard_ns = extract_until(
        entry_cpp,
        '    constexpr char const* MANASTORM_AFFIX_THROTTLE_KEY',
        'class manastorm_affix_spell_guard',
    ).rsplit('\n}', 1)[0]
    guard_cls = method(entry_cpp, 'class manastorm_affix_spell_guard : public AllSpellScript')

    parts = [
        '#include <algorithm>',
        '#include <cassert>',
        '#include <chrono>',
        '#include <cmath>',
        '#include <cstddef>',
        '#include <cstdint>',
        '#include <limits>',
        '#include <memory>',
        '#include <mutex>',
        '#include <string>',
        '#include <unordered_map>',
        '#include <unordered_set>',
        '#include <utility>',
        '#include <vector>',
        '',
        'using uint32 = std::uint32_t;',
        'using uint64 = std::uint64_t;',
        'using Milliseconds = std::chrono::milliseconds;',
        '',
        'namespace GameTime',
        '{',
        '    inline Milliseconds g_nowMs{ 10000 };',
        '    inline Milliseconds GetGameTimeMS() { return g_nowMs; }',
        '}',
        '',
        'struct DataMap',
        '{',
        '    struct Base { virtual ~Base() = default; };',
        '    std::unordered_map<std::string, std::unique_ptr<Base>> items;',
        '    DataMap() = default;',
        '    DataMap(DataMap&&) = default;',
        '    DataMap& operator=(DataMap&&) = default;',
        '    DataMap(DataMap const&) {}',
        '    DataMap& operator=(DataMap const&) { return *this; }',
        '    template<typename T>',
        '    T* GetDefault(std::string const& key)',
        '    {',
        '        auto it = items.find(key);',
        '        if (it == items.end())',
        '            it = items.emplace(key, std::make_unique<T>()).first;',
        '        return static_cast<T*>(it->second.get());',
        '    }',
        '};',
        '',
        'struct ObjectGuid',
        '{',
        '    uint64 value = 0;',
        '    static ObjectGuid Empty;',
        '    static ObjectGuid From(uint64 v) { return ObjectGuid{ v }; }',
        '    bool IsEmpty() const { return value == 0; }',
        '    bool operator==(ObjectGuid const& o) const { return value == o.value; }',
        '    bool operator<(ObjectGuid const& o) const { return value < o.value; }',
        '};',
        'ObjectGuid ObjectGuid::Empty{};',
        '',
        'namespace std',
        '{',
        '    template<> struct hash<ObjectGuid>',
        '    {',
        '        size_t operator()(ObjectGuid const& g) const noexcept { return std::hash<uint64>{}(g.value); }',
        '    };',
        '}',
        '',
        'struct Map { uint32 id = 0; float visRange = 50.0f; float GetVisibilityRange() const { return visRange; } };',
        'struct Creature;',
        'struct Player;',
        'struct Unit',
        '{',
        '    ObjectGuid guid;',
        '    Map* map = nullptr;',
        '    float x = 0.0f;',
        '    float y = 0.0f;',
        '    virtual ~Unit() = default;',
        '    ObjectGuid GetGUID() const { return guid; }',
        '    Map* FindMap() const { return map; }',
        '    float GetPositionX() const { return x; }',
        '    float GetPositionY() const { return y; }',
        '    virtual Creature* ToCreature() { return nullptr; }',
        '    virtual Player* ToPlayer() { return nullptr; }',
        '    bool IsWithinDist2d(Unit const* other, float range) const',
        '    {',
        '        float const dx = x - other->x;',
        '        float const dy = y - other->y;',
        '        return (dx * dx + dy * dy) <= (range * range);',
        '    }',
        '};',
        '',
        'struct Creature : Unit',
        '{',
        '    bool inWorld = true;',
        '    bool alive = true;',
        '    bool trigger = false;',
        '    bool pet = false;',
        '    bool controlledByPlayer = false;',
        '    bool inCombat = false;',
        '    std::unordered_set<uint32> auras;',
        '    DataMap CustomData;',
        '    bool IsInWorld() const { return inWorld; }',
        '    bool IsAlive() const { return alive; }',
        '    bool IsTrigger() const { return trigger; }',
        '    bool IsPet() const { return pet; }',
        '    bool IsControlledByPlayer() const { return controlledByPlayer; }',
        '    bool IsInCombat() const { return inCombat; }',
        '    bool HasAura(uint32 id) const { return auras.count(id) != 0; }',
        '    Creature* ToCreature() override { return this; }',
        '};',
        '',
        'struct Player : Unit',
        '{',
        '    Player* ToPlayer() override { return this; }',
        '};',
        '',
        'struct SpellInfo { uint32 Id = 0; };',
        'enum SpellCastResult { SPELL_CAST_OK = 0, SPELL_FAILED_DONT_REPORT = 1 };',
        'struct Spell',
        '{',
        '    Unit* caster = nullptr;',
        '    SpellInfo info;',
        '    Unit* GetCaster() const { return caster; }',
        '    SpellInfo const* GetSpellInfo() const { return &info; }',
        '};',
        'enum { ALLSPELLHOOK_ON_SPELL_CHECK_CAST = 1 };',
        'struct AllSpellScript',
        '{',
        '    AllSpellScript(char const*, std::initializer_list<int>) {}',
        '    virtual ~AllSpellScript() = default;',
        '    virtual void OnSpellCheckCast(Spell*, bool, SpellCastResult&) {}',
        '};',
        'struct ManastormModuleConfig { static bool g_enabled; static bool Enabled() { return g_enabled; } };',
        'bool ManastormModuleConfig::g_enabled = true;',
        '',
        'constexpr float STAGE_ACTIVATION_IMMEDIATE_RANGE = 50.0f;',
        'inline bool IsPlayerControlledCreature(Creature const* c) { return c && c->controlledByPlayer; }',
        '',
        'class ManastormRun',
        '{',
        'public:',
        '    std::unordered_set<ObjectGuid> _stageCreatures;',
        '    std::unordered_set<ObjectGuid> _scaledStageCreatures;',
        '    ObjectGuid _objectiveGuid;',
        '    std::vector<ObjectGuid> _pendingActivation;',
        '    std::unordered_map<ObjectGuid, uint32> _activeAffixHelperEntries;',
        '    std::unordered_map<uint32, std::size_t> _activeAffixHelperCounts;',
        lock_struct,
        '    AffixHelperLock _affixHelperLock;',
        '    std::unordered_set<ObjectGuid> const& GetStageCreatureGuids() const { return _stageCreatures; }',
        '    ObjectGuid GetObjectiveCreatureGuid() const { return _objectiveGuid; }',
        '    bool IsStageCreature(ObjectGuid g) const { return _stageCreatures.count(g) != 0; }',
        '    void ClearPendingActivationCreatures() { _pendingActivation.clear(); }',
        '    void EnqueuePendingActivationCreature(ObjectGuid g) { _pendingActivation.push_back(g); }',
        reg_fn,
        unreg_fn,
        cnt_all_fn,
        cnt_entry_fn,
        clear_fn,
        '};',
        '',
        'struct StageMap : Map',
        '{',
        '    std::unordered_map<uint64, Creature*> creatures;',
        '    Creature* GetCreature(ObjectGuid g) const',
        '    {',
        '        auto it = creatures.find(g.value);',
        '        return it != creatures.end() ? it->second : nullptr;',
        '    }',
        '};',
        '',
        'struct ManastormMgr',
        '{',
        '    std::unordered_map<Map const*, ManastormRun const*> runsByMap;',
        '    std::vector<ObjectGuid> activatedOrder;',
        '    uint64 despawnOnFirstCreatureActivation = 0;',
        '    static ManastormMgr& Instance() { static ManastormMgr inst; return inst; }',
        '    ManastormRun const* FindActiveRunForMap(Map const* m) const',
        '    {',
        '        auto it = runsByMap.find(m);',
        '        return it != runsByMap.end() ? it->second : nullptr;',
        '    }',
        '    bool ActivateStageCreature(Creature* c, ManastormRun& r)',
        '    {',
        '        if (!r._scaledStageCreatures.insert(c->GetGUID()).second)',
        '            return false;',
        '        if (despawnOnFirstCreatureActivation && c->GetGUID() != r.GetObjectiveCreatureGuid())',
        '        {',
        '            uint64 const eraseGuid = despawnOnFirstCreatureActivation;',
        '            despawnOnFirstCreatureActivation = 0;',
        '            static_cast<StageMap*>(c->FindMap())->creatures.erase(eraseGuid);',
        '        }',
        '        activatedOrder.push_back(c->GetGUID());',
        '        return true;',
        '    }',
        '    void ScheduleStageCreatureActivation(StageMap* map, ManastormRun& run,',
        '        std::vector<Player const*> const& stageMembers, std::size_t& healthScaledCount);',
        '};',
        '',
        sched_fn.replace('Map* map,', 'StageMap* map,'),
        '',
        'namespace',
        '{',
        guard_ns,
        '}',
        '',
        guard_cls + ';',
        '',
        'int main()',
        '{',
        '    ManastormRun r1;',
        '    r1.RegisterActiveAffixHelper(ObjectGuid::From(10), 80917);',
        '    r1.RegisterActiveAffixHelper(ObjectGuid::From(10), 80917);',
        '    assert(r1.GetActiveAffixHelperCount() == 1);',
        '    assert(r1.GetActiveAffixHelperCount(80917) == 1);',
        '    r1.RegisterActiveAffixHelper(ObjectGuid::From(10), 80925);',
        '    assert(r1.GetActiveAffixHelperCount() == 1);',
        '    assert(r1.GetActiveAffixHelperCount(80917) == 0);',
        '    assert(r1.GetActiveAffixHelperCount(80925) == 1);',
        '    ManastormRun movedRun(std::move(r1));',
        '    assert(movedRun.GetActiveAffixHelperCount(80925) == 1);',
        '    ManastormRun copiedRun(movedRun);',
        '    assert(copiedRun.GetActiveAffixHelperCount(80925) == 1);',
        '    copiedRun.UnregisterActiveAffixHelper(ObjectGuid::From(10));',
        '    assert(copiedRun.GetActiveAffixHelperCount() == 0);',
        '    movedRun.ClearActiveAffixHelpers();',
        '    assert(movedRun.GetActiveAffixHelperCount() == 0);',
        '',
        '    StageMap stageMap;',
        '    stageMap.visRange = 100.0f;',
        '    Player player;',
        '    player.guid = ObjectGuid::From(1);',
        '    player.map = &stageMap;',
        '    player.x = 0.0f;',
        '    player.y = 0.0f;',
        '    std::vector<Player const*> members{ &player };',
        '    std::vector<Creature> pool;',
        '    pool.reserve(60);',
        '    ManastormRun actRun;',
        '    Creature boss;',
        '    boss.guid = ObjectGuid::From(999);',
        '    boss.map = &stageMap;',
        '    boss.x = 500.0f;',
        '    boss.y = 0.0f;',
        '    stageMap.creatures[boss.guid.value] = &boss;',
        '    actRun._stageCreatures.insert(boss.guid);',
        '    actRun._objectiveGuid = boss.guid;',
        '    for (uint32 i = 0; i < 45; ++i)',
        '    {',
        '        Creature c;',
        '        c.guid = ObjectGuid::From(100 + i);',
        '        c.map = &stageMap;',
        '        c.x = float(45 - i);',
        '        c.y = 0.0f;',
        '        pool.push_back(c);',
        '    }',
        '    for (uint32 i = 0; i < 10; ++i)',
        '    {',
        '        Creature c;',
        '        c.guid = ObjectGuid::From(200 + i);',
        '        c.map = &stageMap;',
        '        c.x = 200.0f + float(10 - i);',
        '        c.y = 0.0f;',
        '        pool.push_back(c);',
        '    }',
        '    Creature ignoredDead;',
        '    ignoredDead.guid = ObjectGuid::From(301);',
        '    ignoredDead.alive = false;',
        '    ignoredDead.x = 0.5f;',
        '    pool.push_back(ignoredDead);',
        '    Creature ignoredPet;',
        '    ignoredPet.guid = ObjectGuid::From(302);',
        '    ignoredPet.pet = true;',
        '    ignoredPet.x = 0.6f;',
        '    pool.push_back(ignoredPet);',
        '    for (Creature& c : pool)',
        '    {',
        '        stageMap.creatures[c.guid.value] = &c;',
        '        actRun._stageCreatures.insert(c.guid);',
        '    }',
        '    ManastormMgr& mgr = ManastormMgr::Instance();',
        '    mgr.activatedOrder.clear();',
        '    std::size_t healthScaled = 0;',
        '    mgr.ScheduleStageCreatureActivation(&stageMap, actRun, members, healthScaled);',
        '    assert(healthScaled == 33);',
        '    assert(mgr.activatedOrder.size() == 33);',
        '    assert(mgr.activatedOrder[0] == boss.guid);',
        '    for (std::size_t idx = 1; idx < mgr.activatedOrder.size(); ++idx)',
        '        assert(mgr.activatedOrder[idx] == ObjectGuid::From(144 - (idx - 1)));',
        '    assert(actRun._pendingActivation.size() == 23);',
        '    for (std::size_t idx = 0; idx < 13; ++idx)',
        '        assert(actRun._pendingActivation[idx] == ObjectGuid::From(112 - idx));',
        '    for (std::size_t idx = 0; idx < 10; ++idx)',
        '        assert(actRun._pendingActivation[13 + idx] == ObjectGuid::From(209 - idx));',
        '',
        '    ManastormRun partialRun;',
        '    StageMap partialMap;',
        '    partialMap.visRange = 100.0f;',
        '    partialRun._objectiveGuid = boss.guid;',
        '    partialRun._stageCreatures.insert(boss.guid);',
        '    partialMap.creatures[boss.guid.value] = &boss;',
        '    partialRun._scaledStageCreatures.insert(ObjectGuid::From(144));',
        '    partialRun._scaledStageCreatures.insert(ObjectGuid::From(143));',
        '    partialRun._scaledStageCreatures.insert(ObjectGuid::From(142));',
        '    for (Creature& c : pool)',
        '    {',
        '        c.map = &partialMap;',
        '        partialMap.creatures[c.guid.value] = &c;',
        '        partialRun._stageCreatures.insert(c.guid);',
        '    }',
        '    boss.map = &partialMap;',
        '    mgr.activatedOrder.clear();',
        '    mgr.despawnOnFirstCreatureActivation = 140;',
        '    healthScaled = 0;',
        '    mgr.ScheduleStageCreatureActivation(&partialMap, partialRun, members, healthScaled);',
        '    assert(healthScaled == 33);',
        '    assert(mgr.activatedOrder.size() == 33);',
        '    assert(mgr.activatedOrder[0] == boss.guid);',
        '    assert(mgr.activatedOrder[1] == ObjectGuid::From(141));',
        '    assert(mgr.activatedOrder[2] == ObjectGuid::From(139));',
        '    assert(mgr.activatedOrder[32] == ObjectGuid::From(109));',
        '    assert(partialRun._pendingActivation.size() == 19);',
        '    assert(partialRun._pendingActivation[0] == ObjectGuid::From(108));',
        '',
        '    ManastormRun guardRun;',
        '    Map openWorldMap;',
        '    mgr.runsByMap.clear();',
        '    mgr.runsByMap[&stageMap] = &guardRun;',
        '    manastorm_affix_spell_guard guard;',
        '',
        '    auto runCast = [&](Unit* u, uint32 spellId) -> SpellCastResult',
        '    {',
        '        Spell s;',
        '        s.caster = u;',
        '        s.info.Id = spellId;',
        '        SpellCastResult res = SPELL_CAST_OK;',
        '        guard.OnSpellCheckCast(&s, false, res);',
        '        return res;',
        '    };',
        '',
        '    Creature stageMob;',
        '    stageMob.guid = ObjectGuid::From(501);',
        '    stageMob.map = &stageMap;',
        '    stageMob.inCombat = true;',
        '    guardRun._stageCreatures.insert(stageMob.guid);',
        '    stageMob.auras = { 93377, 293370 };',
        '    assert(runCast(&stageMob, 93378) == SPELL_FAILED_DONT_REPORT);',
        '    stageMob.auras = { 93377, 293371 };',
        '    assert(runCast(&stageMob, 93378) == SPELL_FAILED_DONT_REPORT);',
        '    stageMob.auras = { 93377 };',
        '    assert(runCast(&stageMob, 93378) == SPELL_CAST_OK);',
        '',
        '    Creature oocMob;',
        '    oocMob.guid = ObjectGuid::From(502);',
        '    oocMob.map = &stageMap;',
        '    oocMob.inCombat = false;',
        '    guardRun._stageCreatures.insert(oocMob.guid);',
        '    for (uint32 sid : { 93378u, 93427u, 9336100u, 93423u, 94754u, 94759u, 94761u,',
        '                        115391u, 115410u, 115471u, 115490u, 115551u, 115570u, 115571u, 115590u })',
        '        assert(runCast(&oocMob, sid) == SPELL_FAILED_DONT_REPORT);',
        '    oocMob.inCombat = true;',
        '    for (uint32 sid : { 115391u, 115471u, 115551u, 115571u })',
        '        assert(runCast(&oocMob, sid) == SPELL_CAST_OK);',
        '    assert(runCast(&oocMob, 93427) == SPELL_CAST_OK);',
        '    assert(runCast(&oocMob, 93427) == SPELL_FAILED_DONT_REPORT);',
        '    GameTime::g_nowMs += Milliseconds(4499);',
        '    assert(runCast(&oocMob, 93427) == SPELL_FAILED_DONT_REPORT);',
        '    GameTime::g_nowMs += Milliseconds(1);',
        '    assert(runCast(&oocMob, 93427) == SPELL_CAST_OK);',
        '',
        '    Player stagePlayer;',
        '    stagePlayer.guid = ObjectGuid::From(601);',
        '    stagePlayer.map = &stageMap;',
        '    assert(stagePlayer.ToCreature() == nullptr);',
        '    assert(stagePlayer.ToPlayer() == &stagePlayer);',
        '    assert(runCast(&stagePlayer, 93397) == SPELL_CAST_OK);',
        '    assert(runCast(&stagePlayer, 93317) == SPELL_CAST_OK);',
        '    assert(runCast(&stagePlayer, 93404) == SPELL_CAST_OK);',
        '    for (uint32 i = 0; i < 16; ++i)',
        '        guardRun.RegisterActiveAffixHelper(ObjectGuid::From(4000 + i), 663026);',
        '    assert(runCast(&stagePlayer, 93404) == SPELL_FAILED_DONT_REPORT);',
        '    assert(runCast(&stagePlayer, 93397) == SPELL_CAST_OK);',
        '    assert(runCast(&stagePlayer, 93317) == SPELL_CAST_OK);',
        '    for (uint32 i = 0; i < 16; ++i)',
        '        guardRun.RegisterActiveAffixHelper(ObjectGuid::From(4100 + i), 80916);',
        '    assert(guardRun.GetActiveAffixHelperCount() == 32);',
        '    assert(runCast(&stagePlayer, 93397) == SPELL_FAILED_DONT_REPORT);',
        '    assert(runCast(&stagePlayer, 93317) == SPELL_FAILED_DONT_REPORT);',
        '    Player worldPlayer;',
        '    worldPlayer.guid = ObjectGuid::From(602);',
        '    worldPlayer.map = &openWorldMap;',
        '    assert(runCast(&worldPlayer, 93404) == SPELL_CAST_OK);',
        '    guardRun.ClearActiveAffixHelpers();',
        '',
        '    Creature caster;',
        '    caster.guid = ObjectGuid::From(503);',
        '    caster.map = &stageMap;',
        '    caster.inCombat = true;',
        '    for (uint32 i = 0; i < 16; ++i)',
        '        guardRun.RegisterActiveAffixHelper(ObjectGuid::From(4200 + i), 663028);',
        '    assert(runCast(&caster, 93364) == SPELL_FAILED_DONT_REPORT);',
        '    guardRun.ClearActiveAffixHelpers();',
        '    for (uint32 i = 0; i < 16; ++i)',
        '        guardRun.RegisterActiveAffixHelper(ObjectGuid::From(1000 + i), 80917);',
        '    assert(runCast(&caster, 93410) == SPELL_FAILED_DONT_REPORT);',
        '    assert(runCast(&caster, 93413) == SPELL_FAILED_DONT_REPORT);',
        '    assert(runCast(&caster, 93447) == SPELL_CAST_OK);',
        '    assert(runCast(&caster, 93447) == SPELL_FAILED_DONT_REPORT);',
        '    GameTime::g_nowMs += Milliseconds(450);',
        '    assert(runCast(&caster, 93447) == SPELL_CAST_OK);',
        '    for (uint32 i = 0; i < 16; ++i)',
        '        guardRun.RegisterActiveAffixHelper(ObjectGuid::From(2000 + i), 80913);',
        '    assert(guardRun.GetActiveAffixHelperCount() == 32);',
        '    assert(runCast(&caster, 93397) == SPELL_FAILED_DONT_REPORT);',
        '    guardRun.ClearActiveAffixHelpers();',
        '    assert(runCast(&caster, 93410) == SPELL_CAST_OK);',
        '    assert(runCast(&caster, 93410) == SPELL_FAILED_DONT_REPORT);',
        '    GameTime::g_nowMs += Milliseconds(250);',
        '    assert(runCast(&caster, 93410) == SPELL_CAST_OK);',
        '    Creature capThrottleMob;',
        '    capThrottleMob.guid = ObjectGuid::From(504);',
        '    capThrottleMob.map = &stageMap;',
        '    capThrottleMob.inCombat = true;',
        '    for (uint32 i = 0; i < 16; ++i)',
        '        guardRun.RegisterActiveAffixHelper(ObjectGuid::From(3000 + i), 80917);',
        '    assert(runCast(&capThrottleMob, 93410) == SPELL_FAILED_DONT_REPORT);',
        '    guardRun.UnregisterActiveAffixHelper(ObjectGuid::From(3000));',
        '    assert(runCast(&capThrottleMob, 93410) == SPELL_CAST_OK);',
        '    assert(runCast(&capThrottleMob, 93410) == SPELL_FAILED_DONT_REPORT);',
        '',
        '    Creature petMob;',
        '    petMob.guid = oocMob.guid;',
        '    petMob.map = &stageMap;',
        '    petMob.pet = true;',
        '    petMob.inCombat = false;',
        '    assert(runCast(&petMob, 93423) == SPELL_CAST_OK);',
        '    Creature worldMob;',
        '    worldMob.guid = oocMob.guid;',
        '    worldMob.map = &openWorldMap;',
        '    worldMob.inCombat = false;',
        '    assert(runCast(&worldMob, 93423) == SPELL_CAST_OK);',
        '    // A creature left in a map no run owns cannot summon helpers past the caps.',
        '    worldMob.inCombat = true;',
        '    for (uint32 sid : { 93410u, 93447u, 93378u, 93397u })',
        '        assert(runCast(&worldMob, sid) == SPELL_FAILED_DONT_REPORT);',
        '    assert(runCast(&oocMob, 12345) == SPELL_CAST_OK);',
        '    return 0;',
        '}',
    ]
    return '\n'.join(parts) + '\n'


def compile_and_run(source):
    explicit_cxx = os.environ.get('CXX')
    if explicit_cxx:
        compiler = shutil.which(explicit_cxx)
        assert compiler, f'Configured CXX compiler not found: {explicit_cxx}'
    else:
        compiler = shutil.which('cl.exe' if os.name == 'nt' else 'c++')
        if not compiler and os.name != 'nt':
            compiler = shutil.which('clang++') or shutil.which('g++')
    assert compiler, 'A C++20 compiler is required.'
    compiler = os.path.abspath(compiler)
    with tempfile.TemporaryDirectory(prefix='manastorm-affix-safety-') as directory:
        out = Path(directory)
        cpp = out / 'fixture.cpp'
        exe = out / ('fixture.exe' if os.name == 'nt' else 'fixture')
        cpp.write_text(source, encoding='utf-8', newline='\n')
        flags = (
            ['/nologo', '/std:c++20', '/EHsc', '/utf-8', str(cpp), '/Fe' + str(exe)]
            if Path(compiler).stem.lower() == 'cl'
            else ['-std=c++20', '-Wall', '-Wextra', '-Werror', str(cpp), '-o', str(exe)]
        )
        subprocess.run([compiler, *flags], cwd=out, check=True, timeout=120)
        subprocess.run([str(exe)], cwd=out, check=True, timeout=30)


def main():
    check_sources()
    compile_and_run(build_cpp_fixture())
    print('PASS: manastorm_affix_safety source invariants and C++20 unit tests')


if __name__ == '__main__':
    main()
