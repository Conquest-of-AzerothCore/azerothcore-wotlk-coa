import os
from pathlib import Path
import re
import runpy
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[3]
method = runpy.run_path(str(ROOT / 'apps/coa-tests/client_compat/run.py'))['method']
source = (ROOT / 'src/server/game/AI/SmartScripts/SmartAI.cpp').read_text(encoding='utf-8')
header = (ROOT / 'src/server/game/AI/SmartScripts/SmartAI.h').read_text(encoding='utf-8')
creature_header = (ROOT / 'src/server/game/Entities/Creature/Creature.h').read_text(encoding='utf-8')
smart_mgr = (ROOT / 'src/server/game/AI/SmartScripts/SmartScriptMgr.h').read_text(encoding='utf-8')

COMBAT_MOVEMENT_ACTIONS = {
    'SMART_ACTION_ALLOW_COMBAT_MOVEMENT',
    'SMART_ACTION_SET_EVENT_PHASE',
    'SMART_ACTION_INC_EVENT_PHASE',
    'SMART_ACTION_FOLLOW',
    'SMART_ACTION_RANDOM_PHASE',
    'SMART_ACTION_RANDOM_PHASE_RANGE',
    'SMART_ACTION_ESCORT_START',
    'SMART_ACTION_MOVE_TO_POS',
    'SMART_ACTION_SET_RANGED_MOVEMENT',
    'SMART_ACTION_START_CLOSEST_WAYPOINT',
    'SMART_ACTION_MOVE_TO_POS_TARGET',
    'SMART_ACTION_SET_COMBAT_DISTANCE',
    'SMART_ACTION_WAYPOINT_START',
    'SMART_ACTION_WAYPOINT_DATA_RANDOM',
}
TIMED_LIST_CALLS = {
    'SMART_ACTION_CALL_TIMED_ACTIONLIST',
    'SMART_ACTION_CALL_RANDOM_TIMED_ACTIONLIST',
    'SMART_ACTION_CALL_RANDOM_RANGE_TIMED_ACTIONLIST',
}

production_elites = re.search(r'static constexpr bool SchoolLockoutMeleeIncludesElites = (true|false);', header)
if not production_elites:
    raise SystemExit('SchoolLockoutMeleeIncludesElites is missing from SmartAI.h')
if production_elites.group(1) != 'true':
    raise SystemExit('Open-world elites must stay included until the owner rules on G12')

action_block = smart_mgr[smart_mgr.index('enum SMART_ACTION\n'):]
action_block = action_block[:action_block.index('\n};')]
actions = re.findall(r'^\s+(SMART_ACTION_\w+)\s*=\s*(\d+),', action_block, re.MULTILINE)
names = {name for name, _ in actions}
if not COMBAT_MOVEMENT_ACTIONS | TIMED_LIST_CALLS <= names:
    raise SystemExit(f'Unknown SmartAI actions: {sorted((COMBAT_MOVEMENT_ACTIONS | TIMED_LIST_CALLS) - names)}')
range_limit = re.search(r'static constexpr uint32 MaxScannedTimedActionListRange = (\d+);', header)
if not range_limit:
    raise SystemExit('MaxScannedTimedActionListRange is missing from SmartAI.h')

action_enum = 'enum SMART_ACTION : unsigned\n{\n' + ''.join(f'    {name} = {value},\n' for name, value in actions) + '};\n'
action_table = ''.join(
    f'    {{{name}, {str(name in COMBAT_MOVEMENT_ACTIONS).lower()}}},\n' for name, _ in actions)

prevented = method(source, 'bool SmartAI::IsMainSpellPrevented(SpellInfo const* spellInfo) const')
melees = method(source, 'bool SmartAI::MeleesThroughSchoolLockout() const')
controls = method(source, 'bool SmartAI::ControlsCombatMovement(uint32 actionType)')
script_controls = method(source, 'bool SmartAI::ScriptControlsCombatMovement() const')
events_control = method(source, 'bool SmartAI::EventsControlCombatMovement(SmartAIEventList const& events, '
                                'std::unordered_set<uint32>& visitedLists)')
called_lists = method(source, 'bool SmartAI::CalledTimedActionLists(SmartScriptHolder const& event, '
                              'std::vector<uint32>& lists)')
is_elite = method(creature_header, 'bool isElite() const')
is_world_boss = method(creature_header, 'bool isWorldBoss() const')

