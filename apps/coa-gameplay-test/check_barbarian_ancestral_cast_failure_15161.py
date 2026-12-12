import json
import sys
from pathlib import Path

EXPECTED_FAILURES = [
    ('b', 1, 801782, 27),
    ('b', 3, 500918, 27),
    ('b', 4, 500918, 63),
]


def check(folder):
    result = json.loads((folder / 'result.json').read_text(encoding='utf-8'))
    summary = json.loads((folder / 'summary.json').read_text(encoding='utf-8'))
    if result['status'] != 'passed' or summary['status'] != 'passed':
        raise ValueError('A completed native scenario is required')
    recorded = [
        (entry['actor'], int(entry['cast_count']), int(entry['spell']), int(entry['reason']))
        for entry in result.get('cast_failures', [])
    ]
    if recorded != EXPECTED_FAILURES:
        raise ValueError(f'Unexpected cast_failures: got {recorded}, expected {EXPECTED_FAILURES}')
    print(f'Verified {len(recorded)} SMSG_CAST_FAILED responses with matching cast_count: {recorded}')


if __name__ == '__main__':
    check(Path(sys.argv[1]))
