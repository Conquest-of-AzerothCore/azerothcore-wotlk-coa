from collections import Counter
from concurrent.futures import ThreadPoolExecutor, wait
from contextlib import contextmanager
from dataclasses import asdict, dataclass, field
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
from screen import (CASE_REASONS, CONFIRMED, FLAGGED, NOT_CONFIRMED, NOTHING_FLAGGED, SCREEN_FILE, UNJUDGED,
                    VOID_REASONS, FamilyScreen, category, confirmation, screen_verdicts, write_screen)
from short import SHORT_BUDGET, SHORT_KEY, confirm_manifest, family_entries, family_labels, short_manifest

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
SHORT_DIR = 'short'
SHORT_MARKER = '.short-rerun'
CONFIRM_DIR = 'confirm'
MANIFEST_FILE = 'manifest.json'
CONFIRM_PHASES = ('verify', 'build', 'gameplay', 'verify_overhead', 'compare')
COMPARE_ERROR = 'compare error'
JUDGEMENT_ERROR = 'short judgement error'
CONFIRM_PARTS = 'confirmation parts failed or missing'
CONFIRM_STOPPED = 'confirmation stopped'
CONFIRM_SHIFT = 'confirmation shift could not be measured'
NO_FAMILY_VERDICT = 'no verdict of the family in the confirmation run'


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
    short: bool = False
    generated: Path | None = None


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
    screens = sorted(f'{key} ({directory})' for key, directory in records.items()
                     if any((Path(directory) / marker).exists() for marker in (SHORT_MARKER, SCREEN_FILE)))
    if screens:
        raise ValueError(f'record directories holding {SHORT_MARKER} or {SCREEN_FILE}, the compare output of a short '
                         f'rerun, which is never a count of record: {", ".join(screens)}')
    confirmations = sorted(f'{key} ({directory})' for key, directory in records.items()
                           if Path(directory).parent.name == 'compare'
                           and Path(directory).parent.parent.name == CONFIRM_DIR)
    if confirmations:
        raise ValueError(f'record directories under {CONFIRM_DIR}/compare, the confirmation compare output of a short '
                         f'rerun, which is never a count of record: {", ".join(confirmations)}')
    return {key: Path(directory) for key, directory in records.items()}


def check_short_records(entries: list[RerunEntry], records: Mapping[str, Path]) -> None:
    lacking = sorted(entry.record_key for entry in entries if entry.record_key not in records)
    if lacking:
        raise ValueError(f'--short needs a count of record for every selected generation; none for '
                         f'{", ".join(lacking)}: add each to the --records map as a compare/<class_name>-<generation> '
                         f'directory of a long rerun (rerun without --short), or select only generations that have one '
                         f'with --class')


def check_generated(entries: list[RerunEntry], generated: Path) -> None:
    absent = [str(generated / entry.name / MANIFEST_FILE) for entry in entries
              if not (generated / entry.name / MANIFEST_FILE).is_file()]
    if absent:
        raise ValueError(f'--generated holds no manifest for every selected generation: {", ".join(absent)} missing')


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


