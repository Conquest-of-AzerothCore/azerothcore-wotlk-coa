CLI_DESCRIPTION = """Run relevant fast source checks for a diff. Never compile or start a worldserver.

Use --plan to inspect selection, --base for a branch/PR diff, or --all for the complete fast set.
The existing client-compatibility C++ test is selected separately for CI, where compilation is configured.
"""

import argparse
from concurrent.futures import ThreadPoolExecutor
from fnmatch import fnmatchcase
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import threading
import time

from check_change_boundaries import ROOT, changed_paths


GAMEPLAY = 'apps/coa-gameplay-test/'
CONFORMANCE = GAMEPLAY + 'conformance/'
DBC = 'apps/coa-dbc/'
MECHANICS = 'apps/coa-mechanics/'
COA = 'src/server/coa/'
COA_TESTS = 'apps/coa-tests/'
NATIVE_DBC = 'src/server/shared/DataStores/'
CONTENT = 'apps/coa-world-content/'
SNAPSHOTS = CONFORMANCE + 'snapshots/'
ENGINE_FILES = ['src/server/game/Entities/Unit/Unit.cpp', 'src/server/game/Entities/Unit/Unit.h',
                'src/server/game/Entities/Unit/StatSystem.cpp', 'src/server/game/Spells/Spell.cpp',
                'src/server/game/Spells/Spell.h', 'src/server/game/Spells/SpellEffects.cpp',
                'src/server/game/Spells/SpellInfo.cpp', 'src/server/game/Spells/SpellInfo.h',
                'src/server/game/Spells/SpellInfoCorrections.cpp', 'src/server/game/Spells/SpellMgr.cpp',
                'src/server/game/Spells/SpellMgr.h', 'src/server/game/Spells/SpellScript.cpp',
                'src/server/game/Spells/Auras/SpellAuraEffects.cpp', 'src/server/game/Spells/Auras/SpellAuras.cpp']
