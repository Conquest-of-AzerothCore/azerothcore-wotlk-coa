from concurrent.futures import Future
import contextlib
import functools
import hashlib
import io
import json
from pathlib import Path
import shutil
import tempfile
import threading
import unittest
from unittest import mock

import conformance
from compare import VERDICTS_FILE, Verdict, write_verdicts
from diff import IMPACT_FILE
import rerun as rerun_module
from rerun import (CLEAN, ERROR, INCOMPLETE, INTERRUPTED, NO_RECORD, PHASES, RERUN_EXITS, RERUN_FILE, REVIEW,
                   SCENARIO_LIST, SHORT_MARKER, RerunOptions, default_tool_jobs, load_records, rerun, rerun_entries)
from screen import SCREEN_FILE
from short import SHORT_KEY
from snapshots import FINISHED_CLASSES

REPOSITORY = Path(__file__).resolve().parents[3]
BUILD = 'b' * 64
LEVEL = 60
LABEL = '1001 effect_value e0 #0'
REPORT_SECONDS = 700.0
BUILD_SECONDS = 50.0
GAMEPLAY_SECONDS = 600.0
MACHINE = {'start': {'load_average': [1.5, 2.0, 2.5], 'worldservers': 0, 'cpus': 32},
           'end': {'load_average': [3.0, 2.5, 2.0], 'worldservers': 1, 'cpus': 32}}
GAMEPLAY = {'jobs': 2, 'lanes': 2, 'clock': 'simulated', 'binary_sha256': BUILD,
            'counts': {'passed': 6, 'failed': 0, 'not_run': 0}}
PINNED = [[0, 1, 4, 5], [2, 3, 6, 7]]
SELECTED = ('templar-all', 'templar-stack', 'necromancer-all')
ALL_NAMES = [entry.name for entry in rerun_entries()]
GENERATE, COMPARE = 'conformance.py generate', 'conformance.py compare'
WAIT_SECONDS = 10
OVERLAP_SECONDS = 0.2
RECORD_KEYS = {entry.name: entry.record_key for entry in rerun_entries()}
RATE_LABEL = '2002 behaviour_hit_ratio crit_rate'
RATE_CHECK = 'behaviour_hit_ratio'
CONFIRM_BUILD = 'c' * 64


def argument(command, flag):
    return command[command.index(flag) + 1]


def scenario_key(name, number=0, shared=False):
    class_name = name.rsplit('-', 1)[0]
    position = 0 if shared else ALL_NAMES.index(name)
    return f'conformance-{class_name}-value-{1000 + 10 * position + number}'


def verdict(key, status='ok'):
    return Verdict(LABEL, status, 50.0, 50.0, 49.5, 50.5, 'read flat', scenario=key, spell_id=1001, rank_id=1001,
                   check='effect_value')


def rate_keys(name, parts):
    return [scenario_key(name, 10 + part) for part in range(parts)]


def rate_verdict(keys, status='ok'):
    return Verdict(RATE_LABEL, status, 20.0, 20.0, 19.0, 21.0, 'read pooled', scenario=' + '.join(keys),
                   spell_id=2002, rank_id=2002, check=RATE_CHECK, detail={'bonus': {'measured': 20.0, 'half': 1.0}})


def scenario_file(out: Path, key: str, expectations: list) -> dict:
    path = out / 'scenarios' / f'{key}.json'
    path.write_text(json.dumps({'name': key, 'generation': out.name}) + '\n', encoding='utf-8')
    return {'key': key, 'file': f'scenarios/{key}.json', 'sha256': hashlib.sha256(path.read_bytes()).hexdigest(),
            'expectations': expectations}


class FakeRunner:
    def __init__(self, root: Path, gameplay_stage: dict | None = None, failing: str | None = None,
                 verify_line: bool = True):
        self.root, self.failing, self.verify_line = root, failing, verify_line
        self.gameplay_stage = gameplay_stage or {'status': 'unavailable', 'seconds': GAMEPLAY_SECONDS,
                                                 'summary': {'returncode': 3, 'failed_cases': []}}
        self.verify, self.verify_exit = 'INCOMPLETE', 3
        self.statuses = {}
        self.missing = set()
        self.rate = {}
        self.rate_statuses = {}
        self.short_missing = set()
        self.confirm_build = BUILD
        self.confirm_stage = None
        self.confirm_compare_exit = 0
        self.shared_keys = False
        self.interrupt = None
        self.commands = []

    def kind(self, command):
        if '--stages' in command:
            return 'verify'
        return f'{Path(command[2]).name} {command[3]}'

    def __call__(self, command, cwd, log):
        command = [str(part) for part in command]
        self.commands.append(command)
        log.parent.mkdir(parents=True, exist_ok=True)
        kind = self.kind(command)
        if kind == self.interrupt:
            raise KeyboardInterrupt
        if kind == self.failing:
            return 1
        if kind == 'conformance.py generate':
            self.generate(int(argument(command, '--class')), Path(argument(command, '--out')))
        elif kind == 'verify':
            return self.verify_run(command, log)
        elif kind == 'conformance.py compare':
            return self.compare(command)
        return 0

    def generate(self, class_id: int, out: Path):
        (out / 'scenarios').mkdir(parents=True)
        scenarios = [scenario_file(out, scenario_key(out.name, number, self.shared_keys),
                                   [{'label': LABEL, 'check': 'effect_value'}]) for number in (0, 1)]
        parts = self.rate.get(out.name, 0)
        model = {'kind': 'hit_ratio', 'rate': 'critical', 'trials': 1000, 'parts': parts, 'minimum_hits': 1,
                 'expected_delta': 20.0}
        scenarios += [scenario_file(out, key, [{'label': RATE_LABEL, 'check': RATE_CHECK, 'model': model}])
                      for key in rate_keys(out.name, parts)]
        manifest = {'schema': 1, 'class_id': class_id, 'class_name': FINISHED_CLASSES[class_id], 'level': LEVEL,
                    'scenarios': scenarios}
        (out / 'manifest.json').write_text(json.dumps(manifest), encoding='utf-8')

    def verify_run(self, command, log):
        output = Path(argument(command, '--output'))
        listed = Path(command[-1][1:]).read_text(encoding='utf-8').splitlines()
        confirming = 'confirm' in output.parts
        for file in map(Path, listed[1:]):
            if file.stem in self.missing or (file.stem in self.short_missing and not confirming):
                continue
            directory = output / 'gameplay' / 'exploratory' / file.stem
            directory.mkdir(parents=True)
            (directory / 'result.json').write_text(json.dumps({'status': 'passed', 'steps': []}), encoding='utf-8')
            (directory / 'summary.json').write_text(
                json.dumps({'scenario_sha256': hashlib.sha256(file.read_bytes()).hexdigest(),
                            'binary_sha256': BUILD}), encoding='utf-8')
        (output / 'gameplay').mkdir(parents=True, exist_ok=True)
        spread = '--gameplay-cpu-spread' in command
        played = {**GAMEPLAY, 'binary_sha256': self.confirm_build if confirming else BUILD,
                  'simulation': {'cpu_spread': spread},
                  'servers': [{'slot': slot, 'cpu_affinity': cpus if spread else None}
                              for slot, cpus in enumerate(PINNED)]}
        (output / 'gameplay' / 'gameplay.json').write_text(json.dumps(played), encoding='utf-8')
        report = output / 'report.json'
        stage = (self.confirm_stage if confirming else None) or self.gameplay_stage
        report.write_text(json.dumps({'seconds': REPORT_SECONDS, 'machine': MACHINE,
                                      'stages': {'build': {'status': 'passed', 'seconds': BUILD_SECONDS},
                                                 'gameplay': stage}}), encoding='utf-8')
        if self.verify_line:
            log.write_text(f'VERIFY ALL: {self.verify} {report}\n', encoding='utf-8')
        return self.verify_exit

    def compare(self, command):
        manifest_path = Path(argument(command, '--manifest'))
        confirming = 'confirm' in manifest_path.parts
        if confirming and self.confirm_compare_exit:
            return self.confirm_compare_exit
        manifest = json.loads(manifest_path.read_text(encoding='utf-8'))
        out = Path(argument(command, '--out'))
        out.mkdir(parents=True, exist_ok=True)
        name = manifest_path.parent.name
        verdicts = [verdict(manifest['scenarios'][0]['key'], self.statuses.get(name, 'ok'))]
        keys = [scenario['key'] for scenario in manifest['scenarios']
                if any(expectation['label'] == RATE_LABEL for expectation in scenario['expectations'])]
        status = self.rate_statuses.get((name, 'confirm' if confirming else 'short'), 'ok')
        if keys and status is not None:
            verdicts += [rate_verdict(keys, each) for each in (status if isinstance(status, tuple) else (status,))]
        write_verdicts(manifest, manifest_path, Path(argument(command, '--results')), verdicts, out)
        return 0

    def of_kind(self, kind):
        return [command for command in self.commands if self.kind(command) == kind]