def gameplay_run(document: dict, log: Path, out: Path) -> tuple[dict, str | None]:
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
    gameplay_stage = stages.get('gameplay') or {}
    phases['gameplay'] = gameplay_stage.get('seconds')
    if data.get('seconds') is not None:
        phases['verify_overhead'] = round(phases['verify'] - data['seconds'], 3)
    summary = gameplay_stage.get('summary') or {}
    if 'returncode' not in summary:
        raise RerunStop(f"VERIFY ALL: {status}: the gameplay stage is {gameplay_stage.get('status')} "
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
    issue = None
    if summary.get('batch_failures'):
        issue = f'gameplay batch failures ({log})'
    elif status != 'PASSED' or gameplay_stage.get('status') != 'passed':
        issue = f"VERIFY ALL: {status}, gameplay stage {gameplay_stage.get('status')} ({log})"
    return summary, issue


def diff_counts(changes: list) -> dict:
    listed = [change for change in changes if change.listed]
    return {'changes': len(changes), 'listed': len(listed),
            'unintended': sum(not change.intended for change in listed),
            'significant': sum(change.significant for change in changes),
            'added': sum(change.kind == ADDED for change in changes),
            'removed': sum(change.kind == REMOVED for change in changes)}


def family_category(family: dict) -> str:
    return category(FamilyScreen(**family))


def entry_state(result: dict) -> str:
    families = (result.get('screen') or {}).get('families', [])
    if result['missing'] or result['failed_cases']:
        return INCOMPLETE
    if any(family['reason'] in CASE_REASONS or family_category(family) == UNJUDGED for family in families):
        return INCOMPLETE
    if result['record'] is None:
        return NO_RECORD
    if result['diff']['unintended'] or any(family_category(family) == CONFIRMED for family in families):
        return REVIEW
    return CLEAN


def tool_log(out: Path, step: str, entry: RerunEntry) -> Path:
    return out / 'logs' / f'{step}-{entry.name}.log'


def generate_unit(entry: RerunEntry, context: dict):
    out, options, runner = context['out'], context['options'], context['runner']
    return lambda: runner([*cycle.tool(options.worktree), 'generate', '--class', str(entry.class_id),
                           *entry.arguments, '--out', str(out / 'generated' / entry.name)],
                          options.worktree / cycle.CONFORMANCE, tool_log(out, 'generate', entry))


def compare_unit(entry: RerunEntry, context: dict, manifest: Path | None = None, out: Path | None = None,
                 results: Path | None = None, log: Path | None = None):
    root, options, runner, clock = context['out'], context['options'], context['runner'], context['clock']
    manifest = manifest or root / 'generated' / entry.name / MANIFEST_FILE
    out = out or root / 'compare' / entry.name
    results = results or root / 'verify-all'
    log = log or tool_log(root, 'compare', entry)

    def unit() -> tuple[int, float]:
        started = clock()
        code = runner([*cycle.tool(options.worktree), 'compare', '--manifest', str(manifest), '--results',
                       str(results), '--out', str(out), '--build', context['build']],
                      options.worktree / cycle.CONFORMANCE, log)
        return code, round(clock() - started, 3)
    return unit


def unjudged_screen(block: dict, why: str) -> dict:
    families = [FamilyScreen(label, family['check'], family['kept'], family['parts'], UNJUDGED, None, None, None,
                             UNJUDGED, family['kept_trials'], family['target'])
                for label, family in block['families'].items()]
    return {'screened': len(block['families']), 'not_screened': len(block['unchanged']),
            'families': [asdict(family) for family in families],
            'not_judged': {family.label: why for family in families}}


def screen_record(manifest: dict, record: Path, compare_out: Path, problem_keys: set) -> tuple[list, dict]:
    before_header, before = read_verdicts(record)
    after_header, after = read_verdicts(compare_out)
    if before_header['class_id'] != after_header['class_id']:
        raise ValueError(f'class {before_header["class_id"]} before, class {after_header["class_id"]} after')
    block = manifest[SHORT_KEY]
    problems = {label: len(set(family['keys']) & problem_keys) for label, family in block['families'].items()}
    families, changes = screen_verdicts(manifest, before, after, problems)
    write_screen(families, compare_out)
    return changes, {'screened': len(block['families']), 'not_screened': len(block['unchanged']),
                     'families': [asdict(family) for family in families], 'not_judged': {}}


def judge(entry: RerunEntry, manifest: dict, record: Path | None, failed: set, context: dict,
          compared: tuple[int, float]) -> dict:
    out, clock, phases = context['out'], context['clock'], context['phases']
    compare_out = out / 'compare' / entry.name
    results = out / 'verify-all'
    log = tool_log(out, 'compare', entry)
    block = manifest.get(SHORT_KEY)
    screened = {key for family in (block or {}).get('families', {}).values() for key in family['keys']}
    keys = {scenario['key'] for scenario in manifest['scenarios'] if scenario.get('file')}
    result = {'class_id': entry.class_id, 'class_name': entry.class_name, 'generation': entry.generation,
              'scenarios': len(keys), 'failed_cases': len((keys - screened) & failed), 'missing': 0, 'state': None,
              'reason': None, 'record': None if record is None else str(record), 'compare': str(compare_out),
              'compare_exit': None, 'compare_seconds': None, 'verdicts': {}, 'diff': None}
    if block is not None:
        result['screen'] = unjudged_screen(block, COMPARE_ERROR)
    code, result['compare_seconds'] = compared
    result['compare_exit'] = code
    if code != 0:
        result.update(state=ERROR, reason=f'compare exited {code} ({log})')
        return result
    try:
        missing = load_runs(manifest, results)[1]
        result['missing'] = sum(key not in screened for key in missing)
        result['verdicts'] = dict(sorted(Counter(verdict.status for verdict in read_verdicts(compare_out)[1]).items()))
        if record is not None:
            with timed(phases, 'diff', clock):
                if block is None:
                    changes = diff_directories(record, compare_out, set())
                else:
                    changes, result['screen'] = screen_record(manifest, record, compare_out, failed | set(missing))
                write_impact(changes, set(), record, compare_out, compare_out)
            result['diff'] = diff_counts(changes)
    except (ScenarioDrift, ValueError) as error:
        reason = f'scenario drift, no verdict: {error}' if isinstance(error, ScenarioDrift) else str(error)
        result.update(state=ERROR, reason=reason)
        if block is not None:
            result['screen'] = unjudged_screen(block, JUDGEMENT_ERROR)
        return result
    result['state'] = entry_state(result)
    return result


def run_status(entries: list[dict], gameplay_issue: str | None) -> tuple[str, str | None]:
    errors = [f"{entry['class_name']}-{entry['generation']}" for entry in entries if entry['state'] == ERROR]
    if errors:
        return FAILED, f'error in {", ".join(errors)}'
    others = [f"{entry['class_name']}-{entry['generation']} {entry['state']}" for entry in entries
              if entry['state'] != CLEAN]
    if gameplay_issue:
        others.append(gameplay_issue)
    if others:
        return REVIEW, ', '.join(others)
    return CLEAN, None


def write_manifest(manifest: dict, path: Path) -> Path:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(manifest, indent=2) + '\n', encoding='utf-8')
    return path


