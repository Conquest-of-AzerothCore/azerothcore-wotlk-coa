import os
from pathlib import Path
import re
import runpy
import shutil
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
MODULE = ROOT / 'modules/mod-manastorm-endless/src'

method = runpy.run_path(str(HERE.parent / 'client_compat/run.py'))['method']


def normalize(text):
    return re.sub(r'\s+', ' ', text).strip()


def block_between(source, start_marker, end_marker):
    start = source.index(start_marker)
    end = source.index(end_marker, start)
    return source[start:end]


def check_sources():
    map_cpp = (ROOT / 'src/server/game/Maps/Map.cpp').read_text(encoding='utf-8')
    on_create = normalize(method(map_cpp, 'void Map::OnCreateMap()'))
    assert 'if (GetInstanceId() && !IsScriptedPrivateInstance()) LoadAllGrids();' in on_create
    assert 'IsScriptedPrivateInstance() && !IsDungeon()' not in on_create

    char_db = (ROOT / 'src/server/database/Database/Implementation/CharacterDatabase.cpp').read_text(encoding='utf-8')
    prepare_stmts = method(char_db, 'void CharacterDatabaseConnection::DoPrepareStatements()')
    loadout_stmt = normalize(re.search(
        r'PrepareStatement\(\s*CHAR_SEL_MANASTORM_LOADOUT\b[^;]+;',
        prepare_stmts,
    ).group(0))
    assert 'CONNECTION_BOTH' in loadout_stmt
    assert 'CONNECTION_SYNCH' not in loadout_stmt

    run_h = (MODULE / 'ManastormRun.h').read_text(encoding='utf-8')
    run_cpp = (MODULE / 'ManastormRun.cpp').read_text(encoding='utf-8')
    mgr_h = (MODULE / 'ManastormMgr.h').read_text(encoding='utf-8')
    mgr_cpp = (MODULE / 'ManastormMgr.cpp').read_text(encoding='utf-8')
    manastorm_cpp = (MODULE / 'Manastorm.cpp').read_text(encoding='utf-8')

    for token in (
        'struct GridAnchor',
        'ClearStageGridPreload(',
        'EnqueuePreloadGrid(',
        'PopPreloadGrid(',
        'ClearPendingActivationCreatures(',
        'ClearStageActivationState(',
        'MarkStageCreatureScaled(',
        'IsStageCreatureScaled(',
        'EnqueuePendingActivationCreature(',
        'PopPendingActivationCreature(',
        'HasMemberGadgetLoadout(',
        'TryIsGadgetEquipped(',
        '_pendingPreloadGrids',
        '_queuedPreloadGridIds',
        '_scaledStageCreatures',
        '_pendingActivationCreatures',
        '_queuedActivationCreatures',
        'HasMember(',
    ):
        assert token in run_h, token
    assert '_gadgetLoadoutMutex' not in run_h

    unregister = method(run_h, 'void UnregisterStageCreature(')
    assert '_stageCreatureGuids.erase(guid);' in unregister
    assert '_scaledStageCreatures.erase(guid);' in unregister
    assert '_queuedActivationCreatures.erase(guid);' in unregister

    next_stage = method(run_cpp, 'void ManastormRun::PrepareNextStage(')
    assert 'ClearStageGridPreload();' in next_stage
    assert 'ClearStageActivationState();' in next_stage

    for token in (
        'CheckGadgetCast(',
        'OnBeforeDealDamage(',
        'InitializeStageGridPreload(',
        'AdvanceStageGridPreload(',
        'ActivateStageCreature(',
        'AdvanceStageCreatureActivation(',
        'QueueQueryCallback(',
        'ApplyLoadedMemberGadgetLoadout(',
        'ActivateStageCreatureOnDemand(',
        'ShouldActivateStageCreatureImmediately(',
        'ScheduleStageCreatureActivation(',
        '_queryProcessorMutex',
        '_queuedQueries',
        '_queryProcessor',
    ):
        assert token in mgr_h, token

    assert 'STAGE_GRIDS_PER_TICK = 2;' in mgr_cpp
    assert 'STAGE_ACTIVATION_CREATURES_PER_TICK = 24;' in mgr_cpp
    assert 'STAGE_ACTIVATION_IMMEDIATE_RANGE = DEFAULT_VISIBILITY_INSTANCE;' in mgr_cpp
    assert 'SEGMENT_BALNAZZAR_NORMAL = 187;' in mgr_cpp
    assert 'SEGMENT_BALNAZZAR_ENDGAME = 358;' in mgr_cpp

    init_grid = normalize(method(mgr_cpp, 'void ManastormMgr::InitializeStageGridPreload('))
    assert 'run.ClearStageGridPreload();' in init_grid
    assert 'map->IsScriptedPrivateInstance()' in init_grid
    assert 'map->LoadGrid(entrance.position_x, entrance.position_y);' in init_grid
    assert 'if (!map->IsDungeon()) return;' in init_grid
    assert 'sObjectMgr->GetMapObjectGuids(map->GetId(), map->GetSpawnMode())' in init_grid
    assert 'IsPositionInStagePreloadScope(map->GetId(), entrance, data->posX, data->posY)' in init_grid
    assert 'Acore::ComputeGridCoord(' in init_grid
    assert 'map->IsGridLoaded(anchor.X, anchor.Y)' in init_grid
    assert 'run.EnqueuePreloadGrid(anchor);' in init_grid

    advance_grid = normalize(method(mgr_cpp, 'void ManastormMgr::AdvanceStageGridPreload('))
    assert 'loaded < STAGE_GRIDS_PER_TICK && run.PopPreloadGrid(anchor)' in advance_grid
    assert 'if (stageMap->IsGridLoaded(anchor.X, anchor.Y)) continue;' in advance_grid
    assert (
        '!run.HasPendingPreloadGrids() && run.GetState() == ManastormRunState::Active '
        '&& !run.GreedyDemonRolled()'
    ) in advance_grid
    assert 'ManastormGreedyDemon::Instance() .TrySpawnForStage( stageMap, run);' in advance_grid

    prepare_stage = method(mgr_cpp, 'bool ManastormMgr::PrepareStage(')
    assert 'run.ClearStageGridPreload();' in prepare_stage
    assert 'run.ClearStageActivationState();' in prepare_stage

    enter_map = normalize(method(mgr_cpp, 'bool ManastormMgr::OnPlayerEnterMap('))
    assert 'InitializeStageGridPreload(map, *run, *entrance);' in enter_map
    assert enter_map.index('InitializeStageGridPreload(') < enter_map.index('RestorePrivateRouteCreatures(')
    assert 'std::vector<Player const*> stageMembers;' in enter_map
    assert 'ScheduleStageCreatureActivation( map, *run, stageMembers, healthScaledCount);' in enter_map
    assert (
        'if (!run->HasPendingPreloadGrids()) { ManastormGreedyDemon::Instance() '
        '.TrySpawnForStage( map, *run); }'
    ) in enter_map
    assert 'SyncChaoticLinkAura(' in enter_map

    schedule_act = normalize(method(mgr_cpp, 'void ManastormMgr::ScheduleStageCreatureActivation('))
    assert 'run.ClearPendingActivationCreatures();' in schedule_act
    assert 'STAGE_ACTIVATION_IMMEDIATE_RANGE' in schedule_act
    assert 'map->GetVisibilityRange()' in schedule_act
    assert 'ActivateStageCreature(creature, run)' in schedule_act
    assert 'std::sort(' in schedule_act
    assert 'run.EnqueuePendingActivationCreature(entry.Guid);' in schedule_act

    activate_creature = normalize(method(mgr_cpp, 'bool ManastormMgr::ActivateStageCreature('))
    assert 'run.IsStageCreature(guid)' in activate_creature
    assert 'run.MarkStageCreatureScaled(guid)' in activate_creature
    assert 'ApplyCreatureHealthScaling(creature, run, healthPct);' in activate_creature
    assert 'ManastormAffixEngine::Instance().OnCreatureAdded(creature, run);' in activate_creature

    advance_activation = normalize(method(mgr_cpp, 'void ManastormMgr::AdvanceStageCreatureActivation('))
    assert 'run.GetState() != ManastormRunState::Active' in advance_activation
    assert 'activated < STAGE_ACTIVATION_CREATURES_PER_TICK && run.PopPendingActivationCreature(guid)' in (
        advance_activation
    )

    update_fn = normalize(method(mgr_cpp, 'void ManastormMgr::Update('))
    assert '_queuedQueries' in update_fn
    assert '_queryProcessor.AddCallback(' in update_fn
    assert '_queryProcessor.ProcessReadyCallbacks();' in update_fn
    assert 'AdvanceStageGridPreload(*run);' in update_fn
    assert 'AdvanceStageCreatureActivation(*run);' in update_fn

    add_world = method(mgr_cpp, 'void ManastormMgr::OnCreatureAddWorld(')
    add_world_norm = normalize(add_world)
    assert add_world.count('run->MarkStageCreatureScaled(') == 3
    assert 'ShouldActivateStageCreatureImmediately(' in add_world_norm
    assert 'run->EnqueuePendingActivationCreature(guid); return;' in add_world_norm

    on_before_deal = normalize(method(mgr_cpp, 'void ManastormMgr::OnBeforeDealDamage('))
    assert 'ActivateStageCreatureOnDemand(victim, stageMap, *stageRun);' in on_before_deal
    assert 'ActivateStageCreatureOnDemand(attacker, stageMap, *stageRun);' in on_before_deal

    on_damage = normalize(method(mgr_cpp, 'void ManastormMgr::OnDamage('))
    assert 'ActivateStageCreatureOnDemand(victim, stageMap, *stageRun);' in on_damage
    assert 'ActivateStageCreatureOnDemand(attacker, stageMap, *stageRun);' in on_damage
    assert 'if (!run->IsStageCreatureScaled(creature->GetGUID())) ActivateStageCreature(creature, *run);' in (
        on_damage
    )

    on_enter_combat = normalize(method(mgr_cpp, 'void ManastormMgr::OnUnitEnterCombat('))
    assert 'ActivateStageCreatureOnDemand(unit, map, *run);' in on_enter_combat
    assert 'ActivateStageCreatureOnDemand(victim, map, *run);' in on_enter_combat

    level_changed = normalize(method(mgr_cpp, 'void ManastormMgr::OnPlayerLevelChanged('))
    assert 'std::vector<ObjectGuid> stageCreatures(' in level_changed
    assert '!creature->IsInWorld()' in level_changed
    assert 'run->MarkStageCreatureScaled(guid);' in level_changed

    start_run = normalize(method(mgr_cpp, 'ManastormRun* ManastormMgr::StartRun('))
    assert 'CHAR_SEL_MANASTORM_LOADOUT' in start_run
    assert 'CharacterDatabase.Query(loadoutStatement)' not in start_run
    assert 'session->GetQueryProcessor()' not in start_run
    assert 'SetMemberGadgetLoadout' not in start_run
    assert 'QueueQueryCallback(' in start_run
    assert 'CharacterDatabase.AsyncQuery(loadoutStatement)' in start_run
    assert 'ApplyLoadedMemberGadgetLoadout(' in start_run

    apply_loadout = normalize(method(mgr_cpp, 'void ManastormMgr::ApplyLoadedMemberGadgetLoadout('))
    assert 'std::unique_lock lock(_runsMutex);' in apply_loadout
    assert 'if (!loadout || activeRun->HasMemberGadgetLoadout(guid)) return;' in apply_loadout
    assert 'activeRun->HasMember(guid)' in apply_loadout
    assert 'activeRun->SetMemberGadgetLoadout(' in apply_loadout

    check_gadget = normalize(method(mgr_cpp, 'SpellCastResult ManastormMgr::CheckGadgetCast('))
    assert 'TryIsGadgetEquipped(guid, spellId)' in check_gadget
    assert 'CHAR_SEL_MANASTORM_LOADOUT' in check_gadget
    assert 'CharacterDatabase.Query(loadoutStatement)' in check_gadget
    assert 'std::unique_lock lock(_runsMutex);' in check_gadget
    assert 'if (loadout && !run->HasMemberGadgetLoadout(guid))' in check_gadget
    assert 'HasMemberGadgetLoadout(guid)' in check_gadget
    assert 'SetMemberGadgetLoadout(guid, slots);' in check_gadget

    leave_member = normalize(method(mgr_cpp, 'bool ManastormMgr::LeaveRunMember('))
    assert 'std::unique_lock lock(_runsMutex); run.RemoveMember(guid); _memberRunIds.erase(guid);' in leave_member

    unit_script = normalize(method(manastorm_cpp, 'class manastorm_unitscript : public UnitScript'))
    assert 'UNITHOOK_DEAL_DAMAGE' in unit_script
    assert 'OnBeforeDealDamage( attacker, victim);' in unit_script

    gadget_script = normalize(method(manastorm_cpp, 'class manastorm_gadget_spells : public AllSpellScript'))
    assert 'ManastormMgr::Instance().CheckGadgetCast(' in gadget_script


