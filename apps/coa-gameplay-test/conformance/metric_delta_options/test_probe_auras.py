import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_fixture_class_file
import run

PROBE = {'auras': [[589, 1, 'caster', 'caster']], 'wait_ms': 6500}


def immune_entry(**changes) -> dict:
    return {'spell': 300235, 'name': 'Death Commander (a self probe in each phase)', 'kind': 'metric_delta',
            'label_suffix': 'probed', 'quote': "to increase your and your Undead minion's haste",
            'trigger_spell': 500237, 'target': 'dummy', 'measure_actor': 'caster', 'cast_in_before': False,
            'metric': 'spell_damage_total', 'fields': {'spell': 589, 'caster': 'caster', 'target': 'caster'},
            'before_expected': 1, 'expected': 1, 'expected_gain': 0, 'tolerance': 0.5, 'wait_ms': 500,
            'expire_ms': 500, 'probe_auras': PROBE, **changes}


def probes(scenario: dict, stacks: int) -> list[int]:
    return [index for index, step in enumerate(scenario['steps'])
            if step['action'] == 'set_aura' and step['spell'] == 589 and step['stacks'] == stacks]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ProbeAurasTests(unittest.TestCase):
    def test_an_uncast_before_phase_is_probed_where_the_cast_would_be_and_the_probe_is_removed(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), immune_entry())
        run.validate(scenario)
        steps = scenario['steps']
        labels = [step.get('label') for step in steps]
        before, after = labels.index(expectation.model['before_label']), labels.index(expectation.model['after_label'])
        trigger = next(index for index, step in enumerate(steps) if step['action'] == 'cast'
                       and step['spell'] == 500237)
        set_at, removed_at = probes(scenario, 1), probes(scenario, 0)
        self.assertEqual(len(set_at), 2)
        self.assertLess(set_at[0], before)
        self.assertLess(trigger, set_at[1])
        self.assertLess(set_at[1], after)
        self.assertEqual(removed_at, [before + 1, after + 1])
        self.assertEqual(steps[set_at[0] + 1], {'action': 'wait', 'label': 'let the probe auras act', 'ms': 6500})
        self.assertTrue(all(steps[index]['refusable'] is True for index in set_at))
        self.assertTrue(all('refusable' not in steps[index] for index in removed_at))
        self.assertEqual(expectation.model['probe_auras'], {'auras': [[589, 1, 'caster', 'caster']],
                                                            'wait_ms': 6500})

    def test_a_cast_before_phase_is_probed_after_each_trigger(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), immune_entry(cast_in_before=True))
        steps = scenario['steps']
        triggers = [index for index, step in enumerate(steps) if step['action'] == 'cast'
                    and step['spell'] == 500237]
        set_at = probes(scenario, 1)
        self.assertEqual(len(triggers), 2)
        self.assertTrue(triggers[0] < set_at[0] < triggers[1] < set_at[1])

    def test_without_the_option_nothing_is_probed(self):
        entry = {key: value for key, value in immune_entry().items() if key != 'probe_auras'}
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        self.assertEqual(probes(scenario, 1) + probes(scenario, 0), [])
        self.assertNotIn('probe_auras', expectation.model)

    def test_malformed_probes_and_other_shapes_are_refused(self):
        for changes in ({'probe_auras': {'auras': [], 'wait_ms': 500}},
                        {'probe_auras': {'auras': [[589, 0, 'caster', 'caster']], 'wait_ms': 500}},
                        {'probe_auras': {'auras': [[589, 1, 'ally', 'caster']], 'wait_ms': 500}},
                        {'probe_auras': {'auras': [[589, 1, 'caster', 'caster']], 'wait_ms': 0}},
                        {'probe_auras': {'auras': [[589, 1, 'caster', 'caster']]}},
                        {'probe_auras': {'auras': [[589, 1, 'caster', 'caster'], [589, 2, 'caster', 'dummy']],
                                         'wait_ms': 500}},
                        {'gate_timing': 'start'},
                        {'after_trigger_auras': [[589, 1, 'dummy', 'caster']]}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), immune_entry(**changes))


if __name__ == '__main__':
    unittest.main()
