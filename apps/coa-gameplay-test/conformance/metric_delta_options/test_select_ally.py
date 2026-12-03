import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from metric_delta_options import select_ally
from profile import DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

DRAG_THROUGH_HELL = 804773
DRAG = {
    'spell': DRAG_THROUGH_HELL, 'name': 'Drag Through Hell (a summon request reaches the grouped ally)',
    'kind': 'metric_delta', 'variant': 'summon_pending', 'label_suffix': 'summon_pending',
    'quote': 'Summons a friendly party or raid member to your location from anywhere in the world.',
    'trigger_spell': DRAG_THROUGH_HELL, 'target': 'ally', 'measure_actor': 'ally', 'ally_arm': {'allies': 1},
    'metric': 'summon_pending', 'fields': {}, 'before_expected': 0, 'expected': 1, 'tolerance': 0, 'wait_ms': 6500,
    'expire_ms': 500, 'void_on_cast_failure': True, 'cast_in_before': False,
    'observe_source': 'seeded: the pending summon of the grouped ally reads 0 before the cast and 1 after it',
    'select_ally': 'ally'}


def without_option(entry: dict) -> dict:
    return {key: value for key, value in entry.items() if key != select_ally.NAME}


class ParseTests(unittest.TestCase):
    def test_an_ally_fixture_id_parses(self):
        self.assertEqual(select_ally.parse('ally'), 'ally')
        self.assertEqual(select_ally.parse('ally3'), 'ally3')

    def test_other_values_are_refused(self):
        for raw in ('caster', 'dummy', 'ally17', True, 1, {'ally': 1}, ''):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                select_ally.parse(raw)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SelectAllyTests(unittest.TestCase):
    def setUp(self):
        self.knight = load_class_file(17)

    def test_the_caster_selects_the_ally_right_before_every_trigger_cast(self):
        scenario, [expectation] = behaviour_scenario(self.knight, DRAG)
        run.validate(scenario)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps)
                 if step['action'] == 'cast' and step.get('spell') == DRAG_THROUGH_HELL]
        self.assertTrue(casts)
        for index in casts:
            self.assertEqual(steps[index - 1], {'action': 'select', 'actor': 'caster', 'target': 'ally'})
        self.assertEqual(sum(step['action'] == 'select' for step in steps), len(casts))
        self.assertEqual(expectation.model[select_ally.NAME], 'ally')
        self.assertIn('selects ally', scenario['contract'])

    def test_without_the_option_the_scenario_is_unchanged(self):
        scenario, [expectation] = behaviour_scenario(self.knight, without_option(DRAG))
        self.assertFalse(any(step['action'] == 'select' for step in scenario['steps']))
        self.assertNotIn(select_ally.NAME, expectation.model)

    def test_an_ally_the_scenario_lacks_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'not an ally player'):
            behaviour_scenario(self.knight, {**DRAG, select_ally.NAME: 'ally2'})

    def judged(self, after: float):
        _, [expectation] = behaviour_scenario(self.knight, DRAG)
        model = expectation.model
        values = {model['before_label']: 0.0, model['after_label']: after}
        if 'expired_label' in model:
            values[model['expired_label']] = after
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_a_summon_request_after_the_selected_cast_is_ok(self):
        verdict = self.judged(1.0)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)

    def test_mutant_server_that_sends_no_request_alerts(self):
        self.assertEqual(self.judged(0.0).status, 'alert')


if __name__ == '__main__':
    unittest.main()