def family_problems(manifest: dict, label: str, problem_keys: set) -> int:
    return len({scenario['key'] for scenario in family_entries(manifest).get(label, [])} & problem_keys)


def confirmation_verdicts(families: list[dict], manifest: dict, paths: tuple[Path, ...], failed: set) -> dict:
    confirming, results, record, compared = paths
    try:
        problem_keys = failed | set(load_runs(confirming, results)[1])
        before, after = read_verdicts(record)[1], read_verdicts(compared)[1]
        verdicts = {}
        for family in families:
            problems = family_problems(manifest, family['label'], problem_keys)
            labels = family_labels(manifest, family['label'])
            result = confirmation(before, after, labels, problems)
            why = (CONFIRM_PARTS if problems else CONFIRM_SHIFT if any(verdict.label in labels for verdict in after)
                   else NO_FAMILY_VERDICT)
            verdicts[family['label']] = result, why
        return verdicts
    except ValueError:
        return {family['label']: (UNJUDGED, COMPARE_ERROR) for family in families}


def judge_confirmation(families: list[dict], not_judged: dict, manifest: dict, code: int, paths: tuple[Path, ...],
                       failed: set) -> None:
    verdicts = (confirmation_verdicts(families, manifest, paths, failed) if code == 0 else
                {family['label']: (UNJUDGED, COMPARE_ERROR) for family in families})
    for family in families:
        family['confirmation'], why = verdicts[family['label']]
        if family['confirmation'] == UNJUDGED:
            not_judged[family['label']] = why


