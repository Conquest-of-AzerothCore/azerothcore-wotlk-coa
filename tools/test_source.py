from concurrent.futures import ThreadPoolExecutor
from contextlib import redirect_stdout
import io
import json
import os
from pathlib import Path
import subprocess
import tempfile
import threading
import time
import unittest
from unittest.mock import patch

import check_source


class SourceSelectionTests(unittest.TestCase):
    def test_every_selection_includes_comment_enforcement(self):
        for paths in [[], ['README.md'], ['src/server/coa/AscensionExample.cpp']]:
            commands = check_source.commands_for(check_source.select(paths), 'fixture-base')
            self.assertIn(['tools/check_comments.py', '--base', 'fixture-base'], commands)
        commands = check_source.commands_for(check_source.select([], all_checks=True), 'HEAD', all_checks=True)
        self.assertIn(['tools/check_comments.py', '--base', 'HEAD', '--all'], commands)

    def test_policy_changes_select_the_comment_regressions(self):
        selected = check_source.select(['tools/comment_policy.py'])
        commands = check_source.commands_for(selected, 'HEAD')
        self.assertIn(['tools/test_comments.py'], commands)

    def test_comment_failure_fails_the_combined_command(self):
        output = io.StringIO()
        with patch.object(check_source, 'changed_paths', return_value=['tools/example.py']), \
                patch.object(check_source, 'reviewed_sources', return_value=set()), \
                patch.object(check_source, 'execute', return_value=[
                    {'command': ['tools/check_comments.py'], 'status': 'failed'}]), redirect_stdout(output):
            status = check_source.main([])
        self.assertEqual(status, 1)
        self.assertEqual(json.loads(output.getvalue())['status'], 'failed')

    def test_documentation_does_not_select_gameplay_or_compile_checks(self):
        self.assertEqual(check_source.select(['README.md', 'apps/coa-gameplay-test/README.md']),
                         {'checks': [], 'client_compat': False})

    def test_scenario_changes_select_combined_verification_and_mechanic_links(self):
        result = check_source.select(['apps/coa-gameplay-test/scenarios/primalist-king-mountain.json'])
        self.assertEqual(set(result['checks']), {'gameplay', 'mechanics'})
        self.assertFalse(result['client_compat'])

    def test_world_cache_selects_ownership_cleanup_tests(self):
        result = check_source.select(['apps/coa-gameplay-test/world_cache.py'])
        self.assertIn('gameplay', result['checks'])
        self.assertIn(['apps/coa-gameplay-test/test_world_cache.py'], check_source.SUITES['gameplay']['commands'])

    def test_conformance_dependencies_select_the_conformance_suite(self):
        paths = ['apps/coa-gameplay-test/conformance/compare.py', 'apps/coa-gameplay-test/run.py',
                 'apps/coa-gameplay-test/batch.py', 'apps/coa-gameplay-test/catalog.py',
                 'apps/coa-gameplay-test/verification.py', 'apps/coa-gameplay-test/world_cache.py',
                 'apps/coa-dbc/inspect_dbc.py', 'src/server/coa/AscensionSpellProgressionData.h',
                 'src/server/coa/AscensionCustomClassData.h', 'src/server/coa/AscensionTaughtAbilityData.h',
                 'src/server/shared/SharedDefines.h']
        for path in paths:
            with self.subTest(path=path):
                self.assertIn('conformance', check_source.select([path])['checks'])

    def test_conformance_commands_include_extra_spells(self):
        selection = check_source.select(['apps/coa-gameplay-test/conformance/extra_spells.py'])
        self.assertIn(['apps/coa-gameplay-test/conformance/test_extra_spells.py'],
                      check_source.commands_for(selection, 'HEAD'))

    def test_conformance_selection_checks_every_finished_class_snapshot(self):
        commands = check_source.commands_for(check_source.select(['apps/coa-gameplay-test/conformance/compare.py']),
                                             'HEAD')
        classes = [entry['class_id'] for entry in check_source.finished_classes()]
        self.assertTrue({19, 23} <= set(classes))
        for class_id in classes:
            self.assertIn(['apps/coa-gameplay-test/conformance/snapshots.py', 'check', '--class', str(class_id)],
                          commands)
        self.assertIn(['apps/coa-gameplay-test/conformance/test_snapshots.py'], commands)
        self.assertIn(['apps/coa-gameplay-test/conformance/test_rerun.py'], commands)
        self.assertIn(['apps/coa-gameplay-test/conformance/test_short.py'], commands)
        self.assertIn(['apps/coa-gameplay-test/conformance/test_screen.py'], commands)
        documentation = check_source.commands_for(check_source.select(['README.md']), 'HEAD')
        self.assertFalse(any('snapshots.py' in part for command in documentation for part in command))

    def test_shared_engine_files_print_the_rerun_of_every_finished_class(self):
        self.assertIsNone(check_source.conformance_reruns(['src/server/coa/CoAChatLog.cpp', 'README.md']))
        reruns = check_source.conformance_reruns(['src/server/game/Spells/SpellEffects.cpp', 'README.md'])
        self.assertEqual(reruns['engine_files'], ['src/server/game/Spells/SpellEffects.cpp'])
        self.assertFalse(reruns['enforced'])
        self.assertFalse(reruns['advisory'])
        self.assertEqual(reruns['class_files'], [])
        self.assertEqual(reruns['shared_class_files'], [])
        self.assertEqual(reruns['command'], 'python -B apps/coa-gameplay-test/conformance/conformance.py rerun '
                                            '--short --records <count-of-record map>')
        self.assertTrue({(19, 'all'), (19, 'stack'), (23, 'all')}
                        <= {(entry['class_id'], entry['generation']) for entry in reruns['classes']})
        self.assertNotIn('commands', reruns['classes'][0])
        text = check_source.rerun_text(reruns)
        self.assertIn(reruns['command'], text)
        self.assertIn('strict-necessity triage', text)
        self.assertIn('necromancer (23) all', text)
        self.assertEqual(len(text.splitlines()), 4)

    def test_a_finished_class_file_prints_the_advisory_rerun_of_that_class_only(self):
        path = 'src/server/coa/AscensionTemplarAuras.cpp'
        reruns = check_source.conformance_reruns([path])
        self.assertEqual(reruns['engine_files'], [])
        self.assertEqual(reruns['class_files'], [{'path': path, 'class_id': 19, 'class_name': 'templar'}])
        self.assertTrue(reruns['advisory'])
        self.assertFalse(reruns['enforced'])
        self.assertEqual(reruns['command'], check_source.rerun_invocation([19]))
        self.assertEqual({(entry['class_id'], entry['generation']) for entry in reruns['classes']},
                         {(19, 'all'), (19, 'stack')})
        text = check_source.rerun_text(reruns)
        for expected in ['advisory, not required', '--short', '(templar 19)', reruns['command']]:
            self.assertIn(expected, text)

    def test_class_files_of_two_classes_select_both_in_id_order(self):
        reruns = check_source.conformance_reruns(['src/server/coa/AscensionWitchDoctorAuras.cpp',
                                                  'src/server/coa/AscensionNecromancer.h'])
        self.assertTrue(reruns['command'].endswith(' --class 13 --class 23'))

    def test_a_shared_file_prints_the_triage_rerun_of_every_finished_class(self):
        path = 'src/server/coa/AscensionCompat.cpp'
        reruns = check_source.conformance_reruns([path])
        self.assertEqual(reruns['command'], check_source.rerun_invocation())
        finished = {entry['class_id'] for entry in check_source.finished_classes()}
        self.assertEqual({entry['class_id'] for entry in reruns['classes']}, finished)
        self.assertFalse(reruns['advisory'])
        self.assertEqual(reruns['shared_class_files'], [path])
        text = check_source.rerun_text(reruns)
        self.assertIn('strict-necessity triage', text)
        self.assertNotIn('advisory, not required', text)

    def test_shared_and_class_files_print_both_headers_in_order(self):
        reruns = check_source.conformance_reruns(['src/server/coa/AscensionTemplarAuras.cpp',
                                                  'src/server/coa/AscensionCompat.cpp'])
        lines = check_source.rerun_text(reruns).splitlines()
        self.assertTrue(lines[0].startswith('Shared class files changed:'))
        self.assertTrue(lines[1].startswith('Finished-class files changed:'))
        self.assertEqual(reruns['rule'], check_source.SHARED_CLASS_FILE_RULE)
        self.assertEqual(reruns['command'], check_source.rerun_invocation())
        self.assertFalse(reruns['advisory'])

    def test_an_engine_file_keeps_the_full_rule_over_class_and_shared_files(self):
        reruns = check_source.conformance_reruns(['src/server/game/Entities/Unit/Unit.cpp',
                                                  'src/server/coa/AscensionTemplarAuras.cpp',
                                                  'src/server/coa/AscensionCompat.cpp'])
        self.assertFalse(reruns['advisory'])
        self.assertEqual(reruns['rule'], check_source.ENGINE_FILE_RULE)
        self.assertEqual(reruns['command'], check_source.rerun_invocation())
        lines = check_source.rerun_text(reruns).splitlines()
        self.assertEqual([line.split(' changed:')[0] for line in lines[:3]],
                         ['Shared engine files', 'Shared class files', 'Finished-class files'])

    def test_an_unclassified_coa_source_prints_as_shared(self):
        path = 'src/server/coa/AscensionBrandNew.cpp'
        reruns = check_source.conformance_reruns([path])
        self.assertEqual(reruns['shared_class_files'], [path])
        self.assertEqual(reruns['command'], check_source.rerun_invocation())

    def test_a_nested_coa_source_is_classified_like_any_other(self):
        nested = 'src/server/coa/x/AscensionBrandNew.cpp'
        reruns = check_source.conformance_reruns([nested])
        self.assertEqual(reruns['shared_class_files'], [nested])
        self.assertEqual(reruns['class_files'], [])
        self.assertEqual(reruns['command'], check_source.rerun_invocation())
        no_effect = 'src/server/coa/x/AscensionNoEffect.cpp'
        classes = {'shared': [], 'no_effect': {no_effect: 'reason'}}
        with patch.object(check_source, 'coa_file_classes', return_value=classes):
            self.assertIsNone(check_source.conformance_reruns([no_effect]))

    def test_unfinished_class_and_no_effect_files_print_nothing(self):
        finished = [entry for entry in check_source.finished_classes() if entry['class_id'] != 22]
        with patch.object(check_source, 'finished_classes', return_value=finished):
            self.assertIsNone(check_source.conformance_reruns([
                'src/server/coa/AscensionChronomancerTime.cpp', 'src/server/coa/AscensionAccountInfo.cpp',
                'data/sql/updates/pending_db_world/x.sql']))

    def test_rerun_invocation_names_selected_classes(self):
        command = check_source.rerun_invocation([23, 19])
        self.assertIn('--short --records <count-of-record map>', command)
        self.assertTrue(command.endswith(' --class 23 --class 19'))

    def test_the_rerun_listing_reaches_the_json_result_without_failing_it(self):
        output = io.StringIO()
        errors = io.StringIO()
        with patch.object(check_source, 'changed_paths', return_value=['src/server/game/Entities/Unit/Unit.cpp']), \
                patch.object(check_source, 'reviewed_sources', return_value=set()), \
                patch.object(check_source, 'execute', return_value=[
                    {'command': ['tools/check_comments.py'], 'status': 'passed'}]), redirect_stdout(output), \
                patch('sys.stderr', errors):
            status = check_source.main([])
        self.assertEqual(status, 0)
        result = json.loads(output.getvalue())
        self.assertEqual(result['conformance_reruns']['engine_files'], ['src/server/game/Entities/Unit/Unit.cpp'])
        self.assertIn('Shared engine files changed', errors.getvalue())

    def test_the_advisory_listing_reaches_the_json_result_without_failing_it(self):
        output = io.StringIO()
        errors = io.StringIO()
        with patch.object(check_source, 'changed_paths', return_value=['src/server/coa/AscensionTemplarAuras.cpp']), \
                patch.object(check_source, 'reviewed_sources', return_value=set()), \
                patch.object(check_source, 'execute', return_value=[
                    {'command': ['tools/check_comments.py'], 'status': 'passed'}]), redirect_stdout(output), \
                patch('sys.stderr', errors):
            status = check_source.main([])
        self.assertEqual(status, 0)
        self.assertTrue(json.loads(output.getvalue())['conformance_reruns']['advisory'])
        self.assertIn('Finished-class files changed', errors.getvalue())

    def test_new_or_deleted_module_sources_require_registration_check(self):
        for path in ['src/server/coa/AscensionExample.cpp',
                     'src/server/coa/nested/Example.cpp']:
            self.assertEqual(check_source.select([path])['checks'], ['proc-audit', 'registrations', 'class-files'])

    def test_native_spell_layout_sources_select_dbc_and_mechanic_checks(self):
        for path in ['src/server/shared/DataStores/DBCStructure.h', 'src/server/shared/DataStores/DBCfmt.h']:
            with self.subTest(path=path):
                self.assertTrue({'dbc', 'mechanics'} <= set(check_source.select([path])['checks']))

    def test_reviewed_execution_sources_select_map_integrity_checks(self):
        path = 'src/server/game/Handlers/QuestHandler.cpp'
        result = check_source.select([path], mechanic_sources=[path])
        self.assertEqual(result['checks'], ['mechanics'])

    def test_streamed_conformance_sql_sources_select_the_conformance_suite(self):
        streamed_sql = 'data/sql/updates/pending_db_world/rev_20261218_01_tooltip.sql'
        other_sql = 'data/sql/updates/pending_db_world/rev_20261201_00_other.sql'
        self.assertIn('conformance', check_source.select([streamed_sql], conformance_sources=[streamed_sql])['checks'])
        self.assertNotIn('conformance', check_source.select([other_sql])['checks'])

    def test_conformance_sql_sources_detects_streamed_and_custom_attr_tables_only(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            pending = root / 'data/sql/updates/pending_db_world'
            released = root / 'data/sql/updates/db_world'
            pending.mkdir(parents=True)
            released.mkdir(parents=True)
            desc_sql = 'data/sql/updates/pending_db_world/rev_desc.sql'
            attr_sql = 'data/sql/updates/db_world/2026_12_01_attr.sql'
            other_sql = 'data/sql/updates/pending_db_world/rev_other.sql'
            missing_sql = 'data/sql/updates/pending_db_world/rev_missing.sql'
            (root / desc_sql).write_text("INSERT INTO `coa_client_spell_description` VALUES (1, 'a', NULL);\n",
                                          encoding='utf-8')
            (root / attr_sql).write_text('DELETE FROM spell_custom_attr WHERE entry = 1;\n', encoding='utf-8')
            (root / other_sql).write_text('DELETE FROM creature_template WHERE entry = 1;\n', encoding='utf-8')
            with patch.object(check_source.subprocess, 'run',
                              return_value=subprocess.CompletedProcess([], 128, '', '')):
                found = check_source.conformance_sql_sources([desc_sql, attr_sql, other_sql, missing_sql],
                                                             base='HEAD', root=root)
            self.assertEqual(found, {desc_sql, attr_sql})

    def test_conformance_sql_sources_scans_base_when_modified_file_drops_tracked_table(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            pending = root / 'data/sql/updates/pending_db_world'
            pending.mkdir(parents=True)
            dropped_sql = 'data/sql/updates/pending_db_world/rev_dropped.sql'
            unrelated_sql = 'data/sql/updates/pending_db_world/rev_unrelated.sql'
            (root / dropped_sql).write_text('DELETE FROM creature_template WHERE entry = 1;\n', encoding='utf-8')
            (root / unrelated_sql).write_text('DELETE FROM creature_template WHERE entry = 2;\n', encoding='utf-8')

            def fake_git_show(command, **_kwargs):
                if command == ['git', 'show', f'HEAD:{dropped_sql}']:
                    return subprocess.CompletedProcess(
                        command, 0, "INSERT INTO `coa_client_spell_description` VALUES (1, 'a', NULL);\n", '')
                return subprocess.CompletedProcess(command, 0, 'DELETE FROM creature_template WHERE entry = 2;\n', '')

            with patch.object(check_source.subprocess, 'run', side_effect=fake_git_show):
                found = check_source.conformance_sql_sources([dropped_sql, unrelated_sql], base='HEAD', root=root)
            self.assertEqual(found, {dropped_sql})

    def test_class_buff_audit_changes_run_its_tests(self):
        for path in ['tools/coa_class_buffs.py', 'tools/test_coa_class_buffs.py',
                     'data/sql/updates/pending_db_world/rev_20261201_00_later.sql']:
            with self.subTest(path=path):
                self.assertIn('class-buffs', check_source.select([path])['checks'])
        self.assertEqual(check_source.SUITES['class-buffs']['commands'], [['tools/test_coa_class_buffs.py']])

    def test_proc_audit_changes_select_proc_audit_suite(self):
        for path in ['tools/coa_proc_audit.py', 'tools/test_coa_proc_audit.py',
                     'apps/coa-dbc/client_dbc.py', 'apps/coa-gameplay-test/conformance/streamed.py',
                     'src/server/coa/AscensionAreaPoolCap.h',
                     'src/server/coa/AscensionFoo.h',
                     'src/server/coa/AscensionWorldforgedItemProcs.cpp',
                     'src/server/coa/AscensionStarcallerEvents.cpp',
                     'src/server/coa/AscensionPvpPower.cpp',
                     'src/server/coa/AscensionTemplarContracts.cpp',
                     'data/sql/base/db_world/spell_proc.sql',
                     'data/sql/base/db_world/spell_script_names.sql',
                     'data/sql/base/db_world/spell_ranks.sql',
                     'data/sql/updates/db_world/2026_01_01_00_world.sql',
                     'data/sql/updates/pending_db_world/rev_20261201_00_later.sql']:
            with self.subTest(path=path):
                self.assertIn('proc-audit', check_source.select([path])['checks'])
        self.assertEqual(
            check_source.SUITES['proc-audit']['commands'],
            [['tools/test_coa_proc_audit.py'], ['tools/coa_proc_audit.py', '--no-dbc', '--check']],
        )

    def test_test_selection_changes_run_all_fast_suites(self):
        for path in check_source.CONTROL_FILES:
            result = check_source.select([path])
            self.assertEqual(result['checks'], list(check_source.SUITES))
            self.assertTrue(result['client_compat'])

    def test_client_harness_changes_are_selected_but_never_run_by_the_source_command(self):
        result = check_source.select(['src/server/shared/DataStores/DBCStore.cpp'])
        self.assertTrue(result['client_compat'])
        self.assertEqual(result['checks'], [])
        self.assertFalse(any('client_compat/run.py' in ' '.join(command)
                             for suite in check_source.SUITES.values() for command in suite['commands']))

    def test_failed_and_timed_out_checks_cannot_report_passed(self):
        outcomes = [subprocess.CompletedProcess([], 1, '', 'failed assertion'),
                    subprocess.TimeoutExpired('checker', 120), OSError('cannot execute')]
        for outcome in outcomes:
            with self.subTest(outcome=outcome):
                kwargs = {'side_effect': outcome} if isinstance(outcome, Exception) else {'return_value': outcome}
                with patch.object(check_source.subprocess, 'run', **kwargs):
                    result = check_source.execute([['test.py']])
                self.assertEqual(result[0]['status'], 'failed')

    def test_checks_keep_assertions_enabled_and_continue_after_failure(self):
        with patch.dict('os.environ', {'PYTHONOPTIMIZE': '1'}), \
                patch.object(check_source.subprocess, 'run', side_effect=[
                    subprocess.CompletedProcess([], 1, '', 'first failed'),
                    subprocess.CompletedProcess([], 0, 'second passed', '')]) as execute:
            result = check_source.execute([['one.py'], ['two.py']], jobs=1)
        self.assertEqual([entry['status'] for entry in result], ['failed', 'passed'])
        self.assertNotIn('PYTHONOPTIMIZE', execute.call_args.kwargs['env'])

    def test_commands_run_concurrently_up_to_the_job_limit(self):
        barrier = threading.Barrier(2, timeout=5)

        def run(command, **_kwargs):
            barrier.wait()
            return subprocess.CompletedProcess(command, 0, 'ok', '')

        with patch.object(check_source.subprocess, 'run', side_effect=run):
            result = check_source.execute([['one.py'], ['two.py']], jobs=2)
        self.assertEqual([entry['status'] for entry in result], ['passed', 'passed'])

    def test_jobs_defaults_to_the_cpu_count_but_never_exceeds_the_command_count(self):
        with patch.object(check_source.os, 'cpu_count', return_value=8), \
                patch.object(check_source, 'ThreadPoolExecutor', wraps=ThreadPoolExecutor) as pool, \
                patch.object(check_source.subprocess, 'run',
                            return_value=subprocess.CompletedProcess([], 0, '', '')):
            check_source.execute([['one.py'], ['two.py']])
        pool.assert_called_once_with(max_workers=2)

    def test_results_keep_command_order_regardless_of_finish_order(self):
        delays = {'slow.py': 0.05, 'fast.py': 0.0}

        def run(command, **_kwargs):
            time.sleep(delays[command[-1]])
            return subprocess.CompletedProcess(command, 0, command[-1], '')

        with patch.object(check_source.subprocess, 'run', side_effect=run):
            result = check_source.execute([['slow.py'], ['fast.py']], jobs=2)
        self.assertEqual([entry['command'][-1] for entry in result], ['slow.py', 'fast.py'])

    def test_heavy_commands_get_the_longer_timeout_and_the_others_keep_the_default(self):
        heavy = [check_source.CONFORMANCE + 'test_kinds.py'], [check_source.CONFORMANCE + 'test_coverage.py'], \
            [check_source.CONFORMANCE + 'snapshots.py', 'check', '--class', '14']
        light = [['tools/test_source.py'], [check_source.CONFORMANCE + 'test_behaviours.py']]
        with patch.object(check_source.subprocess, 'run',
                          return_value=subprocess.CompletedProcess([], 0, '', '')) as run:
            check_source.execute([*heavy, *light], jobs=1)
        timeouts = [call.kwargs['timeout'] for call in run.call_args_list]
        self.assertEqual(timeouts, [600, 600, 600, 300, 300])

    def test_every_snapshot_check_command_is_heavy(self):
        commands = check_source.snapshot_commands()
        self.assertTrue(commands)
        self.assertTrue(all(check_source.is_heavy(command) for command in commands))

    def test_heavy_commands_run_up_to_the_heavy_limit_while_light_ones_keep_running(self):
        lock = threading.Lock()
        state = {'heavy': 0, 'peak': 0}

        def run(command, **_kwargs):
            if command[2].endswith('test_kinds.py'):
                with lock:
                    state['heavy'] += 1
                    state['peak'] = max(state['peak'], state['heavy'])
                time.sleep(0.05)
                with lock:
                    state['heavy'] -= 1
            return subprocess.CompletedProcess(command, 0, '', '')

        heavy = [[check_source.CONFORMANCE + 'test_kinds.py'] for _ in range(6)]
        with patch.object(check_source.subprocess, 'run', side_effect=run):
            result = check_source.execute([*heavy, ['light.py']], jobs=7, heavy_jobs=2)
        self.assertEqual(state['peak'], 2)
        self.assertEqual([entry['status'] for entry in result], ['passed'] * 7)

    def test_heavy_limit_defaults_and_is_a_command_line_option(self):
        self.assertEqual(check_source.HEAVY_JOBS, 6)
        with patch.object(check_source, 'changed_paths', return_value=[]), \
                patch.object(check_source, 'reviewed_sources', return_value=set()), \
                patch.object(check_source, 'execute', return_value=[]) as execute, \
                redirect_stdout(io.StringIO()):
            check_source.main([])
            check_source.main(['--heavy-jobs', '3'])
        self.assertEqual([call.kwargs['heavy_jobs'] for call in execute.call_args_list], [6, 3])


if __name__ == '__main__':
    unittest.main()
