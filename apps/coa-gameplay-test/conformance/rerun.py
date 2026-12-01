from collections import Counter
from concurrent.futures import ThreadPoolExecutor, wait
from contextlib import contextmanager
from dataclasses import dataclass, field
from datetime import datetime, timezone
import json
import os
from pathlib import Path
import sys
import threading
import time
from typing import Mapping, Sequence

import cycle
from compare import VERDICTS_FILE, ScenarioDrift, load_runs, read_verdicts
from diff import ADDED, REMOVED, diff_directories, write_impact

RERUN_FILE = 'rerun.json'
SCENARIO_LIST = 'scenarios.txt'
RERUN_GAMEPLAY_JOBS = 2
RERUN_SCHEMA = 1
CLEAN, REVIEW, INCOMPLETE, NO_RECORD, ERROR = 'clean', 'review', 'incomplete', 'no_record', 'error'
FAILED = 'failed'
RERUN_EXITS = {CLEAN: 0, REVIEW: 1, FAILED: 2}
INTERRUPTED = 'interrupted'
PHASES = ('generate', 'verify', 'build', 'gameplay', 'verify_overhead', 'compare', 'diff')
REPOSITORY = Path(__file__).resolve().parents[3]
RERUN_ROOT = Path('.cache/conformance/rerun')


@dataclass(frozen=True)
class RerunEntry:
    class_id: int
    class_name: str
    generation: str
    arguments: tuple[str, ...]

    @property
    def name(self) -> str:
        return f'{self.class_name}-{self.generation}'

    @property
    def record_key(self) -> str:
        return f'{self.class_name}/{self.generation}'


@dataclass(frozen=True)
class RerunOptions:
    out: Path
    worktree: Path
    class_ids: tuple[int, ...] = ()
    records: Mapping[str, Path] = field(default_factory=dict)
    gameplay_jobs: int = RERUN_GAMEPLAY_JOBS
    gameplay_db_workers: int | None = None
    settings: Path | None = None
    tool_jobs: int | None = None


class RerunStop(Exception):
    pass


def rerun_entries(class_ids: Sequence[int] = ()) -> list[RerunEntry]:
    from snapshots import FINISHED_CLASSES, GENERATIONS
    unfinished = sorted(set(class_ids) - set(FINISHED_CLASSES))
    if unfinished:
        raise ValueError(f'class {", ".join(map(str, unfinished))} is not a finished class; finished classes: '
                         f'{", ".join(map(str, sorted(FINISHED_CLASSES)))}')
    return [RerunEntry(class_id, FINISHED_CLASSES[class_id], generation, tuple(arguments))
            for class_id in FINISHED_CLASSES if not class_ids or class_id in class_ids
            for generation, arguments in GENERATIONS[class_id].items()]


def load_records(path: Path) -> dict[str, Path]:
    path = Path(path)
    document = json.loads(path.read_text(encoding='utf-8'))
    if not isinstance(document, dict) or not all(isinstance(value, str) for value in document.values()):
        raise ValueError(f'{path}: a records map is a JSON object {{"<class_name>/<generation>": '
                         f'"<compare output directory>"}}')
    return {key: path.absolute().parent / value for key, value in document.items()}


def check_records(records: Mapping[str, Path]) -> dict[str, Path]:
    known = [entry.record_key for entry in rerun_entries()]
    unknown = sorted(set(records) - set(known))
    if unknown:
        raise ValueError(f'records name no finished generation: {", ".join(unknown)}; finished generations: '
                         f'{", ".join(known)}')
    lacking = sorted(f'{key} ({directory})' for key, directory in records.items()
                     if not (Path(directory) / VERDICTS_FILE).is_file())
    if lacking:
        raise ValueError(f'record directories without {VERDICTS_FILE}: {", ".join(lacking)}')
    return {key: Path(directory) for key, directory in records.items()}