def confirm(document: dict, entries: list[RerunEntry], manifests: dict, records: dict,
            context: dict) -> tuple[str | None, set[str]]:
    out, options, runner, clock = context['out'], context['options'], context['runner'], context['clock']
    screens = {entry.name: result['screen'] for entry, result in zip(entries, document['entries'])
               if result['state'] != ERROR}
    flagged = {name: [family for family in screen['families'] if family['state'] == FLAGGED]
               for name, screen in screens.items()}
    chosen = [entry for entry in entries if flagged.get(entry.name)]
    if not chosen:
        return None, set()

    def write_confirmation_screen(name: str) -> None:
        write_screen([FamilyScreen(**family) for family in screens[name]['families']], out / 'compare' / name)

    root = out / CONFIRM_DIR
    sub = {'cases': 0, 'seconds': None, 'phases': dict.fromkeys(CONFIRM_PHASES), 'verify': None, 'gameplay': None,
           'machine': None}
    document['short']['confirm'] = sub
    started = clock()
    try:
        confirming = {}
        for entry in chosen:
            labels = set().union(*(family_labels(manifests[entry.name], family['label'])
                                   for family in flagged[entry.name]))
            confirming[entry.name] = confirm_manifest(manifests[entry.name], labels)
            write_manifest(confirming[entry.name], root / entry.name / MANIFEST_FILE)
        files = scenario_files(chosen, confirming, context['generated'])
        sub['cases'] = len(files)
        (root / SCENARIO_LIST).write_text('\n'.join(['--scenario', *files]) + '\n', encoding='utf-8')
        log = out / 'logs' / 'confirm-verify.log'
        with timed(sub['phases'], 'verify', clock):
            code = runner(verify_command(options, root), options.worktree, log)
        sub['verify'] = {'exit': code, 'status': None, 'report': None}
        summary, issue = gameplay_run(sub, log, root)
        if sub['gameplay']['binary_sha256'] != context['build']:
            raise RerunStop(f"the confirmation ran worldserver {sub['gameplay']['binary_sha256']}, not "
                            f"{context['build']} of the short run ({log})")
        failed = set(summary.get('failed_cases') or [])
        units = [compare_unit(entry, context, root / entry.name / MANIFEST_FILE, root / 'compare' / entry.name,
                              root / 'verify-all', out / 'logs' / f'compare-confirm-{entry.name}.log')
                 for entry in chosen]
        with timed(sub['phases'], 'compare', clock):
            compared = concurrently(units, options.tool_jobs or default_tool_jobs(len(chosen)))
        for entry, (code, _) in zip(chosen, compared):
            judge_confirmation(flagged[entry.name], screens[entry.name]['not_judged'], manifests[entry.name], code,
                               (confirming[entry.name], root / 'verify-all', records[entry.record_key],
                                root / 'compare' / entry.name), failed)
            write_confirmation_screen(entry.name)
        if issue and (not failed or summary.get('batch_failures')):
            return issue, {entry.name for entry in chosen}
        return issue, set()
    finally:
        sub['seconds'] = round(clock() - started, 3)
        for entry in chosen:
            pending = [family for family in flagged[entry.name] if family['confirmation'] is None]
            for family in pending:
                family['confirmation'] = UNJUDGED
                screens[entry.name]['not_judged'][family['label']] = CONFIRM_STOPPED
            if pending:
                write_confirmation_screen(entry.name)


def short_counts(entries: list[dict]) -> dict:
    screens = [entry['screen'] for entry in entries if entry.get('screen')]
    families = [family for screen in screens for family in screen['families']]
    kinds = [family_category(family) for family in families]
    unconfirmed = [family for family, kind in zip(families, kinds) if kind == NOT_CONFIRMED]
    not_screened = sum(screen['not_screened'] for screen in screens)
    return {'families': len(families) + not_screened, 'nothing_flagged': kinds.count(NOTHING_FLAGGED),
            'confirmed': kinds.count(CONFIRMED), 'not_confirmed': len(unconfirmed),
            'case_failures_not_reproduced': sum(family['reason'] in CASE_REASONS for family in unconfirmed),
            'void_checks_not_reproduced': sum(family['reason'] in VOID_REASONS for family in unconfirmed),
            'not_judged': kinds.count(UNJUDGED), 'not_screened': not_screened}


