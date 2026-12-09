import json
import re
from pathlib import Path
import sys

MAX_AFFECTED_TARGETS = 5
EXPLICIT_TARGETS = ('a1', 'a17', 'a16')
ALIVE = re.compile(r'^cast (\d) alive (a\d+)$')


def check(directory):
    summary = json.loads((directory / 'summary.json').read_text(encoding='utf-8'))
    result = json.loads((directory / 'result.json').read_text(encoding='utf-8'))
    if summary['status'] != 'passed' or result['status'] != 'passed':
        raise ValueError('The native scenario must pass before checking the Defibrillate target cap')
    alive = {}
    for step in result['steps']:
        match = ALIVE.match(step.get('label', ''))
        if match and 'actual' in step:
            alive.setdefault(int(match.group(1)), {})[match.group(2)] = int(float(step['actual']))
    if sorted(alive) != list(range(1, len(EXPLICIT_TARGETS) + 1)):
        raise ValueError(f'Expected alive readings after casts 1..{len(EXPLICIT_TARGETS)}, got {sorted(alive)}')
    allies = sorted(alive[1])
    before = {ally: 0 for ally in allies}
    for cast, target in enumerate(EXPLICIT_TARGETS, 1):
        after = alive[cast]
        if sorted(after) != allies:
            raise ValueError(f'Cast {cast} reads {len(after)} allies, not {len(allies)}')
        if any(before[ally] and not after[ally] for ally in allies):
            raise ValueError(f'Cast {cast}: an ally raised earlier reads dead')
        dead = sum(1 for ally in allies if not before[ally])
        raised = sum(1 for ally in allies if after[ally] and not before[ally])
        print(f'cast {cast} at {target}: {dead} dead before, {raised} raised')
        if raised != min(MAX_AFFECTED_TARGETS, dead):
            raise ValueError(f'Cast {cast} raised {raised} dead allies, expected {min(MAX_AFFECTED_TARGETS, dead)}')
        if not before[target] and not after[target]:
            raise ValueError(f'Cast {cast} left its dead explicit target {target} dead')
        before = after


if __name__ == '__main__':
    if len(sys.argv) != 2:
        raise SystemExit('Usage: python apps/coa-gameplay-test/check_tinker_defibrillate_cap.py <run-directory>')
    check(Path(sys.argv[1]))
