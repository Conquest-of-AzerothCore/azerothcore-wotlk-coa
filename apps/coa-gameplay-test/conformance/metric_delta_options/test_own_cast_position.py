import json
import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from coverage import BEHAVIOUR, DATA, verdict_evidence
from metric_delta_options import own_cast_position
from profile import DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

CHRONOMANCER = 22
SWAP = 'Swap places with a target player.'


def entry(spell: int, suffix: str, **changes) -> dict:
    found = next(item for item in load_class_file(CHRONOMANCER)['behaviours']
                 if item.get('spell') == spell and item.get('label_suffix') == suffix)
    return {**{key: value for key, value in found.items() if key != own_cast_position.NAME}, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class OwnCastPositionTests(unittest.TestCase):
    def built(self, item):
        scenario, [expectation] = behaviour_scenario(load_class_file(CHRONOMANCER), item)
        run.validate(scenario)
        return scenario, expectation

    def verdict(self, item, before, after):
        _, expectation = self.built(item)
        values = {expectation.model['before_label']: before, expectation.model['after_label']: after}
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_the_key_changes_the_evidence_metric_only_and_leaves_the_scenario_unchanged(self):
        plain, plain_expectation = self.built(entry(802790, 'swap_caster'))
        keyed, keyed_expectation = self.built(entry(802790, 'swap_caster', own_cast_position=True))
        self.assertEqual(json.dumps(plain, sort_keys=True), json.dumps(keyed, sort_keys=True))
        self.assertNotIn('evidence_metric', plain_expectation.model)
        self.assertEqual(keyed_expectation.model['evidence_metric'], own_cast_position.METRIC)
        self.assertEqual(keyed_expectation.model[own_cast_position.NAME], {'read': 'position_x'})

    def test_a_promised_position_read_of_the_own_cast_is_behaviour(self):
        keyed = self.verdict(entry(802790, 'swap_caster', own_cast_position=True), -8949.95, -8934.95)
        self.assertEqual(keyed.status, 'ok')
        self.assertEqual(verdict_evidence(keyed, SWAP, {}), BEHAVIOUR)
        plain = self.verdict(entry(802790, 'swap_caster'), -8949.95, -8934.95)
        self.assertEqual(plain.status, 'ok')
        self.assertEqual(verdict_evidence(plain, SWAP, {}), DATA)

    def test_a_map_read_is_behaviour_with_the_key_and_a_readback_without_it(self):
        clause = 'Teleports the caster to the Caverns of Time in Tanaris.'
        keyed = self.verdict(entry(804753, 'caverns_map', own_cast_position=True), 0, 1)
        plain = self.verdict(entry(804753, 'caverns_map'), 0, 1)
        self.assertEqual((keyed.status, plain.status), ('ok', 'ok'))
        self.assertEqual(verdict_evidence(keyed, clause, {}), BEHAVIOUR)
        self.assertEqual(verdict_evidence(plain, clause, {}), DATA)

    def test_a_binder_activate_entry_takes_the_key_with_a_cast_in_both_phases(self):
        clause = 'You may speak to an Innkeeper in a different place to change your home location.'

        def inn_verdict(item):
            _, expectation = self.built(item)
            values = {expectation.model['before_label']: -8949.95, expectation.model['after_label']: -9458.0,
                      '583403 binder_activate start x before': -9498.0, '583403 binder_activate start x after': -9498.0}
            return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

        keyed = inn_verdict(entry(583403, 'inn_return', own_cast_position=True))
        plain = inn_verdict(entry(583403, 'inn_return'))
        self.assertEqual((keyed.status, plain.status), ('ok', 'ok'))
        self.assertEqual(verdict_evidence(keyed, clause, {}), BEHAVIOUR)
        self.assertEqual(verdict_evidence(plain, clause, {}), DATA)
        with self.assertRaises(ValueError):
            self.built(entry(583403, 'inn_return', own_cast_position=True, cast_in_before=False))

    def test_a_clause_without_a_position_word_stays_data(self):
        keyed = self.verdict(entry(802790, 'swap_caster', own_cast_position=True), -8949.95, -8934.95)
        self.assertEqual(verdict_evidence(keyed, 'Increases your haste by 3%.', {}), DATA)

    def test_an_alert_is_never_behaviour(self):
        keyed = self.verdict(entry(802790, 'swap_caster', own_cast_position=True), -8949.95, -8949.95)
        self.assertEqual(keyed.status, 'alert')
        self.assertNotEqual(verdict_evidence(keyed, SWAP, {}), BEHAVIOUR)

    def test_the_key_is_refused_outside_an_own_cast_position_contrast(self):
        refused = [
            {'metric': 'health'},
            {'cast_in_before': True},
            {'trigger_spell': 802791},
            {'evidence_metric': 'position_y'},
            {'tolerance': 7.5},
            {'setup_casts': [804492]},
        ]
        for changes in refused:
            with self.subTest(changes=changes):
                with self.assertRaises(ValueError):
                    self.built(entry(802790, 'swap_caster', own_cast_position=True, **changes))

    def test_the_key_refuses_every_option_that_adds_a_phase_difference(self):
        reversed_floor = {'before_expected': -8934.95, 'expected': -8949.95}
        refused = [
            {**reversed_floor, 'before_at_least': -8934.95},
            {'after_at_least': -8935, 'after_at_most': -8930},
            {'after_auras': [[10033, 1, 'caster', 'caster']]},
            {'phase_power': [0, 1000, 2000]},
            {'before_auras': [[10033, 1, 'caster', 'caster']]},
            {'before_expected': 100.0, 'expected': 105.0, 'expected_ratio': 1.0, 'tolerance': 0.1},
            {'setup_casts': [804492], 'setup_in_before': True, 'setup_only_before': True},
        ]
        for changes in refused:
            with self.subTest(changes=changes):
                with self.assertRaisesRegex(ValueError, 'own_cast_position refuses'):
                    self.built(entry(802790, 'swap_caster', own_cast_position=True, **changes))

    def test_the_key_is_true_only(self):
        for raw in ({}, 1, 'yes', False):
            with self.subTest(raw=raw):
                with self.assertRaises(ValueError):
                    own_cast_position.parse(raw)


if __name__ == '__main__':
    unittest.main()