def execute(document: dict, entries: list[RerunEntry], records: dict, context: dict) -> None:
    out, options, runner, clock = context['out'], context['options'], context['runner'], context['clock']
    phases = document['phases']
    generated = Path(options.generated).absolute() if options.generated else out / 'generated'
    context['generated'] = generated
    jobs = options.tool_jobs or default_tool_jobs(len(entries))
    if options.generated is None:
        with timed(phases, 'generate', clock):
            codes = concurrently([generate_unit(entry, context) for entry in entries], jobs,
                                 stops=lambda code: code != 0)
            for entry, code in zip(entries, codes):
                if code not in (0, None):
                    raise RerunStop(f'generate {entry.name} exited {code} ({tool_log(out, "generate", entry)})')
    manifests = {entry.name: json.loads((generated / entry.name / MANIFEST_FILE).read_text(encoding='utf-8'))
                 for entry in entries}
    judged = manifests
    if options.short:
        judged = {entry.name: short_manifest(manifests[entry.name]) for entry in entries}
        for entry in entries:
            write_manifest(judged[entry.name], out / SHORT_DIR / entry.name / MANIFEST_FILE)
    files = scenario_files(entries, judged, generated)
    document['cases'] = len(files)
    (out / SCENARIO_LIST).write_text('\n'.join(['--scenario', *files]) + '\n', encoding='utf-8')
    log = out / 'logs' / 'verify.log'
    with timed(phases, 'verify', clock):
        code = runner(verify_command(options, out), options.worktree, log)
    document['verify'] = {'exit': code, 'status': None, 'report': None}
    summary, gameplay_issue = gameplay_run(document, log, out)
    if phases['gameplay'] and files:
        document['minutes_per_1000_cases'] = round(phases['gameplay'] / 60 / len(files) * 1000, 2)
    failed = set(summary.get('failed_cases') or [])
    context['build'] = document['gameplay']['binary_sha256']
    if options.short:
        for entry in entries:
            compare_out = out / 'compare' / entry.name
            compare_out.mkdir(parents=True, exist_ok=True)
            (compare_out / SHORT_MARKER).touch()
    units = [compare_unit(entry, context, out / SHORT_DIR / entry.name / MANIFEST_FILE if options.short else None)
             for entry in entries]
    with timed(phases, 'compare', clock):
        compared = concurrently(units, jobs)
    for entry, result in zip(entries, compared):
        document['entries'].append(judge(entry, judged[entry.name], records.get(entry.record_key), failed,
                                         context, result))
    confirm_issue, affected = None, set()
    if options.short:
        document['short'] = {'budget': SHORT_BUDGET, 'confirm': None}
        try:
            confirm_issue, affected = confirm(document, entries, manifests, records, context)
        finally:
            for result in document['entries']:
                if result['state'] != ERROR:
                    result['state'] = entry_state(result)
            document['short'] = {'budget': SHORT_BUDGET, **short_counts(document['entries']),
                                 'confirm': document['short']['confirm']}
    batch_issue = gameplay_issue if not failed or summary.get('batch_failures') else None
    for entry, result in zip(entries, document['entries']):
        issue = batch_issue or (confirm_issue if entry.name in affected else None)
        if result['state'] == CLEAN and issue:
            result.update(state=INCOMPLETE, reason=issue)
    document['status'], document['reason'] = run_status(document['entries'], gameplay_issue or confirm_issue)


def rerun(options: RerunOptions, runner=cycle.run_logged, clock=time.monotonic) -> dict:
    from snapshots import FINISHED_CLASSES
    entries = rerun_entries(options.class_ids)
    records = check_records(options.records)
    if options.short:
        check_short_records(entries, records)
    elif options.generated is not None:
        raise ValueError('--generated needs --short')
    check_tool_jobs(options.tool_jobs)
    out = Path(options.out).absolute()
    check_output(out)
    if options.generated is not None:
        check_generated(entries, Path(options.generated).absolute())
    started = clock()
    document = {'schema': RERUN_SCHEMA, 'status': FAILED, 'reason': None, 'head': cycle.head_sha(options.worktree),
                'started_utc': datetime.now(timezone.utc).isoformat(timespec='seconds'), 'seconds': None,
                'finished_classes': len(FINISHED_CLASSES), 'selected': [entry.name for entry in entries], 'cases': 0,
                'minutes_per_1000_cases': None, 'phases': dict.fromkeys(PHASES), 'gameplay': None, 'machine': None,
                'verify': None, 'entries': []}
    if options.short:
        document['short'] = None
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