harness = r'''
#include <array>
#include <cassert>
#include <cstdio>
#include <limits>
#include <map>
#include <unordered_set>
#include <vector>
using uint32 = unsigned;
using int32 = int;
constexpr unsigned UNIT_FIELD_FLAGS = 1;
constexpr unsigned UNIT_FLAG_SILENCED = 0x2000;
constexpr unsigned UNIT_FLAG_PACIFIED = 0x20000;
constexpr unsigned CREATURE_TYPE_FLAG_BOSS_MOB = 0x4;
enum SpellPreventionType : unsigned { SPELL_PREVENTION_TYPE_NONE, SPELL_PREVENTION_TYPE_SILENCE, SPELL_PREVENTION_TYPE_PACIFY };
enum SpellSchoolMask : unsigned { SPELL_SCHOOL_MASK_FROST = 16 };
enum CreatureEliteType : unsigned
{
    CREATURE_ELITE_NORMAL = 0,
    CREATURE_ELITE_ELITE = 1,
    CREATURE_ELITE_RAREELITE = 2,
    CREATURE_ELITE_WORLDBOSS = 3,
    CREATURE_ELITE_RARE = 4,
};
''' + action_enum + r'''
enum SmartEscortState : unsigned { SMART_ESCORT_NONE = 0, SMART_ESCORT_ESCORTING = 1 };
enum SmartScriptType : unsigned { SMART_SCRIPT_TYPE_TIMED_ACTIONLIST = 9 };
struct SmartScriptHolder
{
    SMART_ACTION type = SMART_ACTION_CAST;
    struct
    {
        struct { uint32 id = 0; } timedActionList;
        struct { std::array<uint32, 6> actionLists{}; } randTimedActionList;
    } action;
    SMART_ACTION GetActionType() const { return type; }
};
using SmartAIEventList = std::vector<SmartScriptHolder>;
struct SmartAIMgr
{
    std::map<int32, SmartAIEventList> lists;
    unsigned lookups = 0;
    SmartAIEventList GetScript(int32 entry, SmartScriptType type)
    {
        assert(type == SMART_SCRIPT_TYPE_TIMED_ACTIONLIST);
        ++lookups;
        auto found = lists.find(entry);
        return found == lists.end() ? SmartAIEventList() : found->second;
    }
};
SmartAIMgr smartAIMgr;
SmartAIMgr* const sSmartScriptMgr = &smartAIMgr;
struct SmartScript
{
    SmartAIEventList events;
    SmartAIEventList timedActionList;
    SmartAIEventList const& GetEvents() const { return events; }
    SmartAIEventList const& GetTimedActionList() const { return timedActionList; }
};
struct SpellInfo
{
    uint32 Id = 20822;
    SpellPreventionType PreventionType = SPELL_PREVENTION_TYPE_SILENCE;
    SpellSchoolMask GetSchoolMask() const { return SPELL_SCHOOL_MASK_FROST; }
};
struct MapEntry
{
    bool continent = false;
    bool IsContinent() const { return continent; }
};
struct Map
{
    MapEntry const* entry = nullptr;
    bool nonRaidDungeon = false;
    MapEntry const* GetEntry() const { return entry; }
    bool IsNonRaidDungeon() const { return nonRaidDungeon; }
};
struct Player {};
struct CreatureTemplate
{
    uint32 rank = CREATURE_ELITE_NORMAL;
    uint32 type_flags = 0;
};
struct Creature
{
    bool cooldown = false;
    unsigned flags = 0;
    unsigned prohibitedMask = 0;
    Map* map = nullptr;
    uint32 scriptId = 0;
    Player* owner = nullptr;
    bool rooted = false;
    bool pet = false;
    bool summon = false;
    bool dungeonBoss = false;
    CreatureTemplate creatureTemplate;
    bool HasSpellCooldown(uint32 id) const { return cooldown && id == 20822; }
    bool HasFlag(unsigned field, unsigned flag) const { return field == UNIT_FIELD_FLAGS && (flags & flag); }
    bool IsSpellProhibited(SpellSchoolMask mask) const { return prohibitedMask & mask; }
    Map* GetMap() const { return map; }
    uint32 GetScriptId() const { return scriptId; }
    Player* GetCharmerOrOwnerPlayerOrPlayerItself() const { return owner; }
    bool IsRooted() const { return rooted; }
    bool IsPet() const { return pet; }
    bool IsSummon() const { return summon; }
    bool IsDungeonBoss() const { return dungeonBoss; }
    CreatureTemplate const* GetCreatureTemplate() const { return &creatureTemplate; }
''' + is_elite + '\n' + is_world_boss + r'''
};
struct SmartAI
{
    Creature* me;
    bool mIsCharmed = false;
    uint32 mEscortState = SMART_ESCORT_NONE;
    SmartScript mScript;
    static constexpr bool SchoolLockoutMeleeIncludesElites = INCLUDES_ELITES;
    static constexpr uint32 MaxScannedTimedActionListRange = ''' + range_limit.group(1) + r''';
    bool IsAIControlled() const { return !mIsCharmed; }
    bool IsMainSpellPrevented(SpellInfo const* spellInfo) const;
    bool MeleesThroughSchoolLockout() const;
    bool ScriptControlsCombatMovement() const;
    static bool EventsControlCombatMovement(SmartAIEventList const& events, std::unordered_set<uint32>& visitedLists);
    static bool CalledTimedActionLists(SmartScriptHolder const& event, std::vector<uint32>& lists);
    static bool ControlsCombatMovement(uint32 actionType);
};
''' + '\n'.join([prevented, melees, script_controls, events_control, called_lists, controls]) + r'''
struct ActionCase { SMART_ACTION action; bool controls; };
ActionCase const actionCases[] = {
''' + action_table + r'''};
SmartScriptHolder Action(SMART_ACTION type)
{
    SmartScriptHolder holder;
    holder.type = type;
    return holder;
}
SmartScriptHolder CallList(uint32 list)
{
    SmartScriptHolder holder = Action(SMART_ACTION_CALL_TIMED_ACTIONLIST);
    holder.action.timedActionList.id = list;
    return holder;
}
SmartScriptHolder CallRandomLists(std::array<uint32, 6> lists)
{
    SmartScriptHolder holder = Action(SMART_ACTION_CALL_RANDOM_TIMED_ACTIONLIST);
    holder.action.randTimedActionList.actionLists = lists;
    return holder;
}
SmartScriptHolder CallListRange(uint32 first, uint32 last)
{
    SmartScriptHolder holder = Action(SMART_ACTION_CALL_RANDOM_RANGE_TIMED_ACTIONLIST);
    holder.action.randTimedActionList.actionLists[0] = first;
    holder.action.randTimedActionList.actionLists[1] = last;
    return holder;
}
bool ScriptControls(SmartAIEventList events, SmartAIEventList running = {})
{
    Creature creature;
    SmartAI ai{&creature, false, SMART_ESCORT_NONE, SmartScript{}};
    ai.mScript.events = events;
    ai.mScript.timedActionList = running;
    return ai.ScriptControlsCombatMovement();
}
unsigned CheckTimedActionLists()
{
    SmartScriptHolder const cast = Action(SMART_ACTION_CAST);
    SmartScriptHolder const phase = Action(SMART_ACTION_SET_EVENT_PHASE);
    SmartScriptHolder const escort = Action(SMART_ACTION_ESCORT_START);
    smartAIMgr.lists = {
        {100, {cast}},
        {101, {cast, phase}},
        {102, {cast, CallList(103)}},
        {103, {escort}},
        {104, {CallList(105)}},
        {105, {CallList(104), cast}},
        {110, {cast}},
        {111, {cast}},
        {112, {Action(SMART_ACTION_SET_RANGED_MOVEMENT)}},
    };
    unsigned checks = 0;
    auto check = [&checks](bool actual, bool expected) { assert(actual == expected); ++checks; };
    check(ScriptControls({cast}), false);
    check(ScriptControls({cast, phase}), true);
    check(ScriptControls({CallList(100)}), false);
    check(ScriptControls({CallList(101)}), true);
    check(ScriptControls({CallList(102)}), true);
    check(ScriptControls({CallList(104)}), false);
    check(ScriptControls({CallList(999)}), false);
    check(ScriptControls({CallRandomLists({0, 100, 0, 110, 0, 0})}), false);
    check(ScriptControls({CallRandomLists({100, 0, 101, 0, 0, 0})}), true);
    check(ScriptControls({CallListRange(110, 111)}), false);
    check(ScriptControls({CallListRange(110, 112)}), true);
    check(ScriptControls({CallListRange(111, 110)}), true);
    check(ScriptControls({CallListRange(1000, 1000 + SmartAI::MaxScannedTimedActionListRange - 1)}), false);
    check(ScriptControls({CallListRange(1000, 1000 + SmartAI::MaxScannedTimedActionListRange)}), true);
    smartAIMgr.lookups = 0;
    check(ScriptControls({CallListRange(std::numeric_limits<uint32>::max() - 1, std::numeric_limits<uint32>::max())}),
          false);
    check(smartAIMgr.lookups == 2, true);
    check(ScriptControls({cast}, {cast}), false);
    check(ScriptControls({cast}, {cast, Action(SMART_ACTION_MOVE_TO_POS_TARGET)}), true);
    smartAIMgr.lookups = 0;
    check(ScriptControls({CallList(104), CallList(105), CallList(104)}), false);
    check(smartAIMgr.lookups == 2, true);
    for (ActionCase const& actionCase : actionCases)
        check(ScriptControls({Action(actionCase.action)}), actionCase.controls);
    return checks;
}
int main()
{
    for (ActionCase const& actionCase : actionCases)
        assert(SmartAI::ControlsCombatMovement(actionCase.action) == actionCase.controls);
    unsigned const listChecks = CheckTimedActionLists();
    smartAIMgr.lists = {};

    MapEntry continent{true};
    MapEntry instance{false};
    Player player;
    unsigned states = 0;
    for (unsigned guards = 0; guards < 256; ++guards)
        for (unsigned mapState = 0; mapState < 5; ++mapState)
            for (uint32 rank = 0; rank <= CREATURE_ELITE_RARE; ++rank)
                for (bool bossFlag : {false, true})
                    for (unsigned legacy = 0; legacy < 24; ++legacy)
                        for (bool prohibited : {false, true})
                        {
                            bool charmed = guards & 1;
                            bool scriptControls = guards & 2;
                            bool scripted = guards & 4;
                            bool owned = guards & 8;
                            bool rooted = guards & 16;
                            bool pet = guards & 32;
                            bool summon = guards & 64;
                            bool escorting = guards & 128;
                            bool cooldown = legacy & 1;
                            unsigned flags = (legacy & 2 ? UNIT_FLAG_SILENCED : 0) | (legacy & 4 ? UNIT_FLAG_PACIFIED : 0);
                            SpellPreventionType prevention = SpellPreventionType(legacy / 8);

                            bool dungeonBoss = mapState == 4;
                            Map map{mapState == 0 ? nullptr : mapState == 2 ? &continent : &instance, mapState >= 3};
                            Creature creature;
                            creature.cooldown = cooldown;
                            creature.flags = flags;
                            creature.prohibitedMask = prohibited ? unsigned(SPELL_SCHOOL_MASK_FROST) : 0u;
                            creature.map = &map;
                            creature.scriptId = scripted ? 1 : 0;
                            creature.owner = owned ? &player : nullptr;
                            creature.rooted = rooted;
                            creature.pet = pet;
                            creature.summon = summon;
                            creature.dungeonBoss = dungeonBoss;
                            creature.creatureTemplate.rank = rank;
                            creature.creatureTemplate.type_flags = bossFlag ? CREATURE_TYPE_FLAG_BOSS_MOB : 0;
                            SmartAI ai{&creature, false, SMART_ESCORT_NONE, SmartScript{}};
                            ai.mIsCharmed = charmed;
                            ai.mEscortState = escorting ? SMART_ESCORT_ESCORTING : SMART_ESCORT_NONE;
                            ai.mScript.events = {Action(SMART_ACTION_CAST)};
                            if (scriptControls)
                                ai.mScript.events.push_back(Action(SMART_ACTION_ALLOW_COMBAT_MOVEMENT));
                            SpellInfo spell;
                            spell.PreventionType = prevention;

                            bool elite = !pet && rank != CREATURE_ELITE_NORMAL && rank != CREATURE_ELITE_RARE;
                            bool worldBoss = !pet && bossFlag;
                            bool eligible = !charmed && !scriptControls && (mapState == 2 || mapState == 3) && !scripted && !owned
                                && !rooted && !summon && !escorting && rank != CREATURE_ELITE_WORLDBOSS && !worldBoss
                                && (INCLUDES_ELITES || !elite);
                            assert(ai.MeleesThroughSchoolLockout() == eligible);

                            bool expected = cooldown
                                || (prevention == SPELL_PREVENTION_TYPE_SILENCE && (flags & UNIT_FLAG_SILENCED))
                                || (prevention == SPELL_PREVENTION_TYPE_PACIFY && (flags & UNIT_FLAG_PACIFIED))
                                || (eligible && prohibited);
                            assert(ai.IsMainSpellPrevented(&spell) == expected);
                            ++states;
                        }
    std::printf("%u %u\n", states, listChecks);
}
'''
harness = '#include <initializer_list>\n' + harness.replace('[[nodiscard]] ', '')
compiler = os.environ.get('CXX') or shutil.which('c++') or shutil.which('g++')
if not compiler:
    raise SystemExit('A C++20 compiler is required')
with tempfile.TemporaryDirectory(prefix='smart-ai-school-lockout-') as directory:
    path = Path(directory)
    cpp = path / 'test.cpp'
    cpp.write_text(harness, encoding='utf-8')
    counts = []
    for includes_elites in (1, 0):
        binary = path / f'test-{includes_elites}'
        subprocess.run([compiler, '-std=c++20', '-Wall', '-Wextra', '-Werror', f'-DINCLUDES_ELITES={includes_elites}',
                        str(cpp), '-o', str(binary)], check=True)
        counts.append(subprocess.run([str(binary)], check=True, capture_output=True, text=True).stdout.split())
print(f'PASS: school lockout melee scope ({counts[0][0]} states with open-world elites, {counts[1][0]} without), '
      f'{len(actions)} SmartAI actions classified for combat movement control, {counts[0][1]} script and '
      f'timed action list checks')