COA_FILE_CLASSES = 'tools/coa_file_classes.json'
CLASS_FILE_PREFIXES = {
    12: ('AscensionBarbarian', 'CLASS_BARBARIAN'),
    13: ('AscensionWitchDoctor', 'CLASS_WITCH_DOCTOR'),
    14: ('AscensionFelsworn', 'CLASS_DEMON_HUNTER'),
    15: ('AscensionWitchHunter', 'CLASS_WITCH_HUNTER'),
    16: ('AscensionStormbringer', 'CLASS_STORMBRINGER'),
    17: ('AscensionXoroth', 'CLASS_FLESHWARDEN'),
    18: ('AscensionGuardian', 'CLASS_GUARDIAN'),
    19: ('AscensionTemplar', 'CLASS_MONK'),
    20: ('AscensionBloodmage', 'CLASS_SON_OF_ARUGAL'),
    21: ('AscensionRanger', 'CLASS_RANGER'),
    22: ('AscensionChronomancer', 'CLASS_CHRONOMANCER'),
    23: ('AscensionNecromancer', 'CLASS_NECROMANCER'),
    24: ('AscensionPyromancer', 'CLASS_PYROMANCER'),
    25: ('AscensionCultist', 'CLASS_CULTIST'),
    26: ('AscensionStarcaller', 'CLASS_STARCALLER'),
    27: ('AscensionSunCleric', 'CLASS_SUN_CLERIC'),
    28: ('AscensionTinker', 'CLASS_TINKER'),
    29: ('AscensionVenomancer', 'CLASS_PROPHET'),
    30: ('AscensionReaper', 'CLASS_REAPER'),
    31: ('AscensionPrimalist', 'CLASS_WILDWALKER'),
    32: ('AscensionRunemaster', 'CLASS_SPIRIT_MAGE'),
}
COMMAND_TIMEOUT = 300
HEAVY_TIMEOUT = 600
HEAVY_JOBS = 6
HEAVY_SCRIPTS = {CONFORMANCE + 'test_kinds.py', CONFORMANCE + 'test_coverage.py', CONFORMANCE + 'snapshots.py'}
CONTROL_FILES = {'tools/check_source.py', 'tools/test_source.py', '.github/workflows/quality.yml'}
SUITES = {
    'source-tools': {
        'paths': ['tools/check_*.py', 'tools/test_*.py', 'tools/comment_policy.py', 'tools/verify_*.py',
                  GAMEPLAY + 'batch.py', GAMEPLAY + 'catalog.py', GAMEPLAY + 'run.py'],
        'commands': [['tools/test_source.py'], ['tools/test_change_boundaries.py'], ['tools/test_registrations.py'],
                     ['tools/test_comments.py'], ['tools/test_verify_all.py'], ['tools/test_check_repository.py']],
    },
    'class-buffs': {
        'paths': ['tools/coa_class_buffs.py', 'tools/test_coa_class_buffs.py',
                  'data/sql/updates/pending_db_world/*.sql'],
        'commands': [['tools/test_coa_class_buffs.py']],
    },
    'proc-audit': {
        'paths': ['tools/coa_proc_audit.py', 'tools/test_coa_proc_audit.py',
                  DBC + 'client_dbc.py', CONFORMANCE + 'streamed.py',
                  COA + '*.cpp', COA + '*.h',
                  'data/sql/base/db_world/spell_proc.sql',
                  'data/sql/base/db_world/spell_script_names.sql',
                  'data/sql/base/db_world/spell_ranks.sql',
                  'data/sql/updates/db_world/*.sql',
                  'data/sql/updates/pending_db_world/*.sql'],
        'commands': [['tools/test_coa_proc_audit.py'], ['tools/coa_proc_audit.py', '--no-dbc', '--check']],
    },
    'molten-core-sql': {
        'paths': ['data/sql/updates/pending_db_world/*molten_core*.sql'],
        'commands': [['tools/test_molten_core_smart_scripts_base_entry.py'],
                     ['tools/test_molten_core_damage_info.py']],
    },
    'molten-core-bosses': {
        'paths': ['src/server/scripts/EasternKingdoms/BlackrockMountain/MoltenCore/boss_ragnaros.cpp',
                  'modules/mod-coa-raid-difficulty/src/boss_geddon_coa.cpp',
                  'modules/mod-coa-raid-difficulty/src/boss_magmadar_coa.cpp',
                  'modules/mod-coa-raid-difficulty/src/boss_shazzrah_coa.cpp',
                  'data/sql/updates/pending_db_world/*molten_core_lucifron_impending_doom.sql'],
        'commands': [['tools/test_molten_core_boss_timings.py']],
    },
    'codestyle': {
        'paths': ['apps/codestyle/*', '.editorconfig'],
        'commands': [['apps/codestyle/tests/test_scoped_lint.py']],
    },
    'issue-labeler': {
        'paths': ['.github/scripts/*', '.github/workflows/issue-labeler.yml'],
        'commands': [['.github/scripts/test_label_issues.py']],
    },
    'dbc': {
        'paths': [DBC + '*.py', DBC + 'coa-dbc-viewer', DBC + 'viewer.html',
                  NATIVE_DBC + 'DBCStructure.h', NATIVE_DBC + 'DBCfmt.h'],
        'commands': [[DBC + 'test_client_dbc.py'], [DBC + 'test_inspector.py'], [DBC + 'test_capture_sql.py']],
    },
    'mechanics': {
        'paths': [MECHANICS + '*.py', MECHANICS + '*.json', DBC + '*.py',
                  NATIVE_DBC + 'DBCStructure.h', NATIVE_DBC + 'DBCfmt.h', GAMEPLAY + '*.py', GAMEPLAY + '*.json'],
        'commands': [[MECHANICS + 'test_mechanic_map.py'], [MECHANICS + 'mechanic_map.py', 'check']],
    },
    'gameplay': {
        'paths': [GAMEPLAY + '*.py', GAMEPLAY + '*.json', COA + 'CoAGameplayTest*'],
        'commands': [[GAMEPLAY + 'test_runner.py'], [GAMEPLAY + 'test_world_cache.py'],
                     [GAMEPLAY + 'test_verification.py'], [GAMEPLAY + 'test_batch.py'],
                     [GAMEPLAY + 'catalog.py', '--check']],
    },
    'conformance': {
        'paths': [CONFORMANCE + '*', GAMEPLAY + 'run.py', GAMEPLAY + 'batch.py', GAMEPLAY + 'catalog.py',
                  GAMEPLAY + 'verification.py', GAMEPLAY + 'world_cache.py', DBC + '*.py',
                  COA + 'AscensionSpellProgressionData.h', COA + 'AscensionLiveBaselineData.h',
                  COA + 'AscensionCustomClassData.h', COA + 'AscensionTaughtAbilityData.h',
                  'src/server/shared/SharedDefines.h'],
        'commands': [[CONFORMANCE + 'test_mitigation.py'], [CONFORMANCE + 'test_classes.py'],
                     [CONFORMANCE + 'test_tooltip.py'], [CONFORMANCE + 'test_values.py'],
                     [CONFORMANCE + 'test_profile.py'],
                     [CONFORMANCE + 'test_hits.py'], [CONFORMANCE + 'test_compare.py'],
                     [CONFORMANCE + 'test_tool_items_stale_aura_and_energy_fill.py'],
                     [CONFORMANCE + 'test_bonus_data.py'], [CONFORMANCE + 'test_custom_attr.py'],
                     [CONFORMANCE + 'test_procs.py'], [CONFORMANCE + 'test_stack.py'],
                     [CONFORMANCE + 'test_diff.py'], [CONFORMANCE + 'test_passives.py'],
                     [CONFORMANCE + 'test_behaviours.py'], [CONFORMANCE + 'test_observations.py'],
                     [CONFORMANCE + 'test_tooltip_readings.py'],
                     [CONFORMANCE + 'test_triggers.py'], [CONFORMANCE + 'test_trigger_dummy_distance.py'],
                     [CONFORMANCE + 'test_questions.py'],
                     [CONFORMANCE + 'test_coverage.py'], [CONFORMANCE + 'test_scaffold.py'],
                     [CONFORMANCE + 'test_sheets.py'], [CONFORMANCE + 'test_records.py'],
                     [CONFORMANCE + 'test_score.py'], [CONFORMANCE + 'test_prove.py'],
                     [CONFORMANCE + 'test_expiry.py'], [CONFORMANCE + 'test_kinds.py'],
                     [CONFORMANCE + 'test_mutants.py'], [CONFORMANCE + 'test_taken_hit_counts.py'],
                     [CONFORMANCE + 'test_k3.py'], [CONFORMANCE + 'test_sample.py'],
                     [CONFORMANCE + 'test_packets.py'], [CONFORMANCE + 'test_class_map.py'],
                     [CONFORMANCE + 'test_audit.py'], [CONFORMANCE + 'test_buckets.py'],
                     [CONFORMANCE + 'test_aura354.py'], [CONFORMANCE + 'test_ledger.py'],
                     [CONFORMANCE + 'test_extra_spells.py'],
                     [CONFORMANCE + 'test_cost.py'],
                     [CONFORMANCE + 'test_minions.py'], [CONFORMANCE + 'test_snapshots.py'],
                     [CONFORMANCE + 'test_tally.py'], [CONFORMANCE + 'test_cycle.py'],
                     [CONFORMANCE + 'test_hit_ratio_avoided.py'], [CONFORMANCE + 'test_rerun.py'],
                     [CONFORMANCE + 'test_hit_cast_auras.py'], [CONFORMANCE + 'test_hit_target_entry.py'],
                     [CONFORMANCE + 'test_hit_ratio_swing_cast.py'],
                     [CONFORMANCE + 'test_hit_ratio_clear_target_diminishing.py'],
                     [CONFORMANCE + 'test_short.py'], [CONFORMANCE + 'test_screen.py']],
    },
    'world-content': {
        'paths': [CONTENT + '*.py'],
        'commands': [[CONTENT + 'test_validate_content.py'], [CONTENT + 'test_archive.py']],
    },
    'registrations': {
        'paths': [COA + '*.cpp', COA + '*.h', COA + 'CMakeLists.txt', 'src/server/apps/worldserver/Main.cpp',
                  'tools/*registrations.py'],
        'commands': [['tools/check_registrations.py']],
    },
    'class-files': {
        'paths': [COA + '*.cpp', COA + '*.h', COA_FILE_CLASSES, SNAPSHOTS + '*.json', CONFORMANCE + 'snapshots.py',
                  'tools/test_class_files.py'],
        'commands': [['tools/test_class_files.py']],
    },
}
CLIENT_COMPAT_PATHS = [COA_TESTS + 'client_compat/*', COA_TESTS + 'core_integration/*',
                       COA + 'CoASpellbook.*', COA + 'CMakeLists.txt', 'src/server/game/Server/WorldSocket.*',
                       'src/server/game/Entities/Player/*', 'src/server/shared/DataStores/*',
                       'src/common/DataStores/*', 'src/common/Define.h', 'src/common/Common.h']
