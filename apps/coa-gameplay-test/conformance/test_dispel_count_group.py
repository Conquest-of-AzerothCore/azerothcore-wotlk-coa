import unittest

from behaviours import behaviour_scenario
from compare import Verdict, judge_behaviour
from profile import CASTER, DBC_DIR, load_class_file
import run
from values import ALLY

PRAYER_OF_ELUNE = 575334
HAMMER_OF_JUSTICE = 853
PRAYER = {'kind': 'dispel_count', 'spell': PRAYER_OF_ELUNE, 'name': '575334 prayer_dispel',
          'label_suffix': 'prayer_dispel', 'quote': 'and dispel $s2 harmful magic effect from them.',
          'cast_spell': PRAYER_OF_ELUNE, 'debuffs': [[1, [118, 5782, 589]]], 'trials': 1, 'wait_ms': 2600,
          'arms': [{'name': 'no_cast', 'cast': False, 'expected': [[1, 0]]}, {'name': 'cast', 'expected': [[1, 1]]}]}
GROUP = {'action': 'group', 'actor': CASTER, 'target': ALLY}
PRAYER_CAST_WAIT_MS = 3600


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class DispelCountGroupTests(unittest.TestCase):
    def built(self, **changes):
        return behaviour_scenario(load_class_file(26), {**PRAYER, **changes})

    def arm_waits(self, scenario: dict) -> list[int]:
        steps = scenario['steps']
        marks = [index for index, step in enumerate(steps) if step['action'] == 'assert'
                 and step['label'].endswith((' 118 before', ' 118 after'))]
        return [sum(step.get('ms', 0) for step in steps[start:end] if step['action'] == 'wait')
                for start, end in zip(marks[::2], marks[1::2])]

    def test_a_raid_area_dispel_groups_the_ally_before_any_debuff_is_set(self):
        scenario, _ = self.built()
        steps = run.validate(scenario, run.SIMULATED_CLOCK)['steps']
        self.assertEqual(steps.count(GROUP), 1)
        first_debuff = next(index for index, step in enumerate(steps)
                            if step['action'] == 'set_aura' and step['actor'] == ALLY)
        self.assertLess(steps.index(GROUP), first_debuff)
        self.assertIn('The ally is grouped with the caster first', scenario['contract'])

    def test_a_single_target_dispel_is_not_grouped_unless_asked(self):
        purify = {'spell': 520869, 'name': '520869 purify', 'label_suffix': 'purify', 'cast_spell': 520869,
                  'quote': 'removing $s1 poison and disease effect from them.',
                  'debuffs': [[3, [55095, 55078]], [4, [2818, 25810]]], 'wait_ms': 1600,
                  'arms': [{'name': 'no_cast', 'cast': False, 'expected': [[3, 0], [4, 0]]},
                           {'name': 'cast', 'expected': [[3, 1], [4, 1]]}]}
        plain, _ = self.built(**purify)
        self.assertNotIn(GROUP, plain['steps'])
        self.assertNotIn('grouped', plain['contract'])
        forced, _ = self.built(**purify, group=True)
        self.assertEqual([step for step in forced['steps'] if step != GROUP], plain['steps'])
        self.assertEqual(self.built(**purify, group=False), (plain, self.built(**purify)[1]))

    def test_mutant_a_debuff_that_expires_inside_the_read_window_is_refused(self):
        with self.assertRaisesRegex(ValueError, f'debuff {HAMMER_OF_JUSTICE} lasts 3000 ms, not longer than the '
                                                f'6700 ms read window'):
            self.built(debuffs=[[1, [118, HAMMER_OF_JUSTICE, 5782]]])

    def test_a_matched_no_cast_arm_waits_as_long_as_the_cast_arm(self):
        plain, plain_expectations = self.built()
        self.assertEqual(self.arm_waits(plain), [2600, PRAYER_CAST_WAIT_MS + 2600])
        matched, matched_expectations = self.built(matched_wait=True)
        run.validate(matched, run.SIMULATED_CLOCK)
        self.assertEqual(self.arm_waits(matched), [PRAYER_CAST_WAIT_MS + 2600] * 2)
        self.assertEqual(plain_expectations, matched_expectations)
        self.assertIn('A no-cast arm waits as long as a cast arm', matched['contract'])
        self.assertNotIn('A no-cast arm waits', plain['contract'])

    def test_group_false_on_a_raid_dispel_and_non_boolean_keys_are_refused(self):
        with self.assertRaisesRegex(ValueError, 'dispels party or raid members only'):
            self.built(group=False)
        for key in ('group', 'matched_wait'):
            for raw in (1, 'yes', None):
                with self.subTest(key=key, raw=raw), self.assertRaises(ValueError):
                    self.built(**{key: raw})

    def test_seeded_cast_arm_that_removed_nothing_alerts(self):
        from test_behaviours import FakeRun
        _, expectations = self.built(matched_wait=True)
        cast = next(expectation for expectation in expectations if expectation.model['arm'] == 'cast')
        base = Verdict(cast.label, 'alert', None, None, None, None, '', 'fake', cast.spell_id, cast.rank_id,
                       cast.check)
        present = {label: 1.0 for trial in cast.model['reads'] for pair in trial for label in pair}
        self.assertEqual(judge_behaviour(base, FakeRun(present), cast).status, 'alert')
        one_removed = {**present, cast.model['reads'][0][0][1]: 0.0}
        self.assertEqual(judge_behaviour(base, FakeRun(one_removed), cast).status, 'ok')


if __name__ == '__main__':
    unittest.main()
