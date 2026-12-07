import unittest

from compare import DbcTooltips, Verdict, banded_rate, rate_judgement, stated_chance
from procs import certain_trials, proc_plan, proc_scenario
from profile import DBC_DIR, base_steps
from test_chance_modifier_points import FIRE_ENGRAVING, class_file_with, plain_entry

ZENITH = 712389


def capped_entry() -> dict:
    entry = plain_entry(FIRE_ENGRAVING)
    return {**entry, 'attempt_auras': [*entry.get('attempt_auras', []),
                                       {'spell': ZENITH, 'stacks': 1, 'source': 'held Zenith'}],
            'chance_modifiers': [[ZENITH, ZENITH, 0]]}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ChanceModifierCapTests(unittest.TestCase):
    def test_thirty_plus_one_hundred_is_accepted_and_expects_one_hundred(self):
        entry = capped_entry()
        class_file = class_file_with(entry)
        plan = proc_plan(class_file, entry)
        self.assertEqual(plan.chance_pct, 100.0)
        _, [expectation, *_] = proc_scenario(class_file, entry)
        self.assertEqual(expectation.model['chance_pct'], 100.0)
        self.assertEqual(expectation.label, f'{FIRE_ENGRAVING} proc_rate with {ZENITH}')

    def test_the_plan_holds_enough_trials_for_an_all_fired_interval_inside_the_band(self):
        entry = capped_entry()
        class_file = class_file_with(entry)
        plan = proc_plan(class_file, entry)
        _, [expectation, *_] = proc_scenario(class_file, entry)
        residual = expectation.model['residual']
        self.assertEqual(residual['trials'], certain_trials(residual['z']))
        trials = plan.scheduled
        self.assertGreaterEqual(trials, residual['attempts'])
        fired = rate_judgement(trials, trials, expectation.model['minimum_trials'], 1.0, residual['z'])
        self.assertEqual(banded_rate(*fired[:3], 1.0, fired[3])[0], 'ok')
        missed = rate_judgement(trials * 9 // 10, trials, expectation.model['minimum_trials'], 1.0, residual['z'])
        self.assertEqual(banded_rate(*missed[:3], 1.0, missed[3])[0], 'alert')

    def test_compare_caps_the_stated_chance_at_one_hundred(self):
        from test_behaviours import FakeRun
        entry = capped_entry()
        class_file = class_file_with(entry)
        _, [expectation, *_] = proc_scenario(class_file, entry)
        values = {step['label']: 0.0 for step in base_steps(class_file) if step.get('action') == 'assert'}
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'key', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        chance = stated_chance({'class_file': class_file}, FakeRun(values), expectation,
                               DbcTooltips(DBC_DIR, class_file), base, 1.0)
        self.assertEqual(chance, 100.0)

    def test_a_sum_below_one_hundred_is_unchanged(self):
        from test_chance_modifier_points import learned_entry
        entry = learned_entry()
        self.assertEqual(proc_plan(class_file_with(entry), entry).chance_pct, 35.0)


if __name__ == '__main__':
    unittest.main()
