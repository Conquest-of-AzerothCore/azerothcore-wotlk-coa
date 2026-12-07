from types import SimpleNamespace
import unittest

from compare import judge_proc_energize
from procs import energize_expectations, energize_labels, energize_steps

GRAFTBOLTS_PROC = 560785
GRAFTBOLTS = 808008
MANA = 0
PET_MAX_MANA = 1620
CASTER_MAX_MANA = 4000
SOURCE = '808008 Effect[2] ENERGIZE_PCT 15%'


def entry(**amount) -> dict:
    return {'aura': GRAFTBOLTS_PROC, 'proc_spell': GRAFTBOLTS,
            'energize_amounts': [{'power': MANA, 'percent_of_max': 15, 'source': SOURCE, **amount}]}


def run_of(values: dict, key: str = 'part-1'):
    return SimpleNamespace(values=values, key=key, status='completed', message='')


class PetEnergizeStepTests(unittest.TestCase):
    def test_a_pet_recipient_reads_the_pet_energize_and_the_pet_maximum(self):
        steps = energize_steps(entry(recipient='pet'))
        self.assertEqual([step['metric'] for step in steps],
                         ['spell_energize_total', 'spell_energize_count', 'pet_max_power'])
        self.assertEqual([step.get('pet') for step in steps], [True, True, None])
        self.assertTrue(all(step['power'] == MANA for step in steps))

    def test_without_a_recipient_the_caster_reads_are_unchanged(self):
        steps = energize_steps(entry())
        self.assertEqual([step['metric'] for step in steps],
                         ['spell_energize_total', 'spell_energize_count', 'max_power'])
        self.assertFalse(any('pet' in step for step in steps))

    def test_the_rule_names_the_pet_recipient(self):
        [expectation] = energize_expectations(entry(recipient='pet'), 1, 1)
        self.assertEqual(expectation.displayed, "15% of the pet's maximum")
        self.assertIn("cast by the caster's pet", expectation.rule)
        [plain] = energize_expectations(entry(), 1, 1)
        self.assertNotIn('pet', plain.rule)

    def test_another_recipient_is_refused(self):
        for recipient in ('ally', 'target', True):
            with self.subTest(recipient=recipient), self.assertRaises(ValueError):
                energize_expectations(entry(recipient=recipient), 1, 1)


class PetEnergizeJudgeTests(unittest.TestCase):
    def judged(self, each: int, count: int = 4749, maximum: int = PET_MAX_MANA):
        [expectation] = energize_expectations(entry(recipient='pet'), 1, 1)
        labels = energize_labels(GRAFTBOLTS_PROC, MANA)
        run = run_of({labels['total']: each * count, labels['count']: count, labels['max_power']: maximum})
        return judge_proc_energize([({'key': 'part-1'}, run, expectation)])

    def test_seeded_fifteen_percent_of_the_pet_maximum_is_ok(self):
        verdict = self.judged(243)
        self.assertEqual((verdict.status, verdict.measured, verdict.expected), ('ok', 243.0, 243.0))

    def test_mutant_of_fifteen_percent_of_the_caster_maximum_alerts(self):
        self.assertEqual(self.judged(CASTER_MAX_MANA * 15 // 100).status, 'alert')

    def test_mutant_of_another_percent_alerts(self):
        self.assertEqual(self.judged(PET_MAX_MANA * 10 // 100).status, 'alert')

    def test_no_pet_energize_is_unmeasured(self):
        self.assertEqual(self.judged(243, count=0).status, 'unmeasured')


if __name__ == '__main__':
    unittest.main()