def build_cpp_fixture():
    map_cpp = (ROOT / 'src/server/game/Maps/Map.cpp').read_text(encoding='utf-8')
    run_h = (MODULE / 'ManastormRun.h').read_text(encoding='utf-8')
    mgr_cpp = (MODULE / 'ManastormMgr.cpp').read_text(encoding='utf-8')

    on_create_map_fn = method(map_cpp, 'void Map::OnCreateMap()')
    has_member = method(run_h, 'bool HasMember(')
    set_loadout = method(run_h, 'void SetMemberGadgetLoadout(')
    has_loadout = method(run_h, 'bool HasMemberGadgetLoadout(')
    try_equipped = method(run_h, 'std::optional<bool> TryIsGadgetEquipped(')
    is_equipped = method(run_h, 'bool IsGadgetEquipped(')
    is_stage_creature = method(run_h, 'bool IsStageCreature(')
    greedy_rolled = method(run_h, 'bool GreedyDemonRolled(')
    set_greedy_rolled = method(run_h, 'void SetGreedyDemonRolled(')
    grid_and_activation = block_between(
        run_h,
        '    struct GridAnchor',
        '    bool TryMarkTrashHeartRoll(',
    )
    const_heart = re.search(r'constexpr uint32 NPC_MANASTORM_HEART = [^;]+;', mgr_cpp).group(0)
    const_grids = re.search(r'constexpr std::size_t STAGE_GRIDS_PER_TICK = [^;]+;', mgr_cpp).group(0)
    const_creatures = re.search(
        r'constexpr std::size_t STAGE_ACTIVATION_CREATURES_PER_TICK = [^;]+;',
        mgr_cpp,
    ).group(0)
    const_range = re.search(r'constexpr float STAGE_ACTIVATION_IMMEDIATE_RANGE = [^;]+;', mgr_cpp).group(0)
    const_map_strath = re.search(r'constexpr uint32 MANASTORM_MAP_STRATHOLME = [^;]+;', mgr_cpp).group(0)
    const_dathrohan = re.search(r'constexpr uint32 NPC_STRATHOLME_DATHROHAN = [^;]+;', mgr_cpp).group(0)
    const_balnazzar = re.search(r'constexpr uint32 NPC_STRATHOLME_BALNAZZAR = [^;]+;', mgr_cpp).group(0)
    const_bal_normal = re.search(r'constexpr uint32 SEGMENT_BALNAZZAR_NORMAL = [^;]+;', mgr_cpp).group(0)
    const_bal_endgame = re.search(r'constexpr uint32 SEGMENT_BALNAZZAR_ENDGAME = [^;]+;', mgr_cpp).group(0)
    const_map_sm = re.search(r'constexpr uint32 MANASTORM_MAP_SCARLET_MONASTERY = [^;]+;', mgr_cpp).group(0)
    const_sm_split_x = re.search(r'constexpr float SCARLET_MONASTERY_WING_SPLIT_X = [^;]+;', mgr_cpp).group(0)
    const_sm_split_y = re.search(r'constexpr float SCARLET_MONASTERY_WING_SPLIT_Y = [^;]+;', mgr_cpp).group(0)
    sm_scope_fn = method(mgr_cpp, 'bool IsPositionInStagePreloadScope(')

    init_grid_fn = method(mgr_cpp, 'void ManastormMgr::InitializeStageGridPreload(')
    advance_grid_fn = method(mgr_cpp, 'void ManastormMgr::AdvanceStageGridPreload(')
    activate_fn = method(mgr_cpp, 'bool ManastormMgr::ActivateStageCreature(')
    advance_act_fn = method(mgr_cpp, 'void ManastormMgr::AdvanceStageCreatureActivation(')
    activate_on_demand_fn = method(mgr_cpp, 'void ManastormMgr::ActivateStageCreatureOnDemand(')
    should_act_immed_fn = method(mgr_cpp, 'bool ManastormMgr::ShouldActivateStageCreatureImmediately(')
    schedule_act_fn = method(mgr_cpp, 'void ManastormMgr::ScheduleStageCreatureActivation(')

    parts = [
        '#include <algorithm>',
        '#include <array>',
        '#include <cassert>',
        '#include <cmath>',
        '#include <cstddef>',
        '#include <cstdint>',
        '#include <deque>',
        '#include <limits>',
        '#include <optional>',
        '#include <set>',
        '#include <string>',
        '#include <unordered_map>',
        '#include <unordered_set>',
        '#include <utility>',
        '#include <vector>',
        '',
        'using uint8 = std::uint8_t;',
        'using uint16 = std::uint16_t;',
        'using uint32 = std::uint32_t;',
        'using uint64 = std::uint64_t;',
        '',
        'constexpr uint32 MAX_NUMBER_OF_GRIDS = 64;',
        'constexpr int CENTER_GRID_ID = MAX_NUMBER_OF_GRIDS / 2;',
        'constexpr float SIZE_OF_GRIDS = 533.33333f;',
        'constexpr float DEFAULT_VISIBILITY_INSTANCE = 170.0f;',
        '',
        'struct ObjectGuid',
        '{',
        '    using LowType = uint32;',
        '    uint64 raw = 0;',
        '    static ObjectGuid Create(uint64 v) { return ObjectGuid{ v }; }',
        '    bool IsEmpty() const { return raw == 0; }',
        '    void Clear() { raw = 0; }',
        '    uint64 GetRawValue() const { return raw; }',
        '    bool operator<(ObjectGuid const& other) const { return raw < other.raw; }',
        '    bool operator==(ObjectGuid const& other) const = default;',
        '};',
        '',
        'namespace std',
        '{',
        '    template<>',
        '    struct hash<ObjectGuid>',
        '    {',
        '        std::size_t operator()(ObjectGuid const& guid) const noexcept',
        '        {',
        '            return std::hash<uint64>{}(guid.raw);',
        '        }',
        '    };',
        '}',
        '',
        'struct GridCoord',
        '{',
        '    uint32 x_coord = 0;',
        '    uint32 y_coord = 0;',
        '    bool IsCoordValid() const { return x_coord < MAX_NUMBER_OF_GRIDS && y_coord < MAX_NUMBER_OF_GRIDS; }',
        '    uint32 GetId() const { return y_coord * MAX_NUMBER_OF_GRIDS + x_coord; }',
        '};',
        '',
        'namespace Acore',
        '{',
        '    inline GridCoord ComputeGridCoord(float x, float y)',
        '    {',
        '        int gx = std::max<int>(0, int(CENTER_GRID_ID - x / SIZE_OF_GRIDS));',
        '        int gy = std::max<int>(0, int(CENTER_GRID_ID - y / SIZE_OF_GRIDS));',
        '        return GridCoord{ uint32(gx), uint32(gy) };',
        '    }',
        '}',
        '',
        'struct GameTele',
        '{',
        '    float position_x = 0.0f;',
        '    float position_y = 0.0f;',
        '};',
        '',
        'struct CreatureData',
        '{',
        '    uint32 id = 0;',
        '    uint32 id2 = 0;',
        '    uint32 id3 = 0;',
        '    float posX = 0.0f;',
        '    float posY = 0.0f;',
        '};',
        '',
        'struct GameObjectData',
        '{',
        '    uint32 id = 0;',
        '    float posX = 0.0f;',
        '    float posY = 0.0f;',
        '};',
        '',
        'using CellGuidSet = std::set<ObjectGuid::LowType>;',
        'struct CellObjectGuids',
        '{',
        '    CellGuidSet creatures;',
        '    CellGuidSet gameobjects;',
        '};',
        'using CellObjectGuidsMap = std::unordered_map<uint32, CellObjectGuids>;',
        '',
        'struct ObjectMgr',
        '{',
        '    std::unordered_map<uint32, CellObjectGuidsMap> cellsByMapMode;',
        '    std::unordered_map<ObjectGuid::LowType, CreatureData> creatures;',
        '    std::unordered_map<ObjectGuid::LowType, GameObjectData> gameobjects;',
        '    CellObjectGuidsMap emptyCells;',
        '',
        '    static uint32 Key(uint16 mapId, uint8 spawnMode)',
        '    {',
        '        return (uint32(spawnMode) << 16) | uint32(mapId);',
        '    }',
        '',
        '    CellObjectGuidsMap const& GetMapObjectGuids(uint16 mapId, uint8 spawnMode)',
        '    {',
        '        auto itr = cellsByMapMode.find(Key(mapId, spawnMode));',
        '        return itr != cellsByMapMode.end() ? itr->second : emptyCells;',
        '    }',
        '',
        '    CreatureData const* GetCreatureData(ObjectGuid::LowType spawnId)',
        '    {',
        '        auto itr = creatures.find(spawnId);',
        '        return itr != creatures.end() ? &itr->second : nullptr;',
        '    }',
        '',
        '    GameObjectData const* GetGameObjectData(ObjectGuid::LowType spawnId)',
        '    {',
        '        auto itr = gameobjects.find(spawnId);',
        '        return itr != gameobjects.end() ? &itr->second : nullptr;',
        '    }',
        '} objectMgr;',
        'ObjectMgr* sObjectMgr = &objectMgr;',
        '',
        'struct Map;',
        'struct Creature;',
        '',
        'struct Unit',
        '{',
        '    Map* map = nullptr;',
        '    float posX = 0.0f;',
        '    float posY = 0.0f;',
        '    bool isCreature = false;',
        '    virtual ~Unit() = default;',
        '    Map* FindMap() const { return map; }',
        '    float GetPositionX() const { return posX; }',
        '    float GetPositionY() const { return posY; }',
        '    Creature* ToCreature();',
        '};',
        '',
        'struct Player : public Unit',
        '{',
        '    bool inWorld = true;',
        '    bool IsInWorld() const { return inWorld; }',
        '};',
        '',
        'struct Creature : public Unit',
        '{',
        '    ObjectGuid guid;',
        '    uint32 entry = 0;',
        '    bool inWorld = true;',
        '    bool alive = true;',
        '    bool trigger = false;',
        '    bool pet = false;',
        '    bool controlled = false;',
        '    bool summon = false;',
        '    uint32 health = 100;',
        '    uint32 maxHealth = 100;',
        '    uint32 scaledCount = 0;',
        '    uint32 affixCount = 0;',
        '',
        '    Creature() { isCreature = true; }',
        '    ObjectGuid GetGUID() const { return guid; }',
        '    uint32 GetEntry() const { return entry; }',
        '    bool IsInWorld() const { return inWorld; }',
        '    bool IsAlive() const { return alive; }',
        '    bool IsTrigger() const { return trigger; }',
        '    bool IsPet() const { return pet; }',
        '    bool IsSummon() const { return summon; }',
        '    uint32 GetHealth() const { return health; }',
        '    uint32 GetMaxHealth() const { return maxHealth; }',
        '    bool IsWithinDist2d(Player const* other, float dist) const',
        '    {',
        '        float const dx = posX - other->posX;',
        '        float const dy = posY - other->posY;',
        '        return (dx * dx + dy * dy) <= (dist * dist);',
        '    }',
        '};',
        '',
        'inline Creature* Unit::ToCreature()',
        '{',
        '    return isCreature ? static_cast<Creature*>(this) : nullptr;',
        '}',
        '',
        'bool IsPlayerControlledCreature(Creature const* c) { return c->controlled; }',
        '',
        'struct Map',
        '{',
        '    struct PlayerRef',
        '    {',
        '        Player* source = nullptr;',
        '        Player* GetSource() const { return source; }',
        '    };',
        '    uint32 mapId = 0;',
        '    uint32 instanceId = 0;',
        '    uint8 spawnMode = 0;',
        '    float visibleDistance = DEFAULT_VISIBILITY_INSTANCE;',
        '    bool scriptedPrivate = true;',
        '    bool dungeon = true;',
        '    uint32 loadAllGridsCount = 0;',
        '    std::vector<PlayerRef> players;',
        '    std::unordered_set<uint32> loadedGrids;',
        '    std::vector<uint32> loadOrder;',
        '    std::unordered_map<ObjectGuid, Creature*> creatures;',
        '',
        '    uint32 GetId() const { return mapId; }',
        '    uint32 GetInstanceId() const { return instanceId; }',
        '    uint8 GetSpawnMode() const { return spawnMode; }',
        '    float GetVisibilityRange() const { return visibleDistance; }',
        '    bool IsScriptedPrivateInstance() const { return scriptedPrivate; }',
        '    bool IsDungeon() const { return dungeon; }',
        '    std::vector<PlayerRef> const& GetPlayers() const { return players; }',
        '    void LoadAllGrids() { ++loadAllGridsCount; }',
        '    void OnCreateMap();',
        '',
        '    bool IsGridLoaded(float x, float y) const',
        '    {',
        '        uint32 const gid = Acore::ComputeGridCoord(x, y).GetId();',
        '        return loadedGrids.find(gid) != loadedGrids.end();',
        '    }',
        '',
        '    void LoadGrid(float x, float y)',
        '    {',
        '        uint32 const gid = Acore::ComputeGridCoord(x, y).GetId();',
        '        if (loadedGrids.insert(gid).second)',
        '            loadOrder.push_back(gid);',
        '    }',
        '',
        '    Creature* GetCreature(ObjectGuid guid)',
        '    {',
        '        auto itr = creatures.find(guid);',
        '        return itr != creatures.end() ? itr->second : nullptr;',
        '    }',
        '};',
        '',
        'struct ScriptMgr',
        '{',
        '    uint32 onCreateMapCount = 0;',
        '    void OnCreateMap(Map*) { ++onCreateMapCount; }',
        '} scriptMgr;',
        'ScriptMgr* sScriptMgr = &scriptMgr;',
        '',
        on_create_map_fn,
        '',
        'struct MapMgr',
        '{',
        '    std::unordered_map<uint64, Map*> maps;',
        '',
        '    static uint64 Key(uint32 mapId, uint32 instanceId)',
        '    {',
        '        return (uint64(mapId) << 32) | uint64(instanceId);',
        '    }',
        '',
        '    Map* FindMap(uint32 mapId, uint32 instanceId)',
        '    {',
        '        auto itr = maps.find(Key(mapId, instanceId));',
        '        return itr != maps.end() ? itr->second : nullptr;',
        '    }',
        '} mapMgr;',
        'MapMgr* sMapMgr = &mapMgr;',
        '',
        'enum class ManastormRunState : uint8',
        '{',
        '    Created = 0,',
        '    Preparing = 1,',
        '    Active = 2,',
        '    StageComplete = 3,',
        '    Transitioning = 4,',
        '    Failed = 5,',
        '    Finished = 6,',
        '};',
        '',
        'struct ManastormSegment',
        '{',
        '    uint32 SegmentId = 0;',
        '    uint32 MapId = 0;',
        '    uint8 Difficulty = 0;',
        '    uint32 DungeonEncounterId = 0;',
        '    uint32 ObjectiveCreatureEntry = 0;',
        '};',
        '',
        const_heart,
        const_map_strath,
        const_dathrohan,
        const_balnazzar,
        const_bal_normal,
        const_bal_endgame,
        const_map_sm,
        const_sm_split_x,
        const_sm_split_y,
        sm_scope_fn,
        const_grids,
        const_creatures,
        const_range,
        '',
        'struct ManastormRun;',
        '',
        'struct ManastormGreedyDemon',
        '{',
        '    uint32 demonEntry = 900099;',
        '    uint32 trySpawnCalls = 0;',
        '    static ManastormGreedyDemon& Instance()',
        '    {',
        '        static ManastormGreedyDemon inst;',
        '        return inst;',
        '    }',
        '    bool IsGreedyDemonEntry(uint32 entry) const { return entry == demonEntry; }',
        '    void TrySpawnForStage(Map* map, ManastormRun& run);',
        '};',
        '',
        'struct ManastormRewards',
        '{',
        '    uint32 keeperEntry = 900098;',
        '    static ManastormRewards& Instance()',
        '    {',
        '        static ManastormRewards inst;',
        '        return inst;',
        '    }',
        '    bool IsTreasureKeeperEntry(uint32 entry) const { return entry == keeperEntry; }',
        '};',
        '',
        'class ManastormRun',
        '{',
        'public:',
        '    static constexpr std::size_t GadgetSlotCount = 4;',
        '    using GadgetSlots = std::array<uint32, GadgetSlotCount>;',
        '    std::vector<ObjectGuid::LowType> _members;',
        '    std::unordered_map<ObjectGuid::LowType, GadgetSlots> _memberGadgetLoadouts;',
        '    ManastormRunState _state = ManastormRunState::Preparing;',
        '    uint32 _instanceId = 0;',
        '    ManastormSegment _segment;',
        '    ObjectGuid _objectiveCreatureGuid;',
        '    bool _greedyDemonRolled = false;',
        '    std::unordered_set<ObjectGuid> _stageCreatureGuids;',
        '    std::unordered_set<ObjectGuid> _scaledStageCreatures;',
        '    std::deque<ObjectGuid> _pendingActivationCreatures;',
        '    std::unordered_set<ObjectGuid> _queuedActivationCreatures;',
        '    bool _stageCompletionPending = false;',
        '',
        '    ManastormRunState GetState() const { return _state; }',
        '    void SetState(ManastormRunState s) { _state = s; }',
        '    uint32 GetInstanceId() const { return _instanceId; }',
        '    void SetInstanceId(uint32 id) { _instanceId = id; }',
        '    ManastormSegment const& GetSegment() const { return _segment; }',
        '    ObjectGuid GetObjectiveCreatureGuid() const { return _objectiveCreatureGuid; }',
        '    std::unordered_set<ObjectGuid> const& GetStageCreatureGuids() const',
        '    {',
        '        return _stageCreatureGuids;',
        '    }',
        has_member,
        set_loadout,
        has_loadout,
        try_equipped,
        is_equipped,
        is_stage_creature,
        greedy_rolled,
        set_greedy_rolled,
        grid_and_activation,
        '    std::deque<GridAnchor> _pendingPreloadGrids;',
        '    std::unordered_set<uint32> _queuedPreloadGridIds;',
        '};',
        '',
        'inline void ManastormGreedyDemon::TrySpawnForStage(Map* map, ManastormRun& run)',
        '{',
        '    if (!map || run.GreedyDemonRolled())',
        '        return;',
        '    run.SetGreedyDemonRolled(true);',
        '    ++trySpawnCalls;',
        '}',
        '',
        'struct ManastormAffixEngine',
        '{',
        '    static ManastormAffixEngine& Instance()',
        '    {',
        '        static ManastormAffixEngine inst;',
        '        return inst;',
        '    }',
        '    void OnCreatureAdded(Creature* creature, ManastormRun&)',
        '    {',
        '        ++creature->affixCount;',
        '    }',
        '};',
        '',
        'class ManastormMgr',
        '{',
        'public:',
        '    void ApplyCreatureHealthScaling(Creature* creature, ManastormRun&, double)',
        '    {',
        '        ++creature->scaledCount;',
        '        creature->maxHealth *= 2;',
        '        creature->health = creature->maxHealth;',
        '    }',
        '    void InitializeStageGridPreload(Map* map, ManastormRun& run, GameTele const& entrance);',
        '    void AdvanceStageGridPreload(ManastormRun& run);',
        '    bool ActivateStageCreature(Creature* creature, ManastormRun& run);',
        '    void AdvanceStageCreatureActivation(ManastormRun& run);',
        '    void ActivateStageCreatureOnDemand(Unit* unit, Map* stageMap, ManastormRun& run);',
        '    bool ShouldActivateStageCreatureImmediately(',
        '        Creature const* creature,',
        '        Map const* map,',
        '        ManastormRun const& run) const;',
        '    void ScheduleStageCreatureActivation(',
        '        Map* map,',
        '        ManastormRun& run,',
        '        std::vector<Player const*> const& stageMembers,',
        '        std::size_t& healthScaledCount);',
        '};',
        '',
        init_grid_fn,
        advance_grid_fn,
        activate_fn,
        advance_act_fn,
        activate_on_demand_fn,
        should_act_immed_fn,
        schedule_act_fn,
        '',
        'int main()',
        '{',
        '    assert(NPC_MANASTORM_HEART == 900025);',
        '',
        '    Map ordinaryInst;',
        '    ordinaryInst.instanceId = 10;',
        '    ordinaryInst.scriptedPrivate = false;',
        '    ordinaryInst.dungeon = true;',
        '    ordinaryInst.OnCreateMap();',
        '    assert(ordinaryInst.loadAllGridsCount == 1);',
        '',
        '    Map privateDungeon;',
        '    privateDungeon.instanceId = 11;',
        '    privateDungeon.scriptedPrivate = true;',
        '    privateDungeon.dungeon = true;',
        '    privateDungeon.OnCreateMap();',
        '    assert(privateDungeon.loadAllGridsCount == 0);',
        '',
        '    Map privateWorld;',
        '    privateWorld.instanceId = 12;',
        '    privateWorld.scriptedPrivate = true;',
        '    privateWorld.dungeon = false;',
        '    privateWorld.OnCreateMap();',
        '    assert(privateWorld.loadAllGridsCount == 0);',
        '',
        '    Map openWorld;',
        '    openWorld.instanceId = 0;',
        '    openWorld.scriptedPrivate = false;',
        '    openWorld.dungeon = false;',
        '    openWorld.OnCreateMap();',
        '    assert(openWorld.loadAllGridsCount == 0);',
        '    assert(sScriptMgr->onCreateMapCount == 4);',
        '',
        '    Map bfd;',
        '    bfd.mapId = 48;',
        '    bfd.instanceId = 101;',
        '    bfd.spawnMode = 0;',
        '    bfd.dungeon = true;',
        '    bfd.scriptedPrivate = true;',
        '    sMapMgr->maps[MapMgr::Key(48, 101)] = &bfd;',
        '',
        '    uint32 const key = ObjectMgr::Key(48, 0);',
        '    sObjectMgr->creatures[1] = CreatureData{ 4801, 0, 0, -150.0f, -150.0f };',
        '    sObjectMgr->creatures[2] = CreatureData{ 4802, 0, 0, -160.0f, -160.0f };',
        '    sObjectMgr->creatures[3] = CreatureData{ 4803, 0, 0, -700.0f, -150.0f };',
        '    sObjectMgr->creatures[4] = CreatureData{ 4804, 0, 0, -1300.0f, -150.0f };',
        '    sObjectMgr->creatures[5] = CreatureData{ 12902, 0, 0, -2500.0f, -150.0f };',
        '    sObjectMgr->gameobjects[10] = GameObjectData{ 9001, -1850.0f, -150.0f };',
        '',
        '    sObjectMgr->cellsByMapMode[key][10].creatures = { 1, 2 };',
        '    sObjectMgr->cellsByMapMode[key][11].creatures = { 3 };',
        '    sObjectMgr->cellsByMapMode[key][12].creatures = { 4 };',
        '    sObjectMgr->cellsByMapMode[key][13].creatures = { 5 };',
        '    sObjectMgr->cellsByMapMode[key][14].gameobjects = { 10 };',
        '    sObjectMgr->cellsByMapMode[key][15].creatures = { 9999 };',
        '',
        '    uint32 const gridEntrance = Acore::ComputeGridCoord(-150.0f, -150.0f).GetId();',
        '    uint32 const gridNear = Acore::ComputeGridCoord(-700.0f, -150.0f).GetId();',
        '    uint32 const gridMid = Acore::ComputeGridCoord(-1300.0f, -150.0f).GetId();',
        '    uint32 const gridGoOnly = Acore::ComputeGridCoord(-1850.0f, -150.0f).GetId();',
        '    uint32 const gridBoss = Acore::ComputeGridCoord(-2500.0f, -150.0f).GetId();',
        '',
        '    assert(gridEntrance == Acore::ComputeGridCoord(-160.0f, -160.0f).GetId());',
        '    assert(gridNear != gridEntrance && gridMid != gridNear);',
        '    assert(gridGoOnly != gridMid && gridBoss != gridGoOnly);',
        '',
        '    ManastormRun run;',
        '    run.SetInstanceId(101);',
        '    run.SetState(ManastormRunState::Preparing);',
        '    run._segment = ManastormSegment{ 73, 48, 0, 0, 12902 };',
        '    run._members = { 42 };',
        '',
        '    GameTele entrance{ -150.0f, -150.0f };',
        '    ManastormMgr mgr;',
        '    mgr.InitializeStageGridPreload(&bfd, run, entrance);',
        '',
        '    assert(bfd.loadOrder.size() == 2);',
        '    assert(bfd.loadOrder[0] == gridEntrance);',
        '    assert(bfd.loadOrder[1] == gridBoss);',
        '    assert(run.GetPendingPreloadGridCount() == 3);',
        '',
        '    ManastormRun::GridAnchor peek;',
        '    assert(run.PopPreloadGrid(peek) && peek.GridId == gridNear);',
        '    assert(!run.EnqueuePreloadGrid(ManastormRun::GridAnchor{ -1300.0f, -150.0f, gridMid }));',
        '    run.ClearStageGridPreload();',
        '    mgr.InitializeStageGridPreload(&bfd, run, entrance);',
        '    assert(run.GetPendingPreloadGridCount() == 3);',
        '',
        '    run.SetState(ManastormRunState::StageComplete);',
        '    mgr.AdvanceStageGridPreload(run);',
        '    assert(run.GetPendingPreloadGridCount() == 3);',
        '    run.SetState(ManastormRunState::Failed);',
        '    mgr.AdvanceStageGridPreload(run);',
        '    assert(run.GetPendingPreloadGridCount() == 3);',
        '    run.SetState(ManastormRunState::Preparing);',
        '    run.SetInstanceId(999);',
        '    mgr.AdvanceStageGridPreload(run);',
        '    assert(run.GetPendingPreloadGridCount() == 3);',
        '    run.SetInstanceId(101);',
        '',
        '    bfd.LoadGrid(-1300.0f, -150.0f);',
        '    mgr.AdvanceStageGridPreload(run);',
        '    assert(bfd.loadOrder.size() == 5);',
        '    assert(bfd.loadOrder[2] == gridMid);',
        '    assert(bfd.loadOrder[3] == gridNear);',
        '    assert(bfd.loadOrder[4] == gridGoOnly);',
        '    assert(!run.HasPendingPreloadGrids());',
        '    assert(ManastormGreedyDemon::Instance().trySpawnCalls == 0);',
        '',
        '    Map demonMap;',
        '    demonMap.mapId = 48;',
        '    demonMap.instanceId = 109;',
        '    demonMap.spawnMode = 0;',
        '    demonMap.dungeon = true;',
        '    demonMap.scriptedPrivate = true;',
        '    sMapMgr->maps[MapMgr::Key(48, 109)] = &demonMap;',
        '    ManastormRun demonRun;',
        '    demonRun.SetInstanceId(109);',
        '    demonRun.SetState(ManastormRunState::Active);',
        '    demonRun._segment = ManastormSegment{ 73, 48, 0, 0, 12902 };',
        '    demonRun.EnqueuePreloadGrid(ManastormRun::GridAnchor{ -700.0f, -150.0f, gridNear });',
        '    demonRun.EnqueuePreloadGrid(ManastormRun::GridAnchor{ -1300.0f, -150.0f, gridMid });',
        '    demonRun.EnqueuePreloadGrid(ManastormRun::GridAnchor{ -1850.0f, -150.0f, gridGoOnly });',
        '    mgr.AdvanceStageGridPreload(demonRun);',
        '    assert(demonRun.HasPendingPreloadGrids());',
        '    assert(!demonRun.GreedyDemonRolled());',
        '    assert(ManastormGreedyDemon::Instance().trySpawnCalls == 0);',
        '    mgr.AdvanceStageGridPreload(demonRun);',
        '    assert(!demonRun.HasPendingPreloadGrids());',
        '    assert(demonRun.GreedyDemonRolled());',
        '    assert(ManastormGreedyDemon::Instance().trySpawnCalls == 1);',
        '    mgr.AdvanceStageGridPreload(demonRun);',
        '    assert(ManastormGreedyDemon::Instance().trySpawnCalls == 1);',
        '',
        '    Map strath;',
        '    strath.mapId = MANASTORM_MAP_STRATHOLME;',
        '    strath.instanceId = 102;',
        '    strath.spawnMode = 0;',
        '    strath.dungeon = true;',
        '    strath.scriptedPrivate = true;',
        '    uint32 const strathKey = ObjectMgr::Key(MANASTORM_MAP_STRATHOLME, 0);',
        '    sObjectMgr->creatures[201] = CreatureData{ NPC_STRATHOLME_DATHROHAN, 0, 0, 3500.0f, -3100.0f };',
        '    sObjectMgr->cellsByMapMode[strathKey][1].creatures = { 201 };',
        '    ManastormRun balRun;',
        '    balRun.SetInstanceId(102);',
        '    balRun.SetState(ManastormRunState::Preparing);',
        '    balRun._segment = ManastormSegment{',
        '        SEGMENT_BALNAZZAR_NORMAL,',
        '        MANASTORM_MAP_STRATHOLME,',
        '        0,',
        '        478,',
        '        NPC_STRATHOLME_BALNAZZAR,',
        '    };',
        '    mgr.InitializeStageGridPreload(&strath, balRun, GameTele{ 3200.0f, -3100.0f });',
        '    assert(strath.IsGridLoaded(3500.0f, -3100.0f));',
        '',
        '    Map strathEnd;',
        '    strathEnd.mapId = MANASTORM_MAP_STRATHOLME;',
        '    strathEnd.instanceId = 104;',
        '    strathEnd.spawnMode = 2;',
        '    strathEnd.dungeon = true;',
        '    strathEnd.scriptedPrivate = true;',
        '    sObjectMgr->creatures[202] = CreatureData{ NPC_STRATHOLME_DATHROHAN, 0, 0, 3500.0f, -3100.0f };',
        '    sObjectMgr->cellsByMapMode[ObjectMgr::Key(MANASTORM_MAP_STRATHOLME, 2)][1].creatures = { 202 };',
        '    ManastormRun balEndRun;',
        '    balEndRun.SetInstanceId(104);',
        '    balEndRun.SetState(ManastormRunState::Preparing);',
        '    balEndRun._segment = ManastormSegment{',
        '        SEGMENT_BALNAZZAR_ENDGAME,',
        '        MANASTORM_MAP_STRATHOLME,',
        '        2,',
        '        2478,',
        '        NPC_STRATHOLME_BALNAZZAR,',
        '    };',
        '    mgr.InitializeStageGridPreload(&strathEnd, balEndRun, GameTele{ 3200.0f, -3100.0f });',
        '    assert(strathEnd.IsGridLoaded(3500.0f, -3100.0f));',
        '',
        '    Map altEntries;',
        '    altEntries.mapId = 90;',
        '    altEntries.instanceId = 105;',
        '    altEntries.spawnMode = 0;',
        '    altEntries.dungeon = true;',
        '    altEntries.scriptedPrivate = true;',
        '    uint32 const altKey = ObjectMgr::Key(90, 0);',
        '    sObjectMgr->creatures[401] = CreatureData{ 1001, 6229, 0, -700.0f, -150.0f };',
        '    sObjectMgr->creatures[402] = CreatureData{ 1002, 0, 6229, -1300.0f, -150.0f };',
        '    sObjectMgr->cellsByMapMode[altKey][1].creatures = { 401 };',
        '    sObjectMgr->cellsByMapMode[altKey][2].creatures = { 402 };',
        '    ManastormRun altRun;',
        '    altRun.SetInstanceId(105);',
        '    altRun.SetState(ManastormRunState::Preparing);',
        '    altRun._segment = ManastormSegment{ 810, 90, 0, 0, 6229 };',
        '    mgr.InitializeStageGridPreload(&altEntries, altRun, GameTele{ -150.0f, -150.0f });',
        '    assert(altEntries.IsGridLoaded(-700.0f, -150.0f));',
        '    assert(altEntries.IsGridLoaded(-1300.0f, -150.0f));',
        '    assert(!altRun.HasPendingPreloadGrids());',
        '',
        '    Map zeroObj;',
        '    zeroObj.mapId = 91;',
        '    zeroObj.instanceId = 106;',
        '    zeroObj.spawnMode = 0;',
        '    zeroObj.dungeon = true;',
        '    zeroObj.scriptedPrivate = true;',
        '    uint32 const zeroKey = ObjectMgr::Key(91, 0);',
        '    sObjectMgr->creatures[501] = CreatureData{ 2001, 0, 0, -700.0f, -150.0f };',
        '    sObjectMgr->creatures[502] = CreatureData{ 2002, 0, 0, -1300.0f, -150.0f };',
        '    sObjectMgr->creatures[503] = CreatureData{ 2003, 0, 0, -710.0f, -150.0f };',
        '    uint32 const grid501 = Acore::ComputeGridCoord(-700.0f, -150.0f).GetId();',
        '    uint32 const grid502 = Acore::ComputeGridCoord(-1300.0f, -150.0f).GetId();',
        '    assert(grid501 == Acore::ComputeGridCoord(-710.0f, -150.0f).GetId());',
        '    assert(grid501 != grid502);',
        '    sObjectMgr->cellsByMapMode[zeroKey][grid501].creatures = { 501, 503 };',
        '    sObjectMgr->cellsByMapMode[zeroKey][grid502].creatures = { 502 };',
        '    ManastormRun zeroRun;',
        '    zeroRun.SetInstanceId(106);',
        '    zeroRun.SetState(ManastormRunState::Preparing);',
        '    zeroRun._segment = ManastormSegment{ 811, 91, 0, 0, 0 };',
        '    mgr.InitializeStageGridPreload(&zeroObj, zeroRun, GameTele{ -150.0f, -150.0f });',
        '    assert(zeroObj.IsGridLoaded(-150.0f, -150.0f));',
        '    assert(!zeroObj.IsGridLoaded(-700.0f, -150.0f));',
        '    assert(!zeroObj.IsGridLoaded(-1300.0f, -150.0f));',
        '    assert(zeroRun.GetPendingPreloadGridCount() == 2);',
        '',
        '    Map ek;',
        '    ek.mapId = 0;',
        '    ek.instanceId = 103;',
        '    ek.spawnMode = 0;',
        '    ek.dungeon = false;',
        '    ek.scriptedPrivate = true;',
        '    sObjectMgr->creatures[301] = CreatureData{ 7664, 0, 0, -10000.0f, -2000.0f };',
        '    sObjectMgr->cellsByMapMode[ObjectMgr::Key(0, 0)][1].creatures = { 301 };',
        '    ManastormRun worldRun;',
        '    worldRun.SetInstanceId(103);',
        '    worldRun.SetState(ManastormRunState::Preparing);',
        '    worldRun._segment = ManastormSegment{ 900, 0, 0, 0, 7664 };',
        '    mgr.InitializeStageGridPreload(&ek, worldRun, GameTele{ -11000.0f, -1900.0f });',
        '    assert(ek.IsGridLoaded(-11000.0f, -1900.0f));',
        '    assert(!ek.IsGridLoaded(-10000.0f, -2000.0f));',
        '    assert(!worldRun.HasPendingPreloadGrids());',
        '',
        '    ManastormRun schedRun;',
        '    schedRun.SetInstanceId(101);',
        '    schedRun.SetState(ManastormRunState::Active);',
        '    Map schedMap;',
        '    schedMap.mapId = 48;',
        '    schedMap.instanceId = 101;',
        '    schedMap.visibleDistance = 210.0f;',
        '    Player member1;',
        '    member1.map = &schedMap;',
        '    member1.posX = 0.0f;',
        '    member1.posY = 0.0f;',
        '    Player member2;',
        '    member2.map = &schedMap;',
        '    member2.posX = 500.0f;',
        '    member2.posY = 0.0f;',
        '    std::vector<Player const*> stageMembers = { &member1, &member2 };',
        '    std::vector<Creature> schedMobs(5);',
        '    for (uint32 i = 0; i < 5; ++i)',
        '    {',
        '        schedMobs[i].guid = ObjectGuid::Create(100 + i);',
        '        schedMobs[i].map = &schedMap;',
        '        schedMap.creatures[schedMobs[i].guid] = &schedMobs[i];',
        '        schedRun.RegisterStageCreature(schedMobs[i].guid);',
        '    }',
        '    schedMobs[0].posX = 180.0f;',
        '    schedMobs[1].posX = 950.0f;',
        '    schedMobs[2].posX = 820.0f;',
        '    schedMobs[3].posX = 820.0f;',
        '    schedMobs[4].posX = 1200.0f;',
        '    schedRun._objectiveCreatureGuid = schedMobs[4].guid;',
        '    std::size_t immediateCount = 0;',
        '    mgr.ScheduleStageCreatureActivation(&schedMap, schedRun, stageMembers, immediateCount);',
        '    assert(immediateCount == 2);',
        '    assert(schedRun.IsStageCreatureScaled(schedMobs[0].guid));',
        '    assert(schedRun.IsStageCreatureScaled(schedMobs[4].guid));',
        '    assert(schedRun.GetPendingActivationCreatureCount() == 3);',
        '    ObjectGuid popped;',
        '    assert(schedRun.PopPendingActivationCreature(popped) && popped == schedMobs[2].guid);',
        '    assert(schedRun.PopPendingActivationCreature(popped) && popped == schedMobs[3].guid);',
        '    assert(schedRun.PopPendingActivationCreature(popped) && popped == schedMobs[1].guid);',
        '    schedMobs[1].entry = NPC_MANASTORM_HEART;',
        '    mgr.ActivateStageCreatureOnDemand(&schedMobs[1], &schedMap, schedRun);',
        '    assert(schedMobs[1].scaledCount == 0);',
        '    schedMobs[1].entry = 5101;',
        '    mgr.ActivateStageCreatureOnDemand(&schedMobs[1], &schedMap, schedRun);',
        '    assert(schedMobs[1].scaledCount == 1);',
        '    mgr.ActivateStageCreatureOnDemand(&schedMobs[1], &schedMap, schedRun);',
        '    assert(schedMobs[1].scaledCount == 1);',
        '',
        '    schedMap.players.push_back(Map::PlayerRef{ &member1 });',
        '    Creature remoteAdd;',
        '    remoteAdd.guid = ObjectGuid::Create(200);',
        '    remoteAdd.posX = 950.0f;',
        '    assert(!mgr.ShouldActivateStageCreatureImmediately(&remoteAdd, &schedMap, schedRun));',
        '    Creature nearbyAdd;',
        '    nearbyAdd.guid = ObjectGuid::Create(201);',
        '    nearbyAdd.posX = 180.0f;',
        '    assert(mgr.ShouldActivateStageCreatureImmediately(&nearbyAdd, &schedMap, schedRun));',
        '    Player offlineNear;',
        '    offlineNear.map = &schedMap;',
        '    offlineNear.posX = 950.0f;',
        '    offlineNear.inWorld = false;',
        '    schedMap.players.push_back(Map::PlayerRef{ &offlineNear });',
        '    assert(!mgr.ShouldActivateStageCreatureImmediately(&remoteAdd, &schedMap, schedRun));',
        '    remoteAdd.summon = true;',
        '    assert(mgr.ShouldActivateStageCreatureImmediately(&remoteAdd, &schedMap, schedRun));',
        '    remoteAdd.summon = false;',
        '    schedRun._objectiveCreatureGuid = remoteAdd.guid;',
        '    assert(mgr.ShouldActivateStageCreatureImmediately(&remoteAdd, &schedMap, schedRun));',
        '',
        '    ManastormRun actRun;',
        '    actRun.SetInstanceId(101);',
        '    actRun.SetState(ManastormRunState::Preparing);',
        '    actRun._segment = ManastormSegment{ 73, 48, 0, 0, 12902 };',
        '    std::vector<Creature> mobs(55);',
        '    for (uint32 i = 0; i < 55; ++i)',
        '    {',
        '        mobs[i].guid = ObjectGuid::Create(i + 1);',
        '        mobs[i].entry = 5000 + i;',
        '        mobs[i].map = &bfd;',
        '        bfd.creatures[mobs[i].guid] = &mobs[i];',
        '        actRun.RegisterStageCreature(mobs[i].guid);',
        '    }',
        '    mobs[10].entry = ManastormGreedyDemon::Instance().demonEntry;',
        '    mobs[11].entry = ManastormRewards::Instance().keeperEntry;',
        '    mobs[5].alive = false;',
        '    actRun.UnregisterStageCreature(mobs[6].guid);',
        '',
        '    assert(mgr.ActivateStageCreature(&mobs[0], actRun));',
        '    assert(!mgr.ActivateStageCreature(&mobs[0], actRun));',
        '    assert(mobs[0].scaledCount == 1 && mobs[0].affixCount == 1 && mobs[0].maxHealth == 200);',
        '',
        '    for (uint32 i = 0; i < 55; ++i)',
        '        actRun.EnqueuePendingActivationCreature(mobs[i].guid);',
        '    assert(actRun.GetPendingActivationCreatureCount() == 54);',
        '    mgr.AdvanceStageCreatureActivation(actRun);',
        '    assert(actRun.GetPendingActivationCreatureCount() == 54);',
        '    actRun.SetState(ManastormRunState::Active);',
        '    actRun.UnregisterStageCreature(mobs[7].guid);',
        '',
        '    mgr.AdvanceStageCreatureActivation(actRun);',
        '    uint32 totalScaled = 0;',
        '    for (auto const& mob : mobs)',
        '        totalScaled += mob.scaledCount;',
        '    assert(totalScaled == 1 + STAGE_ACTIVATION_CREATURES_PER_TICK);',
        '',
        '    assert(mgr.ActivateStageCreature(&mobs[50], actRun));',
        '    assert(!mgr.ActivateStageCreature(&mobs[50], actRun));',
        '',
        '    mgr.AdvanceStageCreatureActivation(actRun);',
        '    mgr.AdvanceStageCreatureActivation(actRun);',
        '    assert(!actRun.HasPendingActivationCreatures());',
        '    for (uint32 i = 0; i < 55; ++i)',
        '    {',
        '        if (i == 5 || i == 6 || i == 7)',
        '        {',
        '            assert(mobs[i].scaledCount == 0);',
        '            continue;',
        '        }',
        '        assert(mobs[i].scaledCount == 1);',
        '        assert(mobs[i].maxHealth == 200);',
        '        if (i == 10 || i == 11)',
        '            assert(mobs[i].affixCount == 0);',
        '        else',
        '            assert(mobs[i].affixCount == 1);',
        '    }',
        '',
        '    actRun.ClearStageActivationState();',
        '    assert(!actRun.IsStageCreatureScaled(mobs[0].guid));',
        '    assert(!actRun.HasPendingActivationCreatures());',
        '',
        '    actRun._members = { 42 };',
        '    assert(actRun.HasMember(42));',
        '    assert(!actRun.HasMember(99));',
        '    assert(!actRun.HasMemberGadgetLoadout(42));',
        '    assert(!actRun.TryIsGadgetEquipped(42, 93300).has_value());',
        '    actRun.SetMemberGadgetLoadout(42, ManastormRun::GadgetSlots{});',
        '    assert(actRun.HasMemberGadgetLoadout(42));',
        '    assert(actRun.TryIsGadgetEquipped(42, 93300).has_value());',
        '    assert(!*actRun.TryIsGadgetEquipped(42, 93300));',
        '    assert(!actRun.IsGadgetEquipped(42, 93300));',
        '    actRun.SetMemberGadgetLoadout(42, ManastormRun::GadgetSlots{ 93300, 0, 93301, 0 });',
        '    assert(*actRun.TryIsGadgetEquipped(42, 93300));',
        '    assert(actRun.IsGadgetEquipped(42, 93301));',
        '',
        '    Map smCathedral;',
        '    smCathedral.mapId = MANASTORM_MAP_SCARLET_MONASTERY;',
        '    smCathedral.instanceId = 110;',
        '    smCathedral.spawnMode = 2;',
        '    smCathedral.dungeon = true;',
        '    smCathedral.scriptedPrivate = true;',
        '    uint32 const smKey = ObjectMgr::Key(MANASTORM_MAP_SCARLET_MONASTERY, 2);',
        '    sObjectMgr->creatures[601] = CreatureData{ 4298, 0, 0, 950.0f, 1390.0f };',
        '    sObjectMgr->creatures[602] = CreatureData{ 3977, 0, 0, 1150.0f, 1400.0f };',
        '    sObjectMgr->creatures[603] = CreatureData{ 4287, 0, 0, 260.0f, -340.0f };',
        '    sObjectMgr->creatures[604] = CreatureData{ 3975, 0, 0, 1838.0f, -428.0f };',
        '    sObjectMgr->creatures[605] = CreatureData{ 4543, 0, 0, 1797.0f, 1417.0f };',
        '    sObjectMgr->gameobjects[610] = GameObjectData{ 104591, 1080.0f, 1399.0f };',
        '    sObjectMgr->gameobjects[611] = GameObjectData{ 101854, 1933.0f, -431.0f };',
        '    uint32 const smGridEnt = Acore::ComputeGridCoord(884.544f, 1398.94f).GetId();',
        '    uint32 const smGridCathBoss = Acore::ComputeGridCoord(1150.0f, 1400.0f).GetId();',
        '    uint32 const smGridLib = Acore::ComputeGridCoord(260.0f, -340.0f).GetId();',
        '    uint32 const smGridArm = Acore::ComputeGridCoord(1838.0f, -428.0f).GetId();',
        '    uint32 const smGridGy = Acore::ComputeGridCoord(1797.0f, 1417.0f).GetId();',
        '    assert(smGridEnt != smGridCathBoss);',
        '    assert(smGridCathBoss != smGridLib && smGridCathBoss != smGridArm && smGridCathBoss != smGridGy);',
        '    sObjectMgr->cellsByMapMode[smKey][smGridEnt].creatures = { 601 };',
        '    sObjectMgr->cellsByMapMode[smKey][smGridCathBoss].creatures = { 602 };',
        '    sObjectMgr->cellsByMapMode[smKey][smGridCathBoss].gameobjects = { 610 };',
        '    sObjectMgr->cellsByMapMode[smKey][smGridLib].creatures = { 603 };',
        '    sObjectMgr->cellsByMapMode[smKey][smGridArm].creatures = { 604 };',
        '    sObjectMgr->cellsByMapMode[smKey][smGridArm].gameobjects = { 611 };',
        '    sObjectMgr->cellsByMapMode[smKey][smGridGy].creatures = { 605 };',
        '    ManastormRun smRun;',
        '    smRun.SetInstanceId(110);',
        '    smRun.SetState(ManastormRunState::Preparing);',
        '    smRun._segment = ManastormSegment{ 532, MANASTORM_MAP_SCARLET_MONASTERY, 2, 2450, 3977 };',
        '    mgr.InitializeStageGridPreload(&smCathedral, smRun, GameTele{ 884.544f, 1398.94f });',
        '    assert(smCathedral.IsGridLoaded(884.544f, 1398.94f));',
        '    assert(smCathedral.IsGridLoaded(1150.0f, 1400.0f));',
        '    assert(!smCathedral.IsGridLoaded(260.0f, -340.0f));',
        '    assert(!smCathedral.IsGridLoaded(1838.0f, -428.0f));',
        '    assert(!smCathedral.IsGridLoaded(1797.0f, 1417.0f));',
        '    assert(!smRun.HasPendingPreloadGrids());',
        '    assert(IsPositionInStagePreloadScope(48, GameTele{ -150.0f, -150.0f }, -10000.0f, -10000.0f));',
        '',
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
    with tempfile.TemporaryDirectory(prefix='manastorm-progressive-prep-') as directory:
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
    print('PASS: manastorm_progressive_prep source invariants and C++20 unit tests')


if __name__ == '__main__':
    main()