class FakeClock:
    def __init__(self):
        self.now = 0.0
        self.lock = threading.Lock()

    def __call__(self):
        with self.lock:
            self.now += 10.0
            return self.now


class StillClock:
    def __init__(self):
        self.now = 0.0

    def __call__(self):
        return self.now


class GatedRunner(FakeRunner):
    def __init__(self, root: Path, gate=None):
        super().__init__(root)
        self.gate = gate or (lambda kind, name: None)
        self.failing_units = set()
        self.lock = threading.Lock()
        self.active = self.peak = 0
        self.entered, self.finished = [], []
        self.done = {(kind, name): threading.Event() for kind in (GENERATE, COMPARE) for name in ALL_NAMES}

    def __call__(self, command, cwd, log):
        kind, name = self.kind([str(part) for part in command]), Path(log).stem.split('-', 1)[-1]
        with self.lock:
            self.active += 1
            self.peak = max(self.peak, self.active)
            self.entered.append((kind, name))
        try:
            self.gate(kind, name)
            if (kind, name) in self.failing_units:
                return 1
            return super().__call__(command, cwd, log)
        finally:
            with self.lock:
                self.active -= 1
                self.finished.append((kind, name))
            if (kind, name) in self.done:
                self.done[(kind, name)].set()

    def names(self, kind, units):
        return [name for unit_kind, name in units if unit_kind == kind]