CONFORMANCE_SQL_PATHS = ['data/sql/updates/db_world/*.sql', 'data/sql/updates/pending_db_world/*.sql']
CONFORMANCE_SQL_TABLES = re.compile(r'\b(?:coa_client_spell_description|spell_custom_attr)\b', re.IGNORECASE)


ENGINE_FILE_RULE = (
    'a shared engine file changed: apply strict-necessity triage (docs/coa/class-conformance.md 14.5, ADR 1705) -- '
    'skip for Tier 0 out-of-scope changes, narrow to --class N --short for Tier 1 bounded changes (<= 4 classes), '
    'or run the required cross-class short screen below for Tier 2 combat/stat/spell changes (> 4 classes); state '
    'the tier and reason in the PR')
SHARED_CLASS_FILE_RULE = (
    'a shared CoA file changed: apply strict-necessity triage (docs/coa/class-conformance.md 14.5, ADR 1705) -- '
    'skip for Tier 0 out-of-scope changes, narrow to --class N --short for Tier 1 bounded changes (<= 4 classes), '
    'or run the required cross-class short screen below for Tier 2 combat/stat/spell changes (> 4 classes); state '
    'the tier and reason in the PR')
CLASS_FILE_RULE = (
    "advisory, not required: a finished class's own files changed; run focused scenarios or the short command below "
    'when the change can move its measurements (docs/coa/class-conformance.md 14.5, ADR 1705)')


