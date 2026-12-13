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
    'SMART_ACTION_MOVE_TO_POS',
    'SMART_ACTION_SET_COMBAT_DISTANCE',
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
if not COMBAT_MOVEMENT_ACTIONS <= names:
    raise SystemExit(f'Unknown combat movement actions: {sorted(COMBAT_MOVEMENT_ACTIONS - names)}')

action_enum = 'enum SMART_ACTION : unsigned\n{\n' + ''.join(f'    {name} = {value},\n' for name, value in actions) + '};\n'
action_table = ''.join(
    f'    {{{name}, {str(name in COMBAT_MOVEMENT_ACTIONS).lower()}}},\n' for name, _ in actions)

prevented = method(source, 'bool SmartAI::IsMainSpellPrevented(SpellInfo const* spellInfo) const')
melees = method(source, 'bool SmartAI::MeleesThroughSchoolLockout() const')
controls = method(source, 'bool SmartAI::ControlsCombatMovement(uint32 actionType)')
is_elite = method(creature_header, 'bool isElite() const')
is_world_boss = method(creature_header, 'bool isWorldBoss() const')

harness = r'''
#include <cassert>
#include <cstdio>
using uint32 = unsigned;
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
    MapEntry const* GetEntry() const { return entry; }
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
    CreatureTemplate creatureTemplate;
    bool HasSpellCooldown(uint32 id) const { return cooldown && id == 20822; }
    bool HasFlag(unsigned field, unsigned flag) const { return field == UNIT_FIELD_FLAGS && (flags & flag); }
    bool IsSpellProhibited(SpellSchoolMask mask) const { return prohibitedMask & mask; }
    Map* GetMap() const { return map; }
    uint32 GetScriptId() const { return scriptId; }
    Player* GetCharmerOrOwnerPlayerOrPlayerItself() const { return owner; }
    bool IsRooted() const { return rooted; }
    bool IsPet() const { return pet; }
    CreatureTemplate const* GetCreatureTemplate() const { return &creatureTemplate; }
''' + is_elite + '\n' + is_world_boss + r'''
};
struct SmartAI
{
    Creature* me;
    bool mIsCharmed = false;
    bool _scriptControlsCombatMovement = false;
    static constexpr bool SchoolLockoutMeleeIncludesElites = INCLUDES_ELITES;
    bool IsAIControlled() const { return !mIsCharmed; }
    bool IsMainSpellPrevented(SpellInfo const* spellInfo) const;
    bool MeleesThroughSchoolLockout() const;
    static bool ControlsCombatMovement(uint32 actionType);
};
''' + prevented + '\n' + melees + '\n' + controls + r'''
struct ActionCase { SMART_ACTION action; bool controls; };
ActionCase const actionCases[] = {
''' + action_table + r'''};
int main()
{
    for (ActionCase const& actionCase : actionCases)
        assert(SmartAI::ControlsCombatMovement(actionCase.action) == actionCase.controls);

    MapEntry continent{true};
    MapEntry instance{false};
    Player player;
    unsigned states = 0;
    for (unsigned guards = 0; guards < 64; ++guards)
        for (unsigned mapState = 0; mapState < 3; ++mapState)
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
                            bool cooldown = legacy & 1;
                            unsigned flags = (legacy & 2 ? UNIT_FLAG_SILENCED : 0) | (legacy & 4 ? UNIT_FLAG_PACIFIED : 0);
                            SpellPreventionType prevention = SpellPreventionType(legacy / 8);

                            Map map{mapState == 0 ? nullptr : mapState == 1 ? &instance : &continent};
                            Creature creature;
                            creature.cooldown = cooldown;
                            creature.flags = flags;
                            creature.prohibitedMask = prohibited ? unsigned(SPELL_SCHOOL_MASK_FROST) : 0u;
                            creature.map = &map;
                            creature.scriptId = scripted ? 1 : 0;
                            creature.owner = owned ? &player : nullptr;
                            creature.rooted = rooted;
                            creature.pet = pet;
                            creature.creatureTemplate.rank = rank;
                            creature.creatureTemplate.type_flags = bossFlag ? CREATURE_TYPE_FLAG_BOSS_MOB : 0;
                            SmartAI ai{&creature};
                            ai.mIsCharmed = charmed;
                            ai._scriptControlsCombatMovement = scriptControls;
                            SpellInfo spell;
                            spell.PreventionType = prevention;

                            bool elite = !pet && rank != CREATURE_ELITE_NORMAL && rank != CREATURE_ELITE_RARE;
                            bool worldBoss = !pet && bossFlag;
                            bool eligible = !charmed && !scriptControls && mapState == 2 && !scripted && !owned
                                && !rooted && rank != CREATURE_ELITE_WORLDBOSS && !worldBoss
                                && (INCLUDES_ELITES || !elite);
                            assert(ai.MeleesThroughSchoolLockout() == eligible);

                            bool expected = cooldown
                                || (prevention == SPELL_PREVENTION_TYPE_SILENCE && (flags & UNIT_FLAG_SILENCED))
                                || (prevention == SPELL_PREVENTION_TYPE_PACIFY && (flags & UNIT_FLAG_PACIFIED))
                                || (eligible && prohibited);
                            assert(ai.IsMainSpellPrevented(&spell) == expected);
                            ++states;
                        }
    std::printf("%u\n", states);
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
        counts.append(subprocess.run([str(binary)], check=True, capture_output=True, text=True).stdout.strip())
print(f'PASS: school lockout melee scope ({counts[0]} states with open-world elites, {counts[1]} without), '
      f'{len(actions)} SmartAI actions classified for combat movement control')
