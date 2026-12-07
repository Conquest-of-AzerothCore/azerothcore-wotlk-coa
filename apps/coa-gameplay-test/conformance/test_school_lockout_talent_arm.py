import unittest

from compare import Run, Verdict, judge_behaviour
from expiry import TALENT_ARM, school_lockout_scenario
from profile import DBC_DIR, load_class_file
from test_school_lockout_cast_end import LEY_LOCK, LEY_LOCK_CAST_MS, LEY_LOCK_LOCKOUT_MS, RUNEMASTER_CLASS_ID, \
    ley_lock_entry

ARCANE_LOCK_TALENT = 802669
TALENT_MS = 500


def talent_entry(**changes) -> dict:
    return ley_lock_entry(**{'spell': ARCANE_LOCK_TALENT, 'name': 'Ley Lock duration talent', 'label_suffix': 'talent',
                             'quote': 'Increases the duration of Ley Lock by $/1000;S1 sec.',
                             'talent_arm': {'effect': 0, 'source': 'Effect[0] aura 107 MiscValue 1, BasePoints 499'},
                             **changes})


def two_arm_run(scenario: dict, expectation, ends_ms: tuple[float, float]) -> Run:
    arms = expectation.model['arms']
    values = {label: value for arm in arms for label, value in arm['requires']}
    clock, onsets, steps = 0.0, {}, []
    for index, step in enumerate(scenario['steps']):
        label = step.get('label', step['action'])
        applied = next((arm['name'] for arm in arms if label == arm['applied_label']), None)
        elapsed = float(step['ms']) if step['action'] == 'wait' else LEY_LOCK_CAST_MS if applied else 0.0
        clock += elapsed
        steps.append({'index': str(index), 'action': step['action'], 'label': label, 'elapsed_ms': str(elapsed)})
        if applied:
            onsets[applied] = clock
        for arm, end_ms in zip(arms, ends_ms):
            if label in (arm['before_label'], arm['after_label']):
                values[label] = 1.0 if clock - onsets[arm['name']] < end_ms else 0.0
    return Run('lockout-talent-run', 'passed', '', values, steps, 25.0)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SchoolLockoutTalentArmTest(unittest.TestCase):
    def setUp(self):
        self.runemaster = load_class_file(RUNEMASTER_CLASS_ID)

    def built(self, **changes):
        return school_lockout_scenario(self.runemaster, talent_entry(**changes))

    def judged(self, ends_ms: tuple[float, float]) -> Verdict:
        scenario, (expectation,) = self.built()
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'lockout-talent-run',
                       expectation.spell_id, expectation.rank_id, expectation.check)
        return judge_behaviour(base, two_arm_run(scenario, expectation, ends_ms), expectation)

    def test_the_talent_is_learned_between_a_base_arm_and_an_arm_longer_by_its_dbc_points(self):
        scenario, (expectation,) = self.built()
        without, with_arm = expectation.model['arms']
        self.assertEqual((without['name'], without['expected_ms'], with_arm['name'], with_arm['expected_ms']),
                         ('without', LEY_LOCK_LOCKOUT_MS, 'with', LEY_LOCK_LOCKOUT_MS + TALENT_MS))
        labels = [step.get('label') for step in scenario['steps']]
        learned = next(index for index, step in enumerate(scenario['steps'])
                       if step['action'] == 'learn' and step['spell'] == ARCANE_LOCK_TALENT)
        self.assertLess(labels.index(without['after_label']), learned)
        self.assertLess(learned, labels.index(with_arm['act_label']))
        casts = [index for index, step in enumerate(scenario['steps'])
                 if step['action'] == 'cast' and step['spell'] == LEY_LOCK]
        self.assertEqual(len(casts), 2)
        resets = [index for index, step in enumerate(scenario['steps'])
                  if step == {'action': 'reset_cooldown', 'actor': 'caster', 'spell': LEY_LOCK}]
        self.assertEqual(len(resets), 2)
        self.assertLess(labels.index(without['after_label']), resets[1])
        self.assertLess(resets[1], casts[1])
        self.assertEqual(expectation.displayed, str(LEY_LOCK_LOCKOUT_MS + TALENT_MS))

    def test_the_stated_ends_pass_and_a_talent_that_adds_nothing_alerts(self):
        self.assertEqual(self.judged((LEY_LOCK_LOCKOUT_MS, LEY_LOCK_LOCKOUT_MS + TALENT_MS)).status, 'ok')
        for ends in ((LEY_LOCK_LOCKOUT_MS, LEY_LOCK_LOCKOUT_MS), (LEY_LOCK_LOCKOUT_MS + TALENT_MS,) * 2):
            with self.subTest(ends=ends):
                self.assertEqual(self.judged(ends).status, 'alert')

    def test_a_malformed_arm_or_a_talent_that_is_the_cast_spell_is_refused(self):
        for raw in ({'effect': 0}, {'effect': 3, 'source': 'x'}, {'effect': '0', 'source': 'x'},
                    {'effect': 0, 'source': ' '}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                self.built(talent_arm=raw)
        with self.assertRaises(ValueError):
            school_lockout_scenario(self.runemaster, {**talent_entry(), 'spell': LEY_LOCK})

    def test_an_effect_that_is_not_a_duration_modifier_of_the_interrupt_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'SPELLMOD_DURATION'):
            self.built(talent_arm={'effect': 1, 'source': 'empty effect'})

    def test_without_the_key_the_lockout_keeps_its_single_arm(self):
        _, (expectation,) = school_lockout_scenario(self.runemaster, ley_lock_entry())
        self.assertEqual([arm['name'] for arm in expectation.model['arms']], ['cast'])
        self.assertNotIn(TALENT_ARM, ley_lock_entry())


if __name__ == '__main__':
    unittest.main()