def matches(paths, patterns):
    return any(fnmatchcase(path, pattern) for path in paths for pattern in patterns)


def select(paths, all_checks=False, mechanic_sources=(), conformance_sources=()):
    full = all_checks or bool(set(paths) & CONTROL_FILES)
    selected = [key for key, suite in SUITES.items() if full or matches(paths, suite['paths'])
                or (key == 'mechanics' and set(paths) & set(mechanic_sources))
                or (key == 'conformance' and set(paths) & set(conformance_sources))]
    return {'checks': selected, 'client_compat': full or matches(paths, CLIENT_COMPAT_PATHS)}


def conformance_sql_sources(paths, base='HEAD', root=ROOT):
    root = Path(root)
    matched = set()
    for path in paths:
        if not any(fnmatchcase(path, pattern) for pattern in CONFORMANCE_SQL_PATHS):
            continue
        candidate = root / path
        if candidate.is_file():
            text = candidate.read_text(encoding='utf-8', errors='replace')
            if CONFORMANCE_SQL_TABLES.search(text):
                matched.add(path)
                continue
        try:
            result = subprocess.run(['git', 'show', f'{base}:{path}'], cwd=root, capture_output=True, text=True,
                                    check=False)
            base_text = result.stdout if result.returncode == 0 else ''
        except OSError:
            base_text = ''
        if CONFORMANCE_SQL_TABLES.search(base_text):
            matched.add(path)
    return matched


def reviewed_sources(root=ROOT):
    entries = json.loads((root / MECHANICS / 'entries.json').read_text(encoding='utf-8'))
    return {step['source']['path'] for entry in entries['entries'] for step in entry['execution']}


def finished_classes(root=ROOT):
    classes = []
    for path in sorted((root / SNAPSHOTS).glob('*.json')):
        snapshot = json.loads(path.read_text(encoding='utf-8'))
        classes.append({'class_id': snapshot['class_id'], 'class_name': snapshot['class_name'],
                        'generations': {name: generation['arguments']
                                        for name, generation in sorted(snapshot['generations'].items())}})
    return classes


def coa_file_classes(root=ROOT):
    return json.loads((root / COA_FILE_CLASSES).read_text(encoding='utf-8'))


def class_file_owner(path, classes):
    if path in classes['shared'] or path in classes['no_effect']:
        return None
    name = path[len(COA):]
    if not path.startswith(COA) or '/' in name or not name.endswith(('.cpp', '.h')):
        return None
    for class_id, (prefix, _) in CLASS_FILE_PREFIXES.items():
        if re.match(prefix + r'[A-Z.]', name):
            return class_id
    return None


def class_reference_pattern(class_ids):
    if not class_ids:
        return None
    prefixes = '|'.join(CLASS_FILE_PREFIXES[class_id][0] for class_id in class_ids)
    constants = '|'.join(CLASS_FILE_PREFIXES[class_id][1] for class_id in class_ids)
    return re.compile(rf'#[ \t]*include\s*"(?:{prefixes})(?:[A-Z]\w*)?\.h"|\b(?:{prefixes})::|\b(?:{constants})\b')


