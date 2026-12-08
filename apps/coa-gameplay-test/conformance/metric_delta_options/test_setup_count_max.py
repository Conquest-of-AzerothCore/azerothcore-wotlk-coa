import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import CASTER, DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

STORMBRINGER_CLASS_ID = 16
SPHERES_OF_POWER = 706434
SHOCK = 504634


def sphere_entry(**changes) -> dict:
    entry = next(entry for entry in load_class_file(STORMBRINGER_CLASS_ID)['behaviours']
                 if entry.get('spell') == SPHERES_OF_POWER and entry.get('variant') == 'one_sphere')
    return {key: value for key, value in {**entry, **changes}.items() if value is not None}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SetupCountMaxTests(unittest.TestCase):
    def built(self, entry):
        scenario, [expectation] = behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID), entry)
        run.validate(scenario)
        return scenario, expectation

    def judged(self, expectation, reads: dict) -> object:
        values = {label: float(value) for label, value in zip(expectation.model['setup_count_max']['labels'],
                                                              reads['values'])}
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_the_count_is_read_after_every_setup_cast_of_the_treatment_phase_only(self):
        scenario, expectation = self.built(sphere_entry(setup_casts=[SHOCK] * 12,
                                                        setup_count_max={'entry': 503201, 'max': 1, 'at_cap': 3}))
        steps = scenario['steps']
        labels = expectation.model['setup_count_max']['labels']
        self.assertEqual(len(labels), 12)
        indexes = [next(index for index, step in enumerate(steps) if step.get('label') == label) for label in labels]
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['actor'] == CASTER
                 and step['spell'] == SHOCK]
        self.assertEqual(len(casts), 13)
        for cast, read, following in zip(casts, indexes, casts[1:]):
            self.assertLess(cast, read)
            self.assertLess(read, following)
        self.assertTrue(all(steps[index]['metric'] == 'owned_creature_count' and steps[index]['entry'] == 503201
                            for index in indexes))
        self.assertIn('After every setup cast of the treatment phase', scenario['contract'])

    def test_the_largest_read_at_the_cap_reached_often_enough_is_ok_and_above_it_an_alert(self):
        _, expectation = self.built(sphere_entry(setup_casts=[SHOCK] * 6,
                                                 setup_count_max={'entry': 503201, 'max': 1, 'at_cap': 2}))
        self.assertEqual(self.judged(expectation, {'values': [0, 1, 1, 0, 0, 1]}).status, 'ok')
        self.assertEqual(self.judged(expectation, {'values': [0, 1, 2, 0, 0, 1]}).status, 'alert')
        self.assertEqual(self.judged(expectation, {'values': [0, 1, 0, 0, 0, 0]}).status, 'unmeasured')
        self.assertEqual(self.judged(expectation, {'values': [0] * 6}).status, 'unmeasured')

    def test_pressed_reads_count_only_a_read_at_the_cap_after_a_read_at_the_cap(self):
        entry = sphere_entry(setup_casts=[SHOCK] * 6,
                             setup_count_max={'entry': 503201, 'max': 1, 'at_cap': 2, 'pressed': True})
        scenario, expectation = self.built(entry)
        self.assertIn('Only a read at the cap whose previous read was at the cap too', scenario['contract'])
        self.assertEqual(expectation.model['setup_count_max']['pressed'], True)
        self.assertEqual(self.judged(expectation, {'values': [1, 1, 1, 0, 0, 0]}).status, 'ok')
        self.assertEqual(self.judged(expectation, {'values': [0, 1, 1, 1, 0, 0]}).status, 'ok')
        pressed_none = self.judged(expectation, {'values': [1, 0, 1, 0, 1, 0]})
        self.assertEqual(pressed_none.status, 'unmeasured')
        self.assertIn('pressed reads (at the cap after a read at the cap)', pressed_none.explanation)
        self.assertEqual(self.judged(expectation, {'values': [1, 1, 1, 2, 1, 1]}).status, 'alert')
        unpressed = sphere_entry(setup_casts=[SHOCK] * 6, setup_count_max={'entry': 503201, 'max': 1, 'at_cap': 2})
        _, plain = self.built(unpressed)
        self.assertEqual(self.judged(plain, {'values': [1, 0, 1, 0, 0, 0]}).status, 'ok')
        self.assertNotIn('pressed', plain.model['setup_count_max'])

    def test_pressed_needs_a_boolean_and_a_read_that_has_a_predecessor(self):
        for raw in ({'entry': 503201, 'max': 1, 'at_cap': 2, 'pressed': 1},
                    {'entry': 503201, 'max': 1, 'at_cap': 6, 'pressed': True}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID),
                                   sphere_entry(setup_casts=[SHOCK] * 6, setup_count_max=raw))

    def test_a_missing_read_is_unmeasured(self):
        _, expectation = self.built(sphere_entry(setup_casts=[SHOCK] * 6,
                                                 setup_count_max={'entry': 503201, 'max': 1, 'at_cap': 2}))
        labels = expectation.model['setup_count_max']['labels']
        values = {label: 1.0 for label in labels[:-1]}
        verdict = judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)
        self.assertEqual(verdict.status, 'unmeasured')

    def test_the_option_needs_a_complete_positive_cap_and_enough_setup_casts(self):
        for raw in (True, {}, {'entry': 503201, 'max': 1}, {'entry': 503201, 'max': 0, 'at_cap': 1},
                    {'entry': 503201, 'max': True, 'at_cap': 1}, {'entry': '503201', 'max': 1, 'at_cap': 1},
                    {'entry': 503201, 'max': 1, 'at_cap': 1, 'extra': 1}, {'entry': 503201, 'max': 1, 'at_cap': 61}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID), sphere_entry(setup_count_max=raw))
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID),
                               sphere_entry(setup_casts=None, refill_power_after_setup_casts=None))

    def test_the_option_forbids_an_expected_value(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID), sphere_entry(expected=1, before_expected=0))

    def test_an_entry_without_the_option_keeps_its_model(self):
        entry = next(entry for entry in load_class_file(STORMBRINGER_CLASS_ID)['behaviours']
                     if entry.get('spell') == SPHERES_OF_POWER and entry.get('variant') == 'sphere_hit_sp0')
        _, expectation = self.built(entry)
        self.assertNotIn('setup_count_max', expectation.model)


if __name__ == '__main__':
    unittest.main()
