import unittest
from unittest import mock

from behaviours import NotModelled, behaviour_scenario
import compare as compare_module
from compare import Verdict
from profile import DBC_DIR, load_class_file
import run

HAWKEYE, ARROW = 800358, 801192
RANGER_LEVEL = 60
ARROW_FLAT_TERM = 35
ARROW_FLAT = 1 + ARROW_FLAT_TERM
ARROW_PERCENT = 0.75
TRIALS = 40


class FakeRun:
    def __init__(self, values):
        self.values = values
        self.key = 'fake'
        self.status = 'completed'
        self.message = ''
        self.steps = []
        self.max_step_ms = None
        self.cast_failures = {}


def entry(**changes) -> dict:
    return {'spell': HAWKEYE, 'name': 'Hawkeye (the arrow hits for 75% Ranged Weapon Damage)',
            'kind': 'script_hit', 'label_suffix': 'arrow_hit',
            'quote': 'dealing ${$801192m1+$801192ppl1}% Ranged Weapon Damage.', 'hit_spell': ARROW,
            'weapon_only': True, 'normalized_percent': True, 'casts': [[ARROW, 'dummy']], 'control_casts': [],
            'trials': TRIALS, 'minimum_hits': 15, 'settle_ms': 1000, 'dummy_distance': 10, **changes}


def arrow_model():
    from hits import reference_script_hit_model
    return reference_script_hit_model(load_class_file(21), HAWKEYE, ARROW, weapon_only=True, normalized_percent=True)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PercentThenNormalizedFlatTests(unittest.TestCase):
    def test_the_arrow_flat_carries_its_per_level_term_and_is_added_after_the_percent(self):
        self.assertEqual(load_class_file(21)['level'], RANGER_LEVEL)
        model = arrow_model()
        with mock.patch('hits.calc_value_term', return_value=0.0):
            without_term = arrow_model()
        self.assertEqual(model.kind, 'weapon')
        self.assertAlmostEqual(model.tooltip_mean - without_term.tooltip_mean, ARROW_FLAT_TERM)
        self.assertIn(f'effect 1 flat {ARROW_FLAT} (per-level term {ARROW_FLAT_TERM} at level {RANGER_LEVEL})',
                      model.displayed)
        self.assertIn('effect 1 flat 1', without_term.displayed)
        self.assertTrue(any(text.startswith('the percent before the flat') for text in model.displayed))

    def test_the_arrow_entry_generates_instead_of_being_refused(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(21), entry())
        run.validate(scenario)
        self.assertTrue(expectation.model['normalized_percent'])

    def test_mutants_without_the_per_level_term_or_with_the_flat_inside_the_percent_alert(self):
        _, [expectation] = behaviour_scenario(load_class_file(21), entry())
        stated = arrow_model()
        with mock.patch('hits.calc_value_term', return_value=0.0):
            mutant = arrow_model()
        weapon_part = (stated.tooltip_mean - ARROW_FLAT) / ARROW_PERCENT
        inside = stated.mean * (weapon_part + ARROW_FLAT) * ARROW_PERCENT / stated.tooltip_mean
        labels = expectation.model['measurements']

        def judged(mean):
            values = {labels['total']: mean * TRIALS, labels['count']: TRIALS,
                      expectation.model['control_label']: 0}
            base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake-key', expectation.spell_id,
                           expectation.rank_id, expectation.check)
            return compare_module.judged_hit(base, {}, [(None, FakeRun(values), expectation)], lambda *_: stated)
        self.assertEqual(judged(stated.mean).status, 'ok')
        self.assertEqual(judged(mutant.mean).status, 'alert')
        self.assertEqual(judged(inside).status, 'alert')

    def test_a_flat_with_more_than_one_die_side_stays_refused(self):
        from tooltip import Records
        original = Records.field

        def field(records, table, spell, name):
            if table == 'Spell' and spell == ARROW and name == 'EffectDieSides[1]':
                return 3
            return original(records, table, spell, name)
        with mock.patch.object(Records, 'field', field), self.assertRaises(NotModelled):
            behaviour_scenario(load_class_file(21), entry())