class RerunCase(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.root = Path(self.directory.name)
        self.out = self.root / 'out'
        self.runner = FakeRunner(self.root)

    def tearDown(self):
        self.directory.cleanup()

    def options(self, class_ids=(19, 23), **fields):
        values = {'out': self.out, 'worktree': REPOSITORY, 'class_ids': tuple(class_ids)}
        values.update(fields)
        return RerunOptions(**values)

    def run_rerun(self, class_ids=(19, 23), **fields):
        return rerun(self.options(class_ids, **fields), runner=self.runner)

    def record(self, name, status='ok', class_id=None, rate=None):
        class_id = class_id or next(entry.class_id for entry in rerun_entries() if entry.name == name)
        directory = self.root / 'records' / name
        directory.mkdir(parents=True, exist_ok=True)
        manifest = {'class_id': class_id, 'class_name': FINISHED_CLASSES[class_id], 'level': LEVEL}
        verdicts = [verdict(scenario_key(name), status)]
        if rate is not None:
            verdicts.append(rate_verdict(rate_keys(name, self.runner.rate.get(name, 0)), rate))
        write_verdicts(manifest, self.root / 'record-manifest.json', self.root, verdicts, directory)
        return directory

    def records(self, names=SELECTED):
        return {RECORD_KEYS[name]: self.record(name) for name in names}

    def records_file(self, names=SELECTED):
        path = self.root / 'records.json'
        mapping = {key: str(directory.relative_to(self.root)) for key, directory in self.records(names).items()}
        path.write_text(json.dumps(mapping), encoding='utf-8')
        return path

    def command(self, *argv):
        stream = io.StringIO()
        with mock.patch.object(rerun_module, 'rerun', functools.partial(rerun, runner=self.runner)), \
                contextlib.redirect_stdout(stream):
            code = conformance.main(['rerun', *argv, '--out', str(self.out)])
        return code, stream.getvalue()

    def written(self, out=None):
        return json.loads(((out or self.out) / RERUN_FILE).read_text(encoding='utf-8'))

    def entries(self, document):
        return {f"{entry['class_name']}-{entry['generation']}": entry for entry in document['entries']}


class SelectionTest(RerunCase):
    def test_one_verify_run_takes_every_generated_scenario_of_every_selected_class(self):
        self.assertEqual([entry.name for entry in rerun_entries((19, 23))], list(SELECTED))
        self.run_rerun()
        verify = self.runner.of_kind('verify')
        self.assertEqual(len(verify), 1)
        command = verify[0]
        self.assertEqual(argument(command, '--stages'), 'build,gameplay')
        self.assertEqual(argument(command, '--gameplay-jobs'), '2')
        self.assertEqual(command.count('--gameplay-cpu-spread'), 1)
        self.assertEqual(command[-1], f'@{self.out / SCENARIO_LIST}')
        expected = [str(self.out / 'generated' / name / 'scenarios' / f'{scenario_key(name, number)}.json')
                    for name in SELECTED for number in (0, 1)]
        self.assertEqual((self.out / SCENARIO_LIST).read_text(encoding='utf-8').splitlines(),
                         ['--scenario', *expected])
        self.assertTrue(all(Path(path).is_absolute() for path in expected))
        compares = self.runner.of_kind('conformance.py compare')
        self.assertEqual(len(compares), 3)
        self.assertEqual([argument(command, '--build') for command in compares], [BUILD] * 3)

    def test_unfinished_classes_are_refused_and_repeats_dropped(self):
        with self.assertRaises(ValueError) as caught:
            rerun_entries((99,))
        self.assertIn(', '.join(map(str, sorted(FINISHED_CLASSES))), str(caught.exception))
        self.assertEqual([entry.name for entry in rerun_entries((23, 23))], ['necromancer-all'])

    def test_the_output_directory_must_be_new_or_empty(self):
        self.out.mkdir()
        (self.out / 'left.txt').write_text('x', encoding='utf-8')
        with self.assertRaisesRegex(ValueError, 'not a new or empty directory'):
            self.run_rerun()
        self.assertEqual(self.runner.commands, [])
        empty = self.root / 'empty'
        empty.mkdir()
        self.assertEqual(self.run_rerun(out=empty)['status'], REVIEW)
        with self.assertRaisesRegex(ValueError, 'not a new or empty directory'):
            self.run_rerun(out=self.out / 'left.txt')

    def test_command_line_reaches_rerun(self):
        records = self.root / 'records.json'
        records.write_text('{}', encoding='utf-8')
        document = {'status': CLEAN, 'reason': None, 'entries': [], 'seconds': 0.0, 'cases': 0,
                    'minutes_per_1000_cases': None}
        with mock.patch.object(rerun_module, 'rerun', return_value=document) as patched, \
                contextlib.redirect_stdout(io.StringIO()):
            code = conformance.main(['rerun', '--class', '23', '--records', str(records), '--gameplay-jobs', '4',
                                     '--out', str(self.out)])
        self.assertEqual(code, 0)
        self.assertEqual(RERUN_EXITS, {'clean': 0, 'review': 1, 'failed': 2})
        options = patched.call_args.args[0]
        self.assertIsInstance(options, RerunOptions)
        self.assertEqual((options.class_ids, options.gameplay_jobs, options.out), ((23,), 4, self.out))
        self.assertEqual((options.worktree, dict(options.records)), (REPOSITORY, {}))


class JudgementTest(RerunCase):
    def test_unchanged_verdicts_against_the_record_are_clean(self):
        code, printed = self.command('--class', '19', '--class', '23', '--records', str(self.records_file()))
        self.assertEqual(code, 0)
        document = self.written()
        self.assertEqual(document['status'], CLEAN)
        self.assertEqual({name: entry['state'] for name, entry in self.entries(document).items()},
                         dict.fromkeys(SELECTED, CLEAN))
        for name in SELECTED:
            self.assertTrue((self.out / 'compare' / name / IMPACT_FILE).is_file())
        self.assertIn('templar-all: clean (2 scenarios, 0 unintended, 0 missing)', printed)
        self.assertIn(f'RERUN: CLEAN {self.out / RERUN_FILE}', printed)

    def test_an_unintended_status_change_needs_review(self):
        self.runner.statuses['necromancer-all'] = 'alert'
        code, printed = self.command('--class', '19', '--class', '23', '--records', str(self.records_file()))
        self.assertEqual(code, 1)
        document = self.written()
        self.assertEqual(document['status'], REVIEW)
        entries = self.entries(document)
        self.assertEqual(entries['necromancer-all']['state'], REVIEW)
        self.assertEqual(entries['necromancer-all']['diff']['unintended'], 1)
        self.assertEqual(entries['necromancer-all']['verdicts'], {'alert': 1})
        self.assertEqual(entries['templar-all']['state'], CLEAN)
        self.assertIn('necromancer-all: review (2 scenarios, 1 unintended, 0 missing)', printed)

    def test_a_generation_without_a_record_ends_no_record(self):
        document = self.run_rerun(records=self.records(('templar-all', 'templar-stack')))
        entries = self.entries(document)
        self.assertEqual(entries['necromancer-all']['state'], NO_RECORD)
        self.assertIsNone(entries['necromancer-all']['record'])
        self.assertIsNone(entries['necromancer-all']['diff'])
        self.assertFalse((self.out / 'compare' / 'necromancer-all' / IMPACT_FILE).exists())
        self.assertEqual(entries['templar-all']['state'], CLEAN)
        self.assertEqual(document['status'], REVIEW)

    def test_failed_or_missing_cases_make_the_generation_incomplete(self):
        self.runner.gameplay_stage = {'status': 'failed', 'seconds': GAMEPLAY_SECONDS,
                                      'summary': {'returncode': 1, 'failed_cases': [scenario_key('necromancer-all')]}}
        self.runner.verify, self.runner.verify_exit = 'FAILED', 1
        document = self.run_rerun(records=self.records())
        self.assertEqual(len(self.runner.of_kind('conformance.py compare')), 3)
        entries = self.entries(document)
        self.assertEqual((entries['necromancer-all']['state'], entries['necromancer-all']['failed_cases']),
                         (INCOMPLETE, 1))
        self.assertEqual(entries['templar-all']['state'], CLEAN)
        self.assertEqual(document['verify']['exit'], 1)
        self.assertEqual(document['status'], REVIEW)
        self.runner = FakeRunner(self.root)
        self.runner.missing.add(scenario_key('templar-all', 1))
        document = self.run_rerun(out=self.root / 'second', records=self.records())
        entries = self.entries(document)
        self.assertEqual((entries['templar-all']['state'], entries['templar-all']['missing']), (INCOMPLETE, 1))
        self.assertEqual(entries['templar-stack']['state'], CLEAN)

    def test_batch_failures_without_failed_cases_make_an_otherwise_clean_run_incomplete(self):
        cases = [('INCOMPLETE', 3, 'unavailable', [], CLEAN), ('PASSED', 0, 'passed', [], CLEAN),
                 ('FAILED', 1, 'failed', ['slot-0 stopped after 3 consecutive worldserver failures'], INCOMPLETE)]
        for index, (verify, code, stage, failures, state) in enumerate(cases):
            with self.subTest(verify=verify, failures=failures):
                self.runner = FakeRunner(self.root, gameplay_stage={
                    'status': stage, 'seconds': GAMEPLAY_SECONDS,
                    'summary': {'returncode': code, 'failed_cases': [], 'batch_failures': failures}})
                self.runner.verify, self.runner.verify_exit = verify, code
                document = self.run_rerun((23,), out=self.root / str(index), records=self.records())
                entry = self.entries(document)[NECRO]
                self.assertEqual((entry['state'], entry['failed_cases']), (state, 0))
                if failures:
                    self.assertEqual(document['status'], REVIEW)
                    self.assertIn(f'gameplay batch failures: {failures[0]}', document['reason'])
                else:
                    self.assertEqual((document['status'], document['reason']), (CLEAN, None))

    def test_a_broken_record_is_an_error_for_that_generation_only(self):
        records = self.records()
        records['templar/all'] = self.record('templar-all', class_id=23)
        document = self.run_rerun(records=records)
        entries = self.entries(document)
        self.assertEqual(entries['templar-all']['state'], ERROR)
        self.assertEqual(entries['templar-all']['reason'], 'class 23 before, class 19 after')
        self.assertEqual((entries['templar-stack']['state'], entries['necromancer-all']['state']), (CLEAN, CLEAN))
        self.assertEqual(document['status'], 'failed')
        self.assertEqual(self.written()['status'], 'failed')

    def test_records_name_only_finished_generations_with_verdicts(self):
        with self.assertRaisesRegex(ValueError, 'unknown/all'):
            self.run_rerun(records={'unknown/all': self.record('templar-all')})
        bare = self.root / 'bare'
        bare.mkdir()
        with self.assertRaisesRegex(ValueError, 'verdicts.json'):
            self.run_rerun(records={'templar/all': bare})
        self.assertEqual(self.runner.commands, [])
        self.assertFalse(self.out.exists())
        folder = self.root / 'maps'
        folder.mkdir()
        path = folder / 'records.json'
        path.write_text(json.dumps({'templar/all': '../records/templar-all'}), encoding='utf-8')
        loaded = load_records(path)
        self.assertEqual(loaded['templar/all'].resolve(), self.record('templar-all').resolve())
        document = self.run_rerun((19,), records=loaded)
        self.assertEqual(self.entries(document)['templar-all']['state'], CLEAN)


class StopTest(RerunCase):
    def test_a_failed_generation_stops_before_any_verify_run(self):
        self.runner.failing = 'conformance.py generate'
        document = self.run_rerun()
        self.assertEqual(self.runner.of_kind('verify'), [])
        self.assertEqual(document['status'], 'failed')
        self.assertIn('templar-all', document['reason'])
        self.assertEqual(self.written()['status'], 'failed')

    def test_a_verify_run_without_a_gameplay_result_stops_before_compare(self):
        self.runner.verify_line = False
        document = self.run_rerun()
        self.assertEqual(self.runner.of_kind('conformance.py compare'), [])
        self.assertEqual((document['status'], self.written()['status']), ('failed', 'failed'))
        self.assertIn('VERIFY ALL', document['reason'])
        self.runner = FakeRunner(self.root, gameplay_stage={'status': 'blocked', 'summary': {}})
        second = self.root / 'second'
        document = self.run_rerun(out=second)
        self.assertEqual(self.runner.of_kind('conformance.py compare'), [])
        self.assertEqual((document['status'], self.written(second)['status']), ('failed', 'failed'))
        self.assertIn('blocked', document['reason'])

    def test_duplicate_scenario_keys_stop_before_the_run(self):
        self.runner.shared_keys = True
        key = scenario_key('templar-all', 0, shared=True)
        with self.assertRaisesRegex(ValueError, key):
            self.run_rerun((19,))
        self.assertEqual(self.runner.of_kind('verify'), [])
        self.assertEqual(self.written()['status'], 'failed')
        self.assertIn(key, self.written()['reason'])

    def test_an_interrupt_still_writes_rerun_json(self):
        self.runner.interrupt = 'verify'
        with self.assertRaises(KeyboardInterrupt):
            self.run_rerun()
        self.assertEqual((self.written()['status'], self.written()['reason']), ('failed', INTERRUPTED))


class RecordTest(RerunCase):
    def test_rerun_json_records_wall_time_phases_and_machine_load(self):
        document = rerun(self.options((19, 23), records=self.records()), runner=self.runner, clock=FakeClock())
        self.assertEqual(document, self.written())
        phases = document['phases']
        self.assertEqual(tuple(phases), PHASES)
        self.assertEqual(set(phases), {'generate', 'verify', 'build', 'gameplay', 'verify_overhead', 'compare',
                                       'diff'})
        self.assertEqual((phases['build'], phases['gameplay']), (BUILD_SECONDS, GAMEPLAY_SECONDS))
        self.assertEqual(phases['verify_overhead'], round(phases['verify'] - REPORT_SECONDS, 3))
        self.assertTrue(all(isinstance(value, float) for value in phases.values()))
        self.assertEqual(document['cases'], 6)
        self.assertEqual(document['minutes_per_1000_cases'], round(600 / 60 / 6 * 1000, 2))
        self.assertEqual(document['machine'], MACHINE)
        self.assertEqual(document['gameplay'], {**GAMEPLAY, 'cpu_spread': True, 'cpu_affinity': PINNED})
        self.assertEqual(document['finished_classes'], len(FINISHED_CLASSES))
        self.assertEqual(document['selected'], list(SELECTED))
        self.assertIsInstance(document['head'], str)
        self.assertGreater(document['seconds'], 0)
        self.assertEqual(document['schema'], 1)
        self.assertEqual(document['verify']['status'], 'INCOMPLETE')
        for entry in document['entries']:
            self.assertGreater(entry['compare_seconds'], 0)
            self.assertEqual(entry['diff'], {'changes': 0, 'listed': 0, 'unintended': 0, 'significant': 0,
                                             'added': 0, 'removed': 0})


class ToolJobsTest(RerunCase):
    def test_a_unit_skipped_before_a_later_stopping_one_does_not_end_the_collection(self):
        pending = []

        class Pool:
            def __init__(self, max_workers):
                pass

            def __enter__(self):
                return self

            def __exit__(self, *details):
                return False

            def submit(self, function, *args):
                future = Future()
                pending.append((future, functools.partial(function, *args)))
                return future

        def last_first(futures):
            for future, call in reversed(pending):
                future.set_result(call())

        with mock.patch.object(rerun_module, 'ThreadPoolExecutor', Pool), \
                mock.patch.object(rerun_module, 'wait', last_first):
            results = rerun_module.concurrently([lambda: 0, lambda: 7], 2, stops=lambda code: code != 0)
        self.assertEqual(results, [None, 7])

    def test_one_tool_job_runs_every_generate_and_compare_one_after_the_other(self):
        second_entered = {kind: threading.Event() for kind in (GENERATE, COMPARE)}

        def gate(kind, name):
            if kind not in second_entered:
                return
            if name == SELECTED[0]:
                second_entered[kind].wait(OVERLAP_SECONDS)
            else:
                second_entered[kind].set()
        self.runner = GatedRunner(self.root, gate)
        document = self.run_rerun(records=self.records(), tool_jobs=1)
        self.assertEqual(document['status'], CLEAN)
        self.assertEqual(self.runner.peak, 1)
        self.assertEqual(self.runner.entered, [*((GENERATE, name) for name in SELECTED), ('verify', 'verify'),
                                               *((COMPARE, name) for name in SELECTED)])
        self.assertEqual(self.runner.entered, self.runner.finished)

    def test_more_tool_jobs_enter_the_runner_together_and_phases_are_wall_time(self):
        clock = StillClock()

        def advance():
            clock.now += 10.0
        barriers = {kind: threading.Barrier(len(SELECTED), action=advance, timeout=WAIT_SECONDS)
                    for kind in (GENERATE, COMPARE)}
        self.runner = GatedRunner(self.root, lambda kind, name: kind in barriers and barriers[kind].wait())
        document = rerun(self.options(records=self.records(), tool_jobs=len(SELECTED)), runner=self.runner,
                         clock=clock)
        self.assertEqual(document['status'], CLEAN)
        self.assertEqual(self.runner.peak, len(SELECTED))
        self.assertEqual((document['phases']['generate'], document['phases']['compare']), (10.0, 10.0))
        self.assertEqual([entry['compare_seconds'] for entry in document['entries']], [10.0] * len(SELECTED))

    def test_entries_keep_their_order_when_completion_order_differs(self):
        def gate(kind, name):
            if kind in (GENERATE, COMPARE) and name == SELECTED[0]:
                self.runner.done[(kind, SELECTED[-1])].wait(WAIT_SECONDS)
        self.runner = GatedRunner(self.root, gate)
        document = self.run_rerun(records=self.records(), tool_jobs=len(SELECTED))
        for kind in (GENERATE, COMPARE):
            finished = self.runner.names(kind, self.runner.finished)
            self.assertLess(finished.index(SELECTED[-1]), finished.index(SELECTED[0]))
        self.assertEqual([f"{entry['class_name']}-{entry['generation']}" for entry in document['entries']],
                         list(SELECTED))
        self.assertEqual(document['selected'], list(SELECTED))
        expected = [str(self.out / 'generated' / name / 'scenarios' / f'{scenario_key(name, number)}.json')
                    for name in SELECTED for number in (0, 1)]
        self.assertEqual((self.out / SCENARIO_LIST).read_text(encoding='utf-8').splitlines(),
                         ['--scenario', *expected])
        for kind in (GENERATE, COMPARE):
            self.assertCountEqual(self.runner.names(kind, self.runner.entered), SELECTED)

    def test_a_failing_generate_names_the_first_failing_entry_and_lets_running_ones_finish(self):
        first, later = SELECTED[1], SELECTED[2]
        started = threading.Barrier(len(SELECTED), timeout=WAIT_SECONDS)

        def gate(kind, name):
            if kind == GENERATE:
                started.wait()
            if kind == GENERATE and name == first:
                self.runner.done[(GENERATE, later)].wait(WAIT_SECONDS)
        self.runner = GatedRunner(self.root, gate)
        self.runner.failing_units = {(GENERATE, first), (GENERATE, later)}
        document = self.run_rerun(tool_jobs=len(SELECTED))
        finished = self.runner.names(GENERATE, self.runner.finished)
        self.assertLess(finished.index(later), finished.index(first))
        self.assertEqual(document['reason'],
                         f"generate {first} exited 1 ({self.out / 'logs' / f'generate-{first}.log'})")
        self.assertEqual(self.written()['status'], 'failed')
        self.assertTrue((self.out / 'generated' / SELECTED[0] / 'manifest.json').is_file())
        self.assertEqual(self.runner.of_kind('verify'), [])

    def test_a_failure_before_an_exception_of_a_later_entry_is_the_one_reported(self):
        first, later = SELECTED[0], SELECTED[1]
        started = threading.Barrier(len(SELECTED), timeout=WAIT_SECONDS)

        def gate(kind, name):
            if kind == GENERATE:
                started.wait()
            if kind == GENERATE and name == later:
                raise OSError('log unavailable')
        self.runner = GatedRunner(self.root, gate)
        self.runner.failing_units = {(GENERATE, first)}
        document = self.run_rerun(tool_jobs=len(SELECTED))
        self.assertEqual(document['reason'],
                         f"generate {first} exited 1 ({self.out / 'logs' / f'generate-{first}.log'})")
        self.assertEqual(self.runner.of_kind('verify'), [])

    def test_after_a_failing_generate_no_new_generate_starts(self):
        self.runner = GatedRunner(self.root)
        self.runner.failing_units = {(GENERATE, SELECTED[0])}
        document = self.run_rerun(tool_jobs=1)
        self.assertEqual(self.runner.entered, [(GENERATE, SELECTED[0])])
        self.assertIn(f'generate {SELECTED[0]} exited 1', document['reason'])

    def test_default_tool_jobs_is_the_generation_count_capped_at_half_the_cpus(self):
        for cpus, units, jobs in ((32, 10, 10), (16, 10, 8), (8, 3, 3), (1, 10, 1), (None, 10, 1), (32, 0, 1)):
            with self.subTest(cpus=cpus, units=units), mock.patch.object(rerun_module.os, 'cpu_count',
                                                                         return_value=cpus):
                self.assertEqual(default_tool_jobs(units), jobs)

    def test_tool_jobs_reach_the_options_and_must_be_positive(self):
        document = {'status': CLEAN, 'reason': None, 'entries': [], 'seconds': 0.0, 'cases': 0,
                    'minutes_per_1000_cases': None}
        with mock.patch.object(rerun_module, 'rerun', return_value=document) as patched, \
                contextlib.redirect_stdout(io.StringIO()):
            conformance.main(['rerun', '--class', '23', '--tool-jobs', '3', '--out', str(self.out)])
            conformance.main(['rerun', '--class', '23', '--out', str(self.out)])
        self.assertEqual([call.args[0].tool_jobs for call in patched.call_args_list], [3, None])
        errors = io.StringIO()
        with contextlib.redirect_stderr(errors):
            code, _ = self.command('--class', '23', '--tool-jobs', '0')
        self.assertEqual(code, RERUN_EXITS['failed'])
        self.assertIn('--tool-jobs must be at least 1', errors.getvalue())
        self.assertEqual(self.runner.commands, [])
        self.assertFalse(self.out.exists())


NECRO = 'necromancer-all'
REFUSAL = ('rerun: --short needs a count of record for every selected generation; none for necromancer/all, '
           'templar/stack: add each to the --records map as a compare/<class_name>-<generation> directory of a long '
           'rerun (rerun without --short), or select only generations that have one with --class')
LONG_KEYS = {'schema', 'status', 'reason', 'head', 'started_utc', 'seconds', 'finished_classes', 'selected', 'cases',
             'minutes_per_1000_cases', 'phases', 'gameplay', 'machine', 'verify', 'entries'}
ENTRY_KEYS = {'class_id', 'class_name', 'generation', 'scenarios', 'failed_cases', 'missing', 'state', 'reason',
              'record', 'compare', 'compare_exit', 'compare_seconds', 'verdicts', 'diff'}


class ShortRerunTest(RerunCase):
    def short_records(self, names, rates):
        return {RECORD_KEYS[name]: self.record(name, rate='ok' if name in rates else None) for name in names}

    def short_run(self, rates, class_ids=(23,), **fields):
        self.runner.rate.update(rates)
        names = [entry.name for entry in rerun_entries(class_ids)]
        return self.run_rerun(class_ids, records=self.short_records(names, rates), short=True, **fields)

    def short_command(self, rates, class_ids=(23,)):
        self.runner.rate.update(rates)
        names = [entry.name for entry in rerun_entries(class_ids)]
        path = self.root / 'records.json'
        path.write_text(json.dumps({key: str(directory.relative_to(self.root))
                                    for key, directory in self.short_records(names, rates).items()}),
                        encoding='utf-8')
        selection = [part for class_id in class_ids for part in ('--class', str(class_id))]
        return self.command(*selection, '--records', str(path), '--short')

    def family(self, document, name=NECRO):
        return self.entries(document)[name]['screen']['families'][0]

    def listed(self, path):
        return path.read_text(encoding='utf-8').splitlines()

    def assert_screen_confirmation(self, document):
        family = self.family(document)
        rows = self.listed(self.out / 'compare' / NECRO / SCREEN_FILE)
        row, = [row for row in rows if row.startswith(f"| {family['label']} |")]
        self.assertEqual(row.split('|')[-2].strip(), family['confirmation'])

    def test_a_short_rerun_runs_the_kept_parts_and_judges_the_short_manifest(self):
        document = self.short_run({NECRO: 4})
        generated = self.out / 'generated' / NECRO / 'scenarios'
        self.assertEqual(self.listed(self.out / SCENARIO_LIST),
                         ['--scenario', *(str(generated / f'{key}.json')
                                          for key in [scenario_key(NECRO), scenario_key(NECRO, 1),
                                                      *rate_keys(NECRO, 2)])])
        short = json.loads((self.out / 'short' / NECRO / 'manifest.json').read_text(encoding='utf-8'))
        self.assertEqual(short[SHORT_KEY]['families'][RATE_LABEL],
                         {'check': RATE_CHECK, 'parts': 4, 'kept': 2, 'part_trials': 1000, 'target': 1500,
                          'target_reason': None, 'scaled_target': None, 'power_at_budget': None,
                          'power_at_scaled': None, 'kept_trials': 2000, 'keys': rate_keys(NECRO, 2)})
        self.assertEqual([argument(command, '--manifest') for command in self.runner.of_kind(COMPARE)],
                         [str(self.out / 'short' / NECRO / 'manifest.json')])
        entry = self.entries(document)[NECRO]
        self.assertEqual((entry['state'], entry['scenarios'], entry['missing'], entry['failed_cases']),
                         (CLEAN, 4, 0, 0))
        self.assertEqual(entry['diff']['changes'], 0)
        self.assertEqual(entry['screen']['families'],
                         [{'label': RATE_LABEL, 'check': RATE_CHECK, 'kept': 2, 'parts': 4, 'state': 'quiet',
                           'reason': None, 'status_before': 'ok', 'status_after': 'ok', 'confirmation': None,
                           'kept_trials': 2000, 'target': 1500}])
        self.assertEqual((entry['screen']['screened'], entry['screen']['not_screened']), (1, 0))
        self.assertTrue((self.out / 'compare' / NECRO / SCREEN_FILE).is_file())
        self.assertEqual(document['short']['budget'], 1500)

    def test_a_quiet_short_rerun_is_clean_without_a_confirmation_run(self):
        code, _ = self.short_command({NECRO: 4})
        document = self.written()
        self.assertEqual(len(self.runner.of_kind('verify')), 1)
        self.assertIsNone(document['short']['confirm'])
        self.assertEqual((document['short']['nothing_flagged'], document['status'], code), (1, CLEAN, 0))
        self.assertFalse((self.out / 'confirm').exists())

    def test_a_flagged_family_reruns_its_long_form_in_one_confirmation_run(self):
        self.runner.rate_statuses[(NECRO, 'short')] = 'alert'
        document = self.short_run({NECRO: 4})
        verify = self.runner.of_kind('verify')
        self.assertEqual(len(verify), 2)
        confirm = self.out / 'confirm'
        self.assertEqual(argument(verify[1], '--output'), str(confirm / 'verify-all'))
        self.assertEqual(verify[1][-1], f'@{confirm / SCENARIO_LIST}')
        self.assertEqual(self.listed(confirm / SCENARIO_LIST),
                         ['--scenario', *(str(self.out / 'generated' / NECRO / 'scenarios' / f'{key}.json')
                                          for key in rate_keys(NECRO, 4))])
        manifest = json.loads((confirm / NECRO / 'manifest.json').read_text(encoding='utf-8'))
        self.assertEqual([scenario['key'] for scenario in manifest['scenarios']], rate_keys(NECRO, 4))
        self.assertNotIn(SHORT_KEY, manifest)
        compare = self.runner.of_kind(COMPARE)[-1]
        self.assertEqual((argument(compare, '--manifest'), argument(compare, '--results'), argument(compare, '--out')),
                         (str(confirm / NECRO / 'manifest.json'), str(confirm / 'verify-all'),
                          str(confirm / 'compare' / NECRO)))
        self.assertEqual(document['short']['confirm']['cases'], 4)
        self.assertEqual(document['short']['confirm']['gameplay']['binary_sha256'], BUILD)
        self.assertEqual(set(document['short']['confirm']), {'cases', 'seconds', 'phases', 'verify', 'gameplay',
                                                             'machine'})
        self.assertEqual(self.family(document)['reason'], 'alert')
        self.assert_screen_confirmation(document)

    def test_a_confirmed_family_needs_review_and_a_not_confirmed_one_is_clean(self):
        self.runner.rate_statuses.update({(NECRO, 'short'): 'alert', (NECRO, 'confirm'): 'alert'})
        code, _ = self.short_command({NECRO: 4})
        document = self.written()
        self.assertEqual((code, document['status'], self.entries(document)[NECRO]['state']), (1, REVIEW, REVIEW))
        self.assertEqual((self.family(document)['confirmation'], document['short']['confirmed']), ('confirmed', 1))
        self.out, self.runner = self.root / 'second', FakeRunner(self.root)
        self.runner.rate_statuses[(NECRO, 'short')] = 'alert'
        code, _ = self.short_command({NECRO: 4})
        document = self.written()
        self.assertEqual((code, document['status'], self.entries(document)[NECRO]['state']), (0, CLEAN, CLEAN))
        self.assertEqual((self.family(document)['confirmation'], document['short']['not_confirmed']),
                         ('not_confirmed', 1))

    def test_a_case_failure_not_reproduced_keeps_the_generation_incomplete_and_is_named(self):
        self.runner.short_missing.add(rate_keys(NECRO, 1)[0])
        code, printed = self.short_command({NECRO: 4})
        document = self.written()
        entry = self.entries(document)[NECRO]
        self.assertEqual((code, entry['state'], entry['missing']), (1, INCOMPLETE, 0))
        self.assertEqual((self.family(document)['reason'], self.family(document)['confirmation']),
                         ('cases', 'not_confirmed'))
        self.assertEqual(document['short']['case_failures_not_reproduced'], 1)
        self.assertIn(f'note: {NECRO} {RATE_LABEL}: case failure not reproduced in the long form, generation '
                      f'incomplete', printed.splitlines())

    def test_a_void_check_not_reproduced_is_clean_and_named_on_a_note_line(self):
        self.runner.rate_statuses[(NECRO, 'short')] = 'unmeasured'
        code, printed = self.short_command({NECRO: 4})
        document = self.written()
        self.assertEqual((code, self.entries(document)[NECRO]['state']), (0, CLEAN))
        self.assertEqual((self.family(document)['reason'], self.family(document)['confirmation']),
                         ('void', 'not_confirmed'))
        self.assertEqual(document['short']['void_checks_not_reproduced'], 1)
        self.assertIn(f'note: {NECRO} {RATE_LABEL}: void check not reproduced in the long form', printed.splitlines())

    def test_a_confirmation_with_failed_parts_could_not_be_judged(self):
        self.runner.rate_statuses[(NECRO, 'short')] = 'alert'
        self.runner.missing.add(rate_keys(NECRO, 4)[3])
        code, printed = self.short_command({NECRO: 4})
        document = self.written()
        self.assertEqual((code, self.entries(document)[NECRO]['state']), (1, INCOMPLETE))
        self.assertEqual((self.family(document)['confirmation'], document['short']['not_judged']), ('not_judged', 1))
        self.assertIn(f'note: {NECRO} {RATE_LABEL}: could not be judged (confirmation parts failed or missing)',
                      printed.splitlines())

    def test_a_confirmation_without_the_family_verdict_could_not_be_judged(self):
        self.runner.rate_statuses.update({(NECRO, 'short'): 'alert', (NECRO, 'confirm'): None})
        code, printed = self.short_command({NECRO: 4})
        document = self.written()
        self.assertEqual((code, self.entries(document)[NECRO]['state']), (1, INCOMPLETE))
        self.assertEqual((self.family(document)['confirmation'], document['short']['not_confirmed']), ('not_judged', 0))
        self.assertIn(f'note: {NECRO} {RATE_LABEL}: could not be judged (no verdict of the family in the '
                      f'confirmation run)', printed.splitlines())

    def test_confirmation_batch_failure_makes_only_affected_clean_entries_incomplete(self):
        self.runner.rate_statuses[(NECRO, 'short')] = 'alert'
        self.runner.confirm_stage = {'status': 'failed', 'seconds': GAMEPLAY_SECONDS,
                                     'summary': {'returncode': 1, 'failed_cases': [],
                                                 'batch_failures': ['server stopped']}}
        document = self.short_run({NECRO: 4}, (19, 23))
        entries = self.entries(document)
        self.assertEqual((document['status'], entries[NECRO]['state'], entries['templar-all']['state']),
                         (REVIEW, INCOMPLETE, CLEAN))
        self.assertIn('batch failures', document['reason'])
        self.assert_screen_confirmation(document)

    def test_a_confirmation_of_another_build_stops_the_run(self):
        self.runner.rate_statuses[(NECRO, 'short')] = 'alert'
        self.runner.confirm_build = CONFIRM_BUILD
        code, printed = self.short_command({NECRO: 4})
        document = self.written()
        self.assertEqual((code, document['status']), (2, 'failed'))
        self.assertIn(CONFIRM_BUILD, document['reason'])
        self.assert_screen_confirmation(document)
        self.assertEqual((self.family(document)['confirmation'], document['short']['not_judged']), ('not_judged', 1))
        self.assertIn(f'note: {NECRO} {RATE_LABEL}: could not be judged (confirmation stopped)', printed.splitlines())
        self.assertEqual(len(self.runner.of_kind(COMPARE)), 1)

    def test_a_short_compare_error_counts_its_families_as_not_judged(self):
        self.runner.failing = COMPARE
        code, printed = self.short_command({NECRO: 4})
        document = self.written()
        self.assertEqual((code, self.entries(document)[NECRO]['state']), (2, ERROR))
        self.assertEqual((document['short']['not_judged'], document['short']['families']), (1, 1))
        self.assertIsNone(document['short']['confirm'])
        self.assertEqual(printed.splitlines()[:2],
                         [f'{NECRO}: error (4 scenarios, 0 unintended, 0 missing; 1 screened families could not be '
                          f'judged (compare error); 0 not screened)',
                          f'note: {NECRO} {RATE_LABEL}: could not be judged (compare error)'])

    def test_a_short_judgement_error_names_its_families_as_not_judged(self):
        self.runner.rate[NECRO] = 4
        records = {RECORD_KEYS[NECRO]: self.record(NECRO, class_id=19, rate='ok')}
        document = self.run_rerun((23,), records=records, short=True)
        entry = self.entries(document)[NECRO]
        self.assertEqual((entry['state'], entry['compare_exit'], document['status']), (ERROR, 0, 'failed'))
        self.assertIn('class 19 before, class 23 after', entry['reason'])
        self.assertEqual(entry['screen']['not_judged'], {RATE_LABEL: 'short judgement error'})
        self.assertEqual(rerun_module.note_lines(document['entries']),
                         [f'note: {NECRO} {RATE_LABEL}: could not be judged (short judgement error)'])

    def failed_cases(self, keys):
        self.runner.gameplay_stage = {'status': 'failed', 'seconds': GAMEPLAY_SECONDS,
                                      'summary': {'returncode': 1, 'failed_cases': list(keys)}}
        self.runner.verify, self.runner.verify_exit = 'FAILED', 1

    def test_a_failed_kept_part_flags_its_family_and_never_reads_clean(self):
        self.failed_cases([rate_keys(NECRO, 1)[0]])
        code, printed = self.short_command({NECRO: 4})
        document = self.written()
        entry = self.entries(document)[NECRO]
        self.assertEqual((code, document['status'], entry['state'], entry['failed_cases']), (1, REVIEW, INCOMPLETE, 0))
        self.assertEqual((self.family(document)['state'], self.family(document)['reason']), ('flagged', 'cases'))
        self.assertTrue(printed.splitlines()[0].startswith(f'{NECRO}: incomplete ('))
        self.assertIn(f'note: {NECRO} {RATE_LABEL}: could not be judged (confirmation parts failed or missing)',
                      printed.splitlines())
        self.assertNotIn('RERUN: CLEAN', printed)

    def test_a_failed_part_of_the_confirmation_leaves_its_family_not_judged(self):
        self.runner.rate_statuses[(NECRO, 'short')] = 'alert'
        self.runner.confirm_stage = {'status': 'failed', 'seconds': GAMEPLAY_SECONDS,
                                     'summary': {'returncode': 1, 'failed_cases': [rate_keys(NECRO, 4)[3]]}}
        code, printed = self.short_command({NECRO: 4})
        document = self.written()
        entry = self.entries(document)[NECRO]
        self.assertEqual((code, document['status'], entry['state'], entry['failed_cases']), (1, REVIEW, INCOMPLETE, 0))
        self.assertEqual((self.family(document)['reason'], self.family(document)['confirmation']),
                         ('alert', 'not_judged'))
        self.assertEqual((document['short']['not_judged'], document['short']['not_confirmed']), (1, 0))
        self.assertIn(f'note: {NECRO} {RATE_LABEL}: could not be judged (confirmation parts failed or missing)',
                      printed.splitlines())
        self.assertNotIn('RERUN: CLEAN', printed)

    def test_a_confirmation_compare_error_leaves_its_family_not_judged(self):
        for failure in ('exit', 'duplicate'):
            with self.subTest(failure=failure):
                self.out, self.runner = self.root / failure, FakeRunner(self.root)
                self.runner.rate_statuses[(NECRO, 'short')] = 'alert'
                if failure == 'exit':
                    self.runner.confirm_compare_exit = 1
                else:
                    self.runner.rate_statuses[(NECRO, 'confirm')] = ('alert', 'alert')
                code, printed = self.short_command({NECRO: 4})
                document = self.written()
                self.assertEqual((code, self.entries(document)[NECRO]['state']), (1, INCOMPLETE))
                self.assertEqual((self.family(document)['confirmation'], document['short']['not_judged']),
                                 ('not_judged', 1))
                self.assertEqual(len(self.runner.of_kind(COMPARE)), 2)
                self.assertIn(f'note: {NECRO} {RATE_LABEL}: could not be judged (compare error)',
                              printed.splitlines())

    def test_each_rate_family_is_counted_in_exactly_one_category(self):
        rates = dict.fromkeys(['witch_doctor-all', 'witch_hunter-all', NECRO, 'cultist-all', 'sun_cleric-all',
                               'primalist-all'], 4)
        self.runner.rate_statuses.update({(NECRO, 'short'): 'alert', (NECRO, 'confirm'): 'alert',
                                          ('cultist-all', 'short'): 'alert', ('sun_cleric-all', 'short'): 'unmeasured',
                                          ('primalist-all', 'short'): 'alert'})
        self.runner.short_missing.add(rate_keys('witch_hunter-all', 1)[0])
        self.runner.missing.add(rate_keys('primalist-all', 4)[3])
        document = self.short_run({**rates, 'felsworn-all': 1}, (13, 14, 15, 23, 25, 27, 31))
        short = document['short']
        categories = ('nothing_flagged', 'confirmed', 'not_confirmed', 'not_judged', 'not_screened')
        self.assertEqual({key: short[key] for key in ('families', *categories)},
                         {'families': 7, 'nothing_flagged': 1, 'confirmed': 1, 'not_confirmed': 3, 'not_judged': 1,
                          'not_screened': 1})
        self.assertEqual(sum(short[key] for key in categories), short['families'])
        self.assertEqual((short['case_failures_not_reproduced'], short['void_checks_not_reproduced']), (1, 1))
        self.assertEqual(short['confirm']['cases'], 20)
        screens = {name: entry['screen'] for name, entry in self.entries(document).items()}
        self.assertEqual({name: [family['confirmation'] for family in screens[name]['families']] for name in rates},
                         {'witch_doctor-all': [None], 'witch_hunter-all': ['not_confirmed'], NECRO: ['confirmed'],
                          'cultist-all': ['not_confirmed'], 'sun_cleric-all': ['not_confirmed'],
                          'primalist-all': ['not_judged']})
        self.assertEqual(screens['felsworn-all']['not_screened'], 1)

    def test_a_short_rerun_refuses_generations_without_a_record(self):
        with self.assertRaises(ValueError) as caught:
            self.run_rerun((19, 23), records=self.records(('templar-all',)), short=True)
        self.assertEqual(f'rerun: {caught.exception}', REFUSAL)
        self.assertEqual(self.runner.commands, [])
        self.assertFalse(self.out.exists())

    def test_a_generation_without_a_record_is_named_on_stderr_and_exits_2(self):
        errors = io.StringIO()
        with contextlib.redirect_stderr(errors):
            code, printed = self.command('--class', '19', '--class', '23', '--records',
                                         str(self.records_file(('templar-all',))), '--short')
        self.assertEqual((code, errors.getvalue(), printed), (2, REFUSAL + '\n', ''))
        self.assertFalse((self.out / RERUN_FILE).exists())
        self.assertEqual(self.runner.commands, [])

    def test_a_short_compare_output_is_refused_as_a_record(self):
        self.short_run({NECRO: 4})
        compared = self.out / 'compare' / NECRO
        (compared / SHORT_MARKER).unlink()
        for short in (False, True):
            with self.subTest(short=short), self.assertRaisesRegex(ValueError, f'{SCREEN_FILE}.*{compared}'):
                self.run_rerun((23,), out=self.root / 'again', records={'necromancer/all': compared}, short=short)
        self.assertFalse((self.root / 'again').exists())

    def test_a_short_compare_output_is_refused_when_screening_raises(self):
        with mock.patch.object(rerun_module, 'screen_record', side_effect=ValueError('could not screen')):
            self.short_run({NECRO: 4})
        compared = self.out / 'compare' / NECRO
        self.assertTrue((compared / VERDICTS_FILE).is_file())
        self.assertFalse((compared / SCREEN_FILE).exists())
        with self.assertRaisesRegex(ValueError, SHORT_MARKER):
            self.run_rerun((23,), out=self.root / 'again', records={'necromancer/all': compared})

    def test_a_confirmation_compare_output_is_refused_as_a_record(self):
        self.runner.rate_statuses[(NECRO, 'short')] = 'alert'
        self.short_run({NECRO: 4})
        confirmed = self.out / 'confirm' / 'compare' / NECRO
        self.assertTrue((confirmed / 'verdicts.json').is_file())
        moved = shutil.copytree(confirmed, self.root / 'moved-confirmation')
        (confirmed / SHORT_MARKER).unlink()
        for record, refusal in ((confirmed, f'confirm/compare.*{confirmed}'), (moved, f'{SHORT_MARKER}.*{moved}')):
            for short in (False, True):
                with self.subTest(record=record, short=short), self.assertRaisesRegex(ValueError, refusal):
                    self.run_rerun((23,), out=self.root / 'again', records={'necromancer/all': record}, short=short)
        self.assertFalse((self.root / 'again').exists())

    def test_generated_manifests_replace_generation(self):
        generated = self.root / 'kept'
        self.runner.rate[NECRO] = 4
        self.runner.generate(23, generated / NECRO)
        document = self.short_run({NECRO: 4}, generated=generated)
        self.assertEqual(self.runner.of_kind(GENERATE), [])
        self.assertIsNone(document['phases']['generate'])
        self.assertEqual(self.listed(self.out / SCENARIO_LIST)[1:],
                         [str(generated / NECRO / 'scenarios' / f'{key}.json')
                          for key in [scenario_key(NECRO), scenario_key(NECRO, 1), *rate_keys(NECRO, 2)]])
        self.assertEqual(self.entries(document)[NECRO]['state'], CLEAN)
        commands = len(self.runner.commands)
        missing = str(generated / 'templar-all' / 'manifest.json')
        with self.assertRaisesRegex(ValueError, missing):
            self.run_rerun((19, 23), out=self.root / 'again', records=self.short_records(SELECTED, {}), short=True,
                           generated=generated)
        with self.assertRaisesRegex(ValueError, '--generated needs --short'):
            self.run_rerun((23,), out=self.root / 'again', records=self.short_records([NECRO], {}),
                           generated=generated)
        self.assertEqual(len(self.runner.commands), commands)
        self.assertFalse((self.root / 'again').exists())

    def test_a_long_rerun_json_keeps_its_keys(self):
        self.runner.rate[NECRO] = 4
        document = self.run_rerun(records=self.records())
        self.assertEqual(set(document), LONG_KEYS)
        self.assertEqual(set(self.written()), LONG_KEYS)
        for entry in document['entries']:
            self.assertEqual(set(entry), ENTRY_KEYS)
        self.assertEqual(self.entries(document)[NECRO]['scenarios'], 6)
        self.assertEqual({argument(command, '--manifest') for command in self.runner.of_kind(COMPARE)},
                         {str(self.out / 'generated' / name / 'manifest.json') for name in SELECTED})
        self.assertFalse((self.out / 'short').exists())

    def test_command_line_reaches_the_short_options(self):
        document = {'status': CLEAN, 'reason': None, 'entries': [], 'seconds': 0.0, 'cases': 0,
                    'minutes_per_1000_cases': None}
        generated = self.root / 'kept'
        with mock.patch.object(rerun_module, 'rerun', return_value=document) as patched, \
                contextlib.redirect_stdout(io.StringIO()):
            conformance.main(['rerun', '--class', '23', '--short', '--generated', str(generated), '--out',
                              str(self.out)])
            conformance.main(['rerun', '--class', '23', '--out', str(self.out)])
        self.assertEqual([(call.args[0].short, call.args[0].generated) for call in patched.call_args_list],
                         [(True, generated), (False, None)])

    def test_short_lines_are_printed(self):
        self.runner.rate_statuses[(NECRO, 'short')] = 'unmeasured'
        code, printed = self.short_command({NECRO: 4})
        lines = printed.splitlines()
        expected = [f'{NECRO}: clean (4 scenarios, 0 unintended, 0 missing; 1 screened, 1 flagged: 0 confirmed, 1 not '
                    f'confirmed, 0 could not be judged; 0 not screened)',
                    f'note: {NECRO} {RATE_LABEL}: void check not reproduced in the long form',
                    'SHORT: 1 rate families: 0 nothing flagged, 0 flagged and confirmed, 1 flagged and not confirmed '
                    '(0 case failures, 1 void checks), 0 could not be judged, 0 not screened (long form run instead); '
                    'confirmation 4 cases']
        self.assertEqual(lines[:3], expected)
        self.assertTrue(lines[3].startswith(f'RERUN: CLEAN {self.out / RERUN_FILE}'))
        self.assertEqual((code, len(lines)), (0, 4))
        self.out, self.runner = self.root / 'second', FakeRunner(self.root)
        code, printed = self.short_command({NECRO: 4, 'felsworn-all': 1}, (14, 23))
        self.assertEqual(printed.splitlines()[:3],
                         ['felsworn-all: clean (3 scenarios, 0 unintended, 0 missing; 0 screened, 0 flagged: 0 '
                          'confirmed, 0 not confirmed, 0 could not be judged; 1 not screened)',
                          f'{NECRO}: clean (4 scenarios, 0 unintended, 0 missing; 1 screened, 0 flagged: 0 confirmed, '
                          f'0 not confirmed, 0 could not be judged; 0 not screened)',
                          'SHORT: 2 rate families: 1 nothing flagged, 0 flagged and confirmed, 0 flagged and not '
                          'confirmed (0 case failures, 0 void checks), 0 could not be judged, 1 not screened (long '
                          'form run instead); no confirmation run'])


if __name__ == '__main__':
    unittest.main()