def screen_suffix(entry: dict) -> str:
    screen = entry['screen']
    if entry['state'] == ERROR:
        whys = ', '.join(sorted(set(screen['not_judged'].values())))
        because = f' ({whys})' if whys else ''
        return (f"; {screen['screened']} screened families could not be judged{because}; "
                f"{screen['not_screened']} not screened")
    kinds = [family_category(family) for family in screen['families']]
    return (f"; {screen['screened']} screened, {len(kinds) - kinds.count(NOTHING_FLAGGED)} flagged: "
            f"{kinds.count(CONFIRMED)} confirmed, {kinds.count(NOT_CONFIRMED)} not confirmed, "
            f"{kinds.count(UNJUDGED)} could not be judged; {screen['not_screened']} not screened")


def entry_line(entry: dict) -> str:
    unintended = entry['diff']['unintended'] if entry['diff'] else 0
    suffix = screen_suffix(entry) if entry.get('screen') else ''
    return (f"{entry['class_name']}-{entry['generation']}: {entry['state']} ({entry['scenarios']} scenarios, "
            f"{unintended} unintended, {entry['missing']} missing{suffix})")


def note_text(family: dict, screen: dict) -> str | None:
    kind = family_category(family)
    if kind == UNJUDGED:
        return f"could not be judged ({screen['not_judged'][family['label']]})"
    if kind == NOT_CONFIRMED and family['reason'] in CASE_REASONS:
        return 'case failure not reproduced in the long form, generation incomplete'
    if kind == NOT_CONFIRMED and family['reason'] in VOID_REASONS:
        return 'void check not reproduced in the long form'
    return None


def note_lines(entries: list[dict]) -> list[str]:
    notes = [(entry, family, note_text(family, entry['screen'])) for entry in entries if entry.get('screen')
             for family in entry['screen']['families']]
    return [f"note: {entry['class_name']}-{entry['generation']} {family['label']}: {text}"
            for entry, family, text in notes if text]


def short_line(short: dict) -> str:
    tail = f"confirmation {short['confirm']['cases']} cases" if short['confirm'] else 'no confirmation run'
    return (f"SHORT: {short['families']} rate families: {short['nothing_flagged']} nothing flagged, "
            f"{short['confirmed']} flagged and confirmed, {short['not_confirmed']} flagged and not confirmed "
            f"({short['case_failures_not_reproduced']} case failures, {short['void_checks_not_reproduced']} void "
            f"checks), {short['not_judged']} could not be judged, {short['not_screened']} not screened (long form run "
            f"instead); {tail}")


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
    rerunning.add_argument('--short', action='store_true',
                           help=f'keep about {SHORT_BUDGET} trials per screened rate family, more for proc families '
                                'stating less than 15%%, judge them against the count of record and rerun each flagged '
                                'family in its long form; needs a record for every selected generation')
    rerunning.add_argument('--generated', type=Path,
                           help='with --short, a directory of <class_name>-<generation>/manifest.json to run instead '
                                'of generating')
    return {'rerun': rerun_command}


def rerun_command(args) -> int:
    try:
        records = load_records(args.records) if args.records else {}
        options = RerunOptions(args.out or default_output(REPOSITORY), REPOSITORY, tuple(args.class_ids or ()),
                               records, args.gameplay_jobs, args.gameplay_db_workers, args.settings, args.tool_jobs,
                               args.short, args.generated)
        document = rerun(options)
    except (OSError, ValueError) as error:
        print(f'rerun: {error}', file=sys.stderr)
        return RERUN_EXITS[FAILED]
    for entry in document['entries']:
        print(entry_line(entry))
    for line in note_lines(document['entries']):
        print(line)
    if document.get('short'):
        print(short_line(document['short']))
    if document['reason']:
        print(f"reason: {document['reason']}")
    print(f"RERUN: {document['status'].upper()} {Path(options.out) / RERUN_FILE} {document['seconds']} s, "
          f"{document['cases']} cases, {document['minutes_per_1000_cases']} min per 1000 cases")
    return RERUN_EXITS[document['status']]
