CLI_DESCRIPTION = """Enforce the pending-SQL boundary (CI exceptions require the sql-change-authorized PR label)
and keep added SQL and C++ lines out of the reserved id ranges in .agents/rules/reserved-id-ranges.md."""

import argparse
import json
from pathlib import Path
import re
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[1]
RESERVED_ID_RANGES = ((9423000, 9423999), (9429002, 9429099), (9584000, 9599999), (9999873, 9999875))
RESERVED_ID_OWNERS = frozenset({
    'data/sql/updates/pending_db_world/zzzz_rev_20270101_00_coa_backported_mounts.sql',
    'data/sql/updates/pending_db_world/zzzz_rev_20270101_01_coa_backported_mounts_dbc_tables.sql',
    'data/sql/updates/pending_db_world/zzzz_rev_20270101_02_coa_new_models_gallery.sql',
})
RESERVED_ID_SUFFIXES = ('.sql', '.cpp', '.h')
INTEGER = re.compile(r'(?<![\w.])(\d+)[uUlL]*(?![\w.])')
HUNK = re.compile(r'^@@ -\S+ \+(\d+)')


def violations(paths, allow_historical_sql=False):
    return [path for path in paths if path.lower().endswith('.sql') and not allow_historical_sql
            and not re.match(r'^data/sql/updates/pending_db_[^/]+/[^/]+\.sql$', path)]


def run_git(root, *args):
    return subprocess.run(['git', *args], cwd=root, check=True, capture_output=True).stdout


def changed_paths(base, root=ROOT):
    paths = set(run_git(root, 'diff', '--name-only', '--no-renames', '-z', base, '--').decode().split('\0'))
    paths.update(run_git(root, 'ls-files', '--others', '--exclude-standard', '-z').decode().split('\0'))
    return sorted(paths - {''})


def reserved_ids(lines):
    return [{'path': path, 'line': number, 'id': int(token)}
            for path, number, text in lines if path not in RESERVED_ID_OWNERS
            for token in INTEGER.findall(text)
            if any(low <= int(token) <= high for low, high in RESERVED_ID_RANGES)]


def added_lines(base, root=ROOT):
    patterns = [f'*{suffix}' for suffix in RESERVED_ID_SUFFIXES]
    diff = run_git(root, 'diff', '-U0', '--no-renames', '--no-color', '--no-ext-diff', base, '--', *patterns)
    path, number, header = None, 0, False
    for line in diff.decode('utf-8', errors='replace').splitlines():
        if line.startswith('diff --git '):
            path, header = None, True
        elif header and line.startswith('+++ '):
            path = line[6:] if line.startswith('+++ b/') else None
        elif HUNK.match(line):
            number, header = int(HUNK.match(line).group(1)), False
        elif not header and path and line.startswith('+'):
            yield path, number, line[1:]
            number += 1
    untracked = run_git(root, 'ls-files', '--others', '--exclude-standard', '-z', '--', *patterns).decode()
    for name in filter(None, untracked.split('\0')):
        text = (Path(root) / name).read_text(encoding='utf-8', errors='replace')
        yield from ((name, number, line) for number, line in enumerate(text.splitlines(), 1))


def main(argv=None):
    parser = argparse.ArgumentParser(description=CLI_DESCRIPTION)
    parser.add_argument('--base', default='HEAD')
    parser.add_argument('--allow-historical-sql', action='store_true',
                        help='Use only for a task explicitly authorizing SQL outside pending updates')
    args = parser.parse_args(argv)
    try:
        paths = changed_paths(args.base)
        rejected = violations(paths, args.allow_historical_sql)
        reserved = reserved_ids(added_lines(args.base))
        print(json.dumps({'changed_files': len(paths), 'sql_outside_pending': rejected,
                          'authorized_exception': args.allow_historical_sql,
                          'reserved_ids': reserved}, indent=2))
        if reserved:
            print('Added lines use ids reserved by .agents/rules/reserved-id-ranges.md; pick ids outside them',
                  file=sys.stderr)
        return int(bool(rejected or reserved))
    except subprocess.CalledProcessError:
        print('Cannot resolve the comparison base; fetch it before checking change boundaries', file=sys.stderr)
        return 1


if __name__ == '__main__':
    sys.exit(main())
