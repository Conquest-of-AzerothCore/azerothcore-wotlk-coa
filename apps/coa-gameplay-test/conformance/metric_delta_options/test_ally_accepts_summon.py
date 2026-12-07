import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from metric_delta_options import ally_accepts_summon
from profile import DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

DRAG_THROUGH_HELL = 804773
ARRIVAL = {
    'spell': DRAG_THROUGH_HELL, 'name': 'Drag Through Hell (the ally who accepts arrives at the caster)',
    'kind': 'metric_delta', 'variant': 'summon_arrival', 'label_suffix': 'summon_arrival',
    'quote': 'Summons a friendly party or raid member to your location from anywhere in the world.',
    'trigger_spell': DRAG_THROUGH_HELL, 'target': 'ally', 'measure_actor': 'ally', 'ally_arm': {'allies': 1},
    'ally_offsets': {'ally': 30}, 'metric': 'distance_2d', 'fields': {'target': 'caster'},
    'before_expected': 30.0, 'expected': 0.0, 'tolerance': 0.5, 'after_at_least': 0.0, 'after_at_most': 2.0,
    'wait_ms': 2000, 'expire_ms': 500, 'void_on_cast_failure': True, 'cast_in_before': False,
    'observe_source': 'seeded: the ally 30 yd away accepts and arrives at the caster after the cast only',
    'select_ally': 'ally', 'ally_accepts_summon': {'ally': 'ally', 'after_ms': 6000}}


def without_option(entry: dict) -> dict:
    return {key: value for key, value in entry.items() if key != ally_accepts_summon.NAME}


class ParseTests(unittest.TestCase):
    def test_an_ally_and_a_delay_parse(self):
        self.assertEqual(ally_accepts_summon.parse({'ally': 'ally2', 'after_ms': 6000}),
                         {'ally': 'ally2', 'after_ms': 6000})

    def test_other_values_are_refused(self):
        for raw in ('ally', {'ally': 'ally'}, {'ally': 'dummy', 'after_ms': 6000}, {'ally': 'ally', 'after_ms': 0},
                    {'ally': 'ally', 'after_ms': True}, {'ally': 'ally', 'after_ms': 6000.5},
                    {'ally': 'ally', 'after_ms': 30001}, {'ally': 'ally', 'after_ms': 6000, 'extra': 1}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                ally_accepts_summon.parse(raw)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AllyAcceptsSummonTests(unittest.TestCase):
    def setUp(self):
        self.knight = load_class_file(17)

    def answers(self, steps: list[dict]) -> list[int]:
        return [index for index, step in enumerate(steps) if step['action'] == 'client_packet'
                and step['opcode'] == ally_accepts_summon.SUMMON_RESPONSE_OPCODE]

    def test_the_ally_accepts_in_both_phases_and_after_the_cast_only_once_the_summon_is_read(self):
        scenario, [expectation] = behaviour_scenario(self.knight, ARRIVAL)
        run.validate(scenario)
        steps = scenario['steps']
        control, treatment = self.answers(steps)
        cast = next(index for index, step in enumerate(steps)
                    if step['action'] == 'cast' and step.get('spell') == DRAG_THROUGH_HELL)
        before = next(index for index, step in enumerate(steps) if step.get('label') == expectation.model['before_label'])
        after = next(index for index, step in enumerate(steps) if step.get('label') == expectation.model['after_label'])
        self.assertLess(control, before)
        self.assertLess(before, cast)
        self.assertEqual(steps[cast + 1], {'action': 'wait', 'label': 'until the summon is pending', 'ms': 6000})
        self.assertEqual(steps[cast + 2]['metric'], 'summon_pending')
        self.assertEqual(steps[cast + 2]['actor'], 'ally')
        self.assertEqual(cast + 3, treatment)
        self.assertEqual(steps[treatment]['fields'], [{'actor_guid': 'caster'}, {'u8': 1}])
        self.assertEqual(steps[treatment]['actor'], 'ally')
        self.assertEqual(steps[treatment + 1], {'action': 'wait', 'ms': 2000})
        self.assertEqual(treatment + 2, after)
        self.assertIn('CMSG_SUMMON_RESPONSE', scenario['contract'])

    def test_without_the_option_the_scenario_is_unchanged(self):
        scenario, [expectation] = behaviour_scenario(self.knight, without_option(ARRIVAL))
        self.assertFalse(self.answers(scenario['steps']))
        self.assertFalse(any(step.get('metric') == 'summon_pending' for step in scenario['steps']))
        self.assertNotIn(ally_accepts_summon.NAME, expectation.model)

    def test_an_ally_outside_the_ally_arm_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'not a grouped ally'):
            behaviour_scenario(self.knight, {**ARRIVAL, ally_accepts_summon.NAME: {'ally': 'ally2', 'after_ms': 6000}})

    def judged(self, after: float, pending: float | None):
        _, [expectation] = behaviour_scenario(self.knight, ARRIVAL)
        model = expectation.model
        values = {model['before_label']: 30.0, model['after_label']: after}
        if pending is not None:
            values[model[ally_accepts_summon.NAME]['pending_label']] = pending
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_an_ally_that_arrives_after_a_pending_summon_is_ok(self):
        verdict = self.judged(0.0, 1.0)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertIn('the summon was pending', verdict.explanation)

    def test_mutant_server_that_leaves_the_ally_away_alerts(self):
        self.assertEqual(self.judged(30.0, 1.0).status, 'alert')

    def test_an_answer_with_no_summon_pending_or_unread_is_unmeasured(self):
        self.assertEqual(self.judged(30.0, 0.0).status, 'unmeasured')
        self.assertEqual(self.judged(0.0, None).status, 'unmeasured')


if __name__ == '__main__':
    unittest.main()