def reads_class(path, pattern, root):
    text = (root / path).read_text(encoding='utf-8', errors='replace')
    return pattern is not None and pattern.search(text) is not None


def names_finished_class(path, root=ROOT):
    pattern = class_reference_pattern([entry['class_id'] for entry in finished_classes(root)])
    return reads_class(path, pattern, root)


def classification_errors(root=ROOT):
    classes = coa_file_classes(root)
    shared, no_effect = set(classes['shared']), set(classes['no_effect'])
    finished = [entry['class_id'] for entry in finished_classes(root)]
    errors = []
    present = {path.relative_to(root).as_posix() for suffix in ('*.cpp', '*.h')
               for path in (root / COA).rglob(suffix) if path.is_file()}
    for path in sorted(present):
        owner = class_file_owner(path, classes)
        if path in shared and path in no_effect:
            errors.append(f'{path}: listed in both shared and no_effect')
        elif owner is None and path not in shared and path not in no_effect:
            errors.append(f'{path}: in no category')
        elif owner is not None and reads_class(path, class_reference_pattern(
                [class_id for class_id in finished if class_id != owner]), root):
            errors.append(f'{path}: owned by class {owner} but names another finished class')
    for path in sorted(shared | no_effect):
        if not (root / path).is_file():
            errors.append(f'{path}: listed but not a file')
    for path in sorted(no_effect):
        if class_file_owner(path, {'shared': [], 'no_effect': {}}) is not None:
            errors.append(f'{path}: no_effect file matches a class prefix')
    return sorted(errors)


def snapshot_commands(root=ROOT):
    return [[CONFORMANCE + 'snapshots.py', 'check', '--class', str(entry['class_id'])]
            for entry in finished_classes(root)]


def rerun_invocation(class_ids=()):
    command = 'python -B ' + CONFORMANCE + 'conformance.py rerun --short --records <count-of-record map>'
    return command + ''.join(f' --class {class_id}' for class_id in class_ids)


def conformance_reruns(paths, root=ROOT):
    engine = sorted(set(paths) & set(ENGINE_FILES))
    classes_data = coa_file_classes(root)
    finished = finished_classes(root)
    finished_ids = {entry['class_id'] for entry in finished}
    class_names = {entry['class_id']: entry['class_name'] for entry in finished}
    shared, owned = [], []
    for path in sorted(set(paths)):
        if not (path.startswith(COA) and path.endswith(('.cpp', '.h'))):
            continue
        if path in classes_data['no_effect']:
            continue
        owner = class_file_owner(path, classes_data)
        if owner is None:
            shared.append(path)
        elif owner in finished_ids:
            owned.append({'path': path, 'class_id': owner, 'class_name': class_names[owner]})
    if not (engine or shared or owned):
        return None
    everything = bool(engine or shared)
    selected = sorted(finished_ids if everything else {entry['class_id'] for entry in owned})
    classes = [{'class_id': entry['class_id'], 'class_name': entry['class_name'], 'generation': name}
               for entry in finished if entry['class_id'] in selected for name in entry['generations']]
    rule = ENGINE_FILE_RULE if engine else SHARED_CLASS_FILE_RULE if shared else CLASS_FILE_RULE
    return {'engine_files': engine, 'shared_class_files': shared, 'class_files': owned,
            'advisory': not everything, 'enforced': False, 'rule': rule,
            'command': rerun_invocation() if everything else rerun_invocation(selected), 'classes': classes}


def rerun_text(reruns):
    listing = ', '.join(f"{entry['class_name']} ({entry['class_id']}) {entry['generation']}"
                        for entry in reruns['classes'])
    lines = []
    if reruns['engine_files']:
        lines.append('Shared engine files changed: ' + ', '.join(reruns['engine_files']))
    if reruns['shared_class_files']:
        lines.append('Shared class files changed: ' + ', '.join(reruns['shared_class_files']))
    if reruns['class_files']:
        lines.append('Finished-class files changed: ' + ', '.join(
            f"{entry['path']} ({entry['class_name']} {entry['class_id']})" for entry in reruns['class_files']))
    lines += [reruns['rule'] + ':', '  ' + reruns['command'], '  classes: ' + listing]
    return '\n'.join(lines) + '\n'