def default_tool_jobs(units: int) -> int:
    return max(1, min(units, (os.cpu_count() or 1) // 2))


def check_tool_jobs(tool_jobs: int | None) -> None:
    if tool_jobs is not None and tool_jobs < 1:
        raise ValueError(f'--tool-jobs must be at least 1, not {tool_jobs}')


def concurrently(units: Sequence, jobs: int, stops=lambda result: False) -> list:
    stopping = threading.Event()

    def attempt(unit):
        if stopping.is_set():
            return None
        try:
            result = unit()
        except BaseException:
            stopping.set()
            raise
        if stops(result):
            stopping.set()
        return result

    with ThreadPoolExecutor(max_workers=jobs) as pool:
        futures = [pool.submit(attempt, unit) for unit in units]
        try:
            wait(futures)
        except BaseException:
            stopping.set()
            raise
    results = []
    for future in futures:
        results.append(future.result())
        if stops(results[-1]):
            break
    return results


def check_output(out: Path) -> None:
    if out.exists() and (not out.is_dir() or any(out.iterdir())):
        raise ValueError(f'{out} is not a new or empty directory')


def default_output(worktree: Path) -> Path:
    return worktree / RERUN_ROOT / datetime.now(timezone.utc).strftime('%Y%m%d-%H%M%S')


@contextmanager
def timed(phases: dict, name: str, clock):
    started = clock()
    try:
        yield
    finally:
        phases[name] = round((phases[name] or 0) + clock() - started, 3)


def scenario_files(entries: list[RerunEntry], manifests: dict, generated: Path) -> list[str]:
    owners, files = {}, []
    for entry in entries:
        for scenario in manifests[entry.name]['scenarios']:
            if not scenario.get('file'):
                continue
            key = scenario['key']
            if key in owners:
                raise ValueError(f'scenario key {key} is in {owners[key]} and {entry.name}; one verify_all run '
                                 f'cannot hold both')
            owners[key] = entry.name
            files.append(str((generated / entry.name / scenario['file']).absolute()))
    return files


def verify_command(options: RerunOptions, out: Path) -> list[str]:
    command = [sys.executable, '-B', str(options.worktree / 'tools' / 'verify_all.py'), '--stages', 'build,gameplay',
               '--output', str(out / 'verify-all'), '--gameplay-jobs', str(options.gameplay_jobs),
               '--gameplay-cpu-spread']
    if options.gameplay_db_workers is not None:
        command += ['--gameplay-db-workers', str(options.gameplay_db_workers)]
    if options.settings is not None:
        command += ['--settings', str(Path(options.settings).absolute())]
    return command + [f'@{out / SCENARIO_LIST}']


def gameplay_run(document: dict, log: Path, out: Path) -> dict:
    phases = document['phases']
    try:
        status, report = cycle.verify_report(log)
    except cycle.CycleError as error:
        raise RerunStop(str(error)) from None
    document['verify'].update(status=status, report=str(report))
    if not report.is_file():
        raise RerunStop(f'{report} does not exist ({log})')
    data = json.loads(report.read_text(encoding='utf-8'))
    document['machine'] = data.get('machine')
    stages = data.get('stages') or {}
    phases['build'] = (stages.get('build') or {}).get('seconds')
    phases['gameplay'] = (stages.get('gameplay') or {}).get('seconds')
    if data.get('seconds') is not None:
        phases['verify_overhead'] = round(phases['verify'] - data['seconds'], 3)
    summary = (stages.get('gameplay') or {}).get('summary') or {}
    if 'returncode' not in summary:
        raise RerunStop(f"VERIFY ALL: {status}: the gameplay stage is {(stages.get('gameplay') or {}).get('status')} "
                        f"without a gameplay run ({summary.get('reason')}) ({log})")
    try:
        played = json.loads((out / 'verify-all' / 'gameplay' / 'gameplay.json').read_text(encoding='utf-8'))
    except (OSError, ValueError):
        raise RerunStop(f'{out / "verify-all"} holds no readable gameplay/gameplay.json ({log})') from None
    document['gameplay'] = {key: played.get(key) for key in ('jobs', 'lanes', 'clock', 'binary_sha256', 'counts')}
    document['gameplay'].update(cpu_spread=(played.get('simulation') or {}).get('cpu_spread'),
                                cpu_affinity=[server.get('cpu_affinity') for server in played.get('servers') or []])
    if not played.get('binary_sha256'):
        raise RerunStop(f'{out / "verify-all"}/gameplay/gameplay.json names no binary_sha256 to judge')
    return summary


def diff_counts(changes: list) -> dict:
    listed = [change for change in changes if change.listed]
    return {'changes': len(changes), 'listed': len(listed),
            'unintended': sum(not change.intended for change in listed),
            'significant': sum(change.significant for change in changes),
            'added': sum(change.kind == ADDED for change in changes),
            'removed': sum(change.kind == REMOVED for change in changes)}


def entry_state(result: dict) -> str:
    if result['missing'] or result['failed_cases']:
        return INCOMPLETE
    if result['record'] is None:
        return NO_RECORD
    if result['diff']['unintended']:
        return REVIEW
    return CLEAN


def tool_log(out: Path, step: str, entry: RerunEntry) -> Path:
    return out / 'logs' / f'{step}-{entry.name}.log'


def generate_unit(entry: RerunEntry, context: dict):
    out, options, runner = context['out'], context['options'], context['runner']
    return lambda: runner([*cycle.tool(options.worktree), 'generate', '--class', str(entry.class_id),
                           *entry.arguments, '--out', str(out / 'generated' / entry.name)],
                          options.worktree / cycle.CONFORMANCE, tool_log(out, 'generate', entry))


def compare_unit(entry: RerunEntry, context: dict):
    out, options, runner, clock = context['out'], context['options'], context['runner'], context['clock']

    def unit() -> tuple[int, float]:
        started = clock()
        code = runner([*cycle.tool(options.worktree), 'compare', '--manifest',
                       str(out / 'generated' / entry.name / 'manifest.json'), '--results', str(out / 'verify-all'),
                       '--out', str(out / 'compare' / entry.name), '--build', context['build']],
                      options.worktree / cycle.CONFORMANCE, tool_log(out, 'compare', entry))
        return code, round(clock() - started, 3)
    return unit


def judge(entry: RerunEntry, manifest: dict, record: Path | None, failed: set, context: dict,
          compared: tuple[int, float]) -> dict:
    out, clock, phases = context['out'], context['clock'], context['phases']
    compare_out = out / 'compare' / entry.name
    results = out / 'verify-all'
    log = tool_log(out, 'compare', entry)
    keys = {scenario['key'] for scenario in manifest['scenarios'] if scenario.get('file')}
    result = {'class_id': entry.class_id, 'class_name': entry.class_name, 'generation': entry.generation,
              'scenarios': len(keys), 'failed_cases': len(keys & failed), 'missing': 0, 'state': None,
              'reason': None, 'record': None if record is None else str(record), 'compare': str(compare_out),
              'compare_exit': None, 'compare_seconds': None, 'verdicts': {}, 'diff': None}
    code, result['compare_seconds'] = compared
    result['compare_exit'] = code
    if code != 0:
        result.update(state=ERROR, reason=f'compare exited {code} ({log})')
        return result
    try:
        result['missing'] = len(load_runs(manifest, results)[1])
        result['verdicts'] = dict(sorted(Counter(verdict.status for verdict in read_verdicts(compare_out)[1]).items()))
        if record is not None:
            with timed(phases, 'diff', clock):
                changes = diff_directories(record, compare_out, set())
                write_impact(changes, set(), record, compare_out, compare_out)
            result['diff'] = diff_counts(changes)
    except ScenarioDrift as drift:
        result.update(state=ERROR, reason=f'scenario drift, no verdict: {drift}')
        return result
    except ValueError as error:
        result.update(state=ERROR, reason=str(error))
        return result
    result['state'] = entry_state(result)
    return result


def run_status(entries: list[dict]) -> tuple[str, str | None]:
    errors = [f"{entry['class_name']}-{entry['generation']}" for entry in entries if entry['state'] == ERROR]
    if errors:
        return FAILED, f'error in {", ".join(errors)}'
    others = [f"{entry['class_name']}-{entry['generation']} {entry['state']}" for entry in entries
              if entry['state'] != CLEAN]
    if others:
        return REVIEW, ', '.join(others)
    return CLEAN, None


def execute(document: dict, entries: list[RerunEntry], records: dict, context: dict) -> None:
    out, options, runner, clock = context['out'], context['options'], context['runner'], context['clock']
    phases = document['phases']
    generated = out / 'generated'
    jobs = options.tool_jobs or default_tool_jobs(len(entries))
    with timed(phases, 'generate', clock):
        codes = concurrently([generate_unit(entry, context) for entry in entries], jobs, stops=lambda code: code != 0)
        for entry, code in zip(entries, codes):
            if code not in (0, None):
                raise RerunStop(f'generate {entry.name} exited {code} ({tool_log(out, "generate", entry)})')
    manifests = {entry.name: json.loads((generated / entry.name / 'manifest.json').read_text(encoding='utf-8'))
                 for entry in entries}
    files = scenario_files(entries, manifests, generated)
    document['cases'] = len(files)
    (out / SCENARIO_LIST).write_text('\n'.join(['--scenario', *files]) + '\n', encoding='utf-8')
    log = out / 'logs' / 'verify.log'
    with timed(phases, 'verify', clock):
        code = runner(verify_command(options, out), options.worktree, log)
    document['verify'] = {'exit': code, 'status': None, 'report': None}
    summary = gameplay_run(document, log, out)
    if phases['gameplay'] and files:
        document['minutes_per_1000_cases'] = round(phases['gameplay'] / 60 / len(files) * 1000, 2)
    failed = set(summary.get('failed_cases') or [])
    context['build'] = document['gameplay']['binary_sha256']
    with timed(phases, 'compare', clock):
        compared = concurrently([compare_unit(entry, context) for entry in entries], jobs)
    for entry, result in zip(entries, compared):
        document['entries'].append(judge(entry, manifests[entry.name], records.get(entry.record_key), failed,
                                         context, result))
    document['status'], document['reason'] = run_status(document['entries'])


def rerun(options: RerunOptions, runner=cycle.run_logged, clock=time.monotonic) -> dict:
    from snapshots import FINISHED_CLASSES
    entries = rerun_entries(options.class_ids)
    records = check_records(options.records)
    check_tool_jobs(options.tool_jobs)
    out = Path(options.out).absolute()
    check_output(out)
    started = clock()
    document = {'schema': RERUN_SCHEMA, 'status': FAILED, 'reason': None, 'head': cycle.head_sha(options.worktree),
                'started_utc': datetime.now(timezone.utc).isoformat(timespec='seconds'), 'seconds': None,
                'finished_classes': len(FINISHED_CLASSES), 'selected': [entry.name for entry in entries], 'cases': 0,
                'minutes_per_1000_cases': None, 'phases': dict.fromkeys(PHASES), 'gameplay': None, 'machine': None,
                'verify': None, 'entries': []}
    out.mkdir(parents=True, exist_ok=True)
    context = {'out': out, 'options': options, 'runner': runner, 'clock': clock, 'phases': document['phases']}
    try:
        execute(document, entries, records, context)
    except RerunStop as stop:
        document['status'], document['reason'] = FAILED, str(stop)
    except KeyboardInterrupt:
        document['status'], document['reason'] = FAILED, INTERRUPTED
        raise
    except BaseException as error:
        document['status'], document['reason'] = FAILED, str(error) or type(error).__name__
        raise
    finally:
        document['seconds'] = round(clock() - started, 3)
        (out / RERUN_FILE).write_text(json.dumps(document, indent=2) + '\n', encoding='utf-8')
    return document


def entry_line(entry: dict) -> str:
    unintended = entry['diff']['unintended'] if entry['diff'] else 0
    return (f"{entry['class_name']}-{entry['generation']}: {entry['state']} ({entry['scenarios']} scenarios, "
            f"{unintended} unintended, {entry['missing']} missing)")


def add_rerun_command(commands):
    rerunning = commands.add_parser(
        'rerun', help='rerun every finished class (or the given ones) in one verify_all run and judge each generation '
                      f'against its count of record; writes {RERUN_FILE}')
    rerunning.add_argument('--class', dest='class_ids', type=int, action='append',
                           help='a finished class id; repeat to select several (default: every finished class)')
    rerunning.add_argument('--records', type=Path,
                           help='a JSON map {"<class_name>/<generation>": "<compare output directory>"} of the counts '
                                'of record; relative paths resolve against its folder')
    rerunning.add_argument('--out', type=Path,
                           help=f'a new or empty directory (default: <worktree>/{RERUN_ROOT}/<UTC YYYYmmdd-HHMMSS>)')
    rerunning.add_argument('--gameplay-jobs', dest='gameplay_jobs', type=int, default=RERUN_GAMEPLAY_JOBS,
                           help=f'concurrent gameplay worldservers of the verify_all run ({RERUN_GAMEPLAY_JOBS})')
    rerunning.add_argument('--gameplay-db-workers', dest='gameplay_db_workers', type=int,
                           help='passed to the verify_all run')
    rerunning.add_argument('--settings', type=Path, help='the verify_all settings file')
    rerunning.add_argument('--tool-jobs', dest='tool_jobs', type=int,
                           help='concurrent generate and compare commands (default: the number of generations, at '
                                'most half the CPU count; 1 runs them one after the other)')
    return {'rerun': rerun_command}


def rerun_command(args) -> int:
    try:
        records = load_records(args.records) if args.records else {}
        options = RerunOptions(args.out or default_output(REPOSITORY), REPOSITORY, tuple(args.class_ids or ()),
                               records, args.gameplay_jobs, args.gameplay_db_workers, args.settings, args.tool_jobs)
        document = rerun(options)
    except (OSError, ValueError) as error:
        print(f'rerun: {error}', file=sys.stderr)
        return RERUN_EXITS[FAILED]
    for entry in document['entries']:
        print(entry_line(entry))
    if document['reason']:
        print(f"reason: {document['reason']}")
    print(f"RERUN: {document['status'].upper()} {Path(options.out) / RERUN_FILE} {document['seconds']} s, "
          f"{document['cases']} cases, {document['minutes_per_1000_cases']} min per 1000 cases")
    return RERUN_EXITS[document['status']]
