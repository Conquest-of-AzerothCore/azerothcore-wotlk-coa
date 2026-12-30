import json
import sys
from pathlib import Path

WONKA_MODELS = {137654, 137655, 137656, 137657, 138758, 138759}
RIDERS = {'friend', 'stranger'}


def check(folder):
    result = json.loads((folder / 'result.json').read_text(encoding='utf-8'))
    summary = json.loads((folder / 'summary.json').read_text(encoding='utf-8'))
    if result['status'] != 'passed' or summary['status'] != 'passed':
        raise ValueError('A completed native scenario is required')
    models = {step['actor']: int(float(step['actual'])) for step in result['steps']
              if step.get('metric') == 'mount_display_id' and 'expected_min' in step}
    if set(models) != RIDERS:
        raise ValueError(f'Random mount models of {sorted(models)}, expected those of {sorted(RIDERS)}')
    for rider, model in sorted(models.items()):
        if model not in WONKA_MODELS:
            raise ValueError(f'{rider}: model {model} is not one of the six wonkas')
        print(f'{rider}: wonka model {model}')


if __name__ == '__main__':
    check(Path(sys.argv[1]))