def commands_for(selection, base, all_checks=False, allow_historical_sql=False):
    boundaries = ['tools/check_change_boundaries.py', '--base', base]
    if allow_historical_sql:
        boundaries.append('--allow-historical-sql')
    comments = ['tools/check_comments.py', '--base', base]
    if all_checks:
        comments.append('--all')
    snapshots = snapshot_commands() if 'conformance' in selection['checks'] else []
    return [boundaries, comments, *(command for key in selection['checks'] for command in SUITES[key]['commands']),
            *snapshots]


def is_heavy(arguments):
    return bool(arguments) and arguments[0] in HEAVY_SCRIPTS


def run_command(arguments, root, environment):
    started = time.monotonic()
    record = {'command': [sys.executable, '-B', *arguments], 'status': 'failed'}
    try:
        result = subprocess.run(record['command'], cwd=root, capture_output=True, text=True,
                                timeout=HEAVY_TIMEOUT if is_heavy(arguments) else COMMAND_TIMEOUT, env=environment)
        record.update(status='passed' if result.returncode == 0 else 'failed', returncode=result.returncode,
                      output=(result.stdout + result.stderr)[-20000:])
    except (OSError, subprocess.TimeoutExpired) as error:
        record['message'] = str(error)
    record['seconds'] = round(time.monotonic() - started, 3)
    return record


def execute(commands, root=ROOT, jobs=None, heavy_jobs=HEAVY_JOBS):
    environment = dict(os.environ)
    environment.pop('PYTHONOPTIMIZE', None)
    workers = max(1, min(jobs or os.cpu_count() or 1, len(commands))) if commands else 1
    if workers <= 1:
        return [run_command(arguments, root, environment) for arguments in commands]
    heavy_slots = threading.BoundedSemaphore(max(1, heavy_jobs))

    def run(arguments):
        if not is_heavy(arguments):
            return run_command(arguments, root, environment)
        with heavy_slots:
            return run_command(arguments, root, environment)

    with ThreadPoolExecutor(max_workers=workers) as pool:
        return list(pool.map(run, commands))


def main(argv=None):
    parser = argparse.ArgumentParser(description=CLI_DESCRIPTION)
    parser.add_argument('--base', default='HEAD', help='Compare this Git ref to the working tree, including new files')
    parser.add_argument('--all', action='store_true', help='Run every fast source suite')
    parser.add_argument('--plan', action='store_true', help='Print selected commands without executing them')
    parser.add_argument('--allow-historical-sql', action='store_true',
                        help='Only for an explicitly authorized SQL exception; CI uses its maintainer label')
    parser.add_argument('--github-output', type=Path, help='Append the client_compat selection for the CI build step')
    parser.add_argument('--jobs', type=int, help='Concurrent commands to run; defaults to the CPU count')
    parser.add_argument('--heavy-jobs', type=int, default=HEAVY_JOBS,
                        help='Concurrent heavy commands (test_kinds, test_coverage, snapshot checks); default '
                             + str(HEAVY_JOBS))
    args = parser.parse_args(argv)
    try:
        paths = changed_paths(args.base)
        selection = select(paths, args.all, reviewed_sources(), conformance_sql_sources(paths, args.base))
        commands = commands_for(selection, args.base, args.all, args.allow_historical_sql)
        result = {'schema': 1, 'scope': 'source checks only; gameplay scenarios and compilation are not executed',
                  'base': args.base, 'changed_files': len(paths), 'selected_suites': selection['checks'],
                  'client_compat': {'selected': selection['client_compat'], 'status': 'not_run',
                                    'reason': 'C++ harness; run separately when relevant or in CI'},
                  'status': 'planned', 'commands': commands}
        reruns = conformance_reruns(paths)
        if reruns:
            result['conformance_reruns'] = reruns
            sys.stderr.write(rerun_text(reruns))
        if args.github_output:
            with args.github_output.open('a', encoding='utf-8') as output:
                output.write('client_compat=' + str(selection['client_compat']).lower() + '\n')
        if not args.plan:
            result['results'] = execute(commands, jobs=args.jobs, heavy_jobs=args.heavy_jobs)
            result['status'] = 'failed' if any(r['status'] == 'failed' for r in result['results']) else 'passed'
        print(json.dumps(result, indent=2))
        return int(result['status'] == 'failed')
    except (OSError, ValueError, KeyError, TypeError, subprocess.CalledProcessError) as error:
        print(f'Source check selection failed: {error}', file=sys.stderr)
        return 1


if __name__ == '__main__':
    sys.exit(main())
