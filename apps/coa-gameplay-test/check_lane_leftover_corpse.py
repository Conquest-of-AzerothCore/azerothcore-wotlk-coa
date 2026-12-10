import json
from pathlib import Path
import sys

FLAY_CORPSE = 801042
SPELL_FAILED_BAD_TARGETS = 12


def completed(folder):
    result = json.loads((folder / 'result.json').read_text())
    summary = json.loads((folder / 'summary.json').read_text())
    scenario = json.loads((folder / 'scenario.json').read_text())
    if result['status'] != 'passed' or summary['status'] != 'passed':
        raise ValueError('Both completed lane corpse scenarios are required')
    readings = {scenario['steps'][int(record['index'])].get('metric'): int(record['actual'])
                for record in result['steps'] if 'actual' in record}
    return result, readings


def check(folders):
    if len(folders) != 2:
        raise ValueError('The ordered producer and consumer bundles are required')
    (producer, died), (consumer, flayed) = [completed(folder) for folder in folders]
    if producer['batch_id'] != consumer['batch_id'] or producer['phase_mask'] != consumer['phase_mask']:
        raise ValueError('The consumer must reuse the producer phase in the same batch')
    if int(producer['sequence']) >= int(consumer['sequence']):
        raise ValueError('The producer must complete before the consumer starts')
    if died.get('alive') != 0:
        raise ValueError('The producer must end its case with a dead actor')
    if flayed.get('cast_failure') != SPELL_FAILED_BAD_TARGETS or flayed.get('spell_energize_total') != 0:
        raise ValueError(f'Flay Corpse {FLAY_CORPSE} in the reused phase: cast result {flayed.get("cast_failure")}, '
                         f'Rage {flayed.get("spell_energize_total")}')
    print('Dead producer actor left no flayable corpse; same lane phase reused')


if __name__ == '__main__':
    check([Path(value) for value in sys.argv[1:]])
