import json
import sys
from pathlib import Path


def check(folder):
    result = json.loads((folder / 'result.json').read_text(encoding='utf-8'))
    summary = json.loads((folder / 'summary.json').read_text(encoding='utf-8'))
    scenario = json.loads((folder / 'scenario.json').read_text(encoding='utf-8'))
    if result['status'] != 'passed' or summary['status'] != 'passed':
        raise ValueError('A completed native scenario is required')
    values = {scenario['steps'][int(step['index'])]['save_as']: float(step['actual'])
              for step in result['steps'] if step['action'] == 'snapshot'}
    picks = values['picks']
    helpers = [values[f'helper_{number}'] for number in range(1, 4)]
    if picks <= 0:
        raise ValueError('The random pick never fired')
    if sum(helpers) != picks:
        raise ValueError(f'{sum(helpers):g} helper casts for {picks:g} picks; each pick casts exactly one helper')
    print(f'{picks:g} picks cast {sum(helpers):g} helpers: ' + ', '.join(f'{count:g}' for count in helpers))


if __name__ == '__main__':
    check(Path(sys.argv[1]))
