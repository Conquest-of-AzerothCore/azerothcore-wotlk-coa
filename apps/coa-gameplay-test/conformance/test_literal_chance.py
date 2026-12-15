import unittest

from compare import DbcTooltips, Verdict, stated_chance
from procs import PROC_CHECK, proc_chance
from profile import DBC_DIR, base_steps, load_class_file
from values import Expectation

PRIMALIST_CLASS_ID = 31
TERRASMASH = 706220


def terrasmash(class_file: dict, **changes) -> dict:
    entry = next(entry for entry in class_file['procs'] if entry['aura'] == TERRASMASH)
    return {**entry, **changes}


def judged_chance(class_file: dict, displayed: str):
    from test_behaviours import FakeRun
    expectation = Expectation(f'{TERRASMASH} proc_rate', PROC_CHECK, TERRASMASH, TERRASMASH, None, displayed, '',
                              {'chance_pct': 60.0})
    values = {step['label']: 0.0 for step in base_steps(class_file) if step.get('action') == 'assert'}
    base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'key', expectation.spell_id,
                   expectation.rank_id, expectation.check)
    return stated_chance({'class_file': class_file}, FakeRun(values), expectation,
                         DbcTooltips(DBC_DIR, class_file), base, 0.6)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class LiteralChanceTest(unittest.TestCase):
    def setUp(self):
        self.primalist = load_class_file(PRIMALIST_CLASS_ID)

    def test_a_literal_chance_the_streamed_tooltip_prints_is_the_expected_chance(self):
        self.assertEqual(proc_chance(self.primalist, terrasmash(self.primalist)), 60.0)

    def test_a_literal_chance_the_tooltip_does_not_print_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'shows no literal chance 45%'):
            proc_chance(self.primalist, terrasmash(self.primalist, chance_token='45%'))

    def test_a_literal_chance_that_only_ends_the_printed_number_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'shows no literal chance 0%'):
            proc_chance(self.primalist, terrasmash(self.primalist, chance_token='0%'))

    def test_the_replaced_token_is_no_longer_read(self):
        with self.assertRaisesRegex(ValueError, r'shows no chance token \$h'):
            proc_chance(self.primalist, terrasmash(self.primalist, chance_token='$h'))

    def test_the_judge_reads_the_literal_chance_as_the_generator_does(self):
        self.assertEqual(judged_chance(self.primalist, '60%'), 60.0)

    def test_the_judge_alerts_on_a_literal_chance_the_tooltip_does_not_print(self):
        verdict = judged_chance(self.primalist, '45%')
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('no longer shows the chance token 45%', verdict.explanation)


if __name__ == '__main__':
    unittest.main()
