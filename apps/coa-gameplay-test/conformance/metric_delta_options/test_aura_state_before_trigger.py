from types import SimpleNamespace
import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from metric_delta_options import aura_state_before_trigger as option
from profile import DBC_DIR, for_entry, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

CHASING_DEATH, DEATHCHASER, CHASING_DEATH_AURA = 707455, 573053, 807418
HEALTHLESS_20_PERCENT = 2
STATE = {'unit': 'dummy', 'state': HEALTHLESS_20_PERCENT, 'expected': 1, 'wait_ms': 100}


def chasing_death_entry(**changes) -> dict:
    entry = {'spell': CHASING_DEATH, 'kind': 'metric_delta',
             'quote': 'Deathchaser used against a target below 20% health will now reapply itself at the end of its '
                      'duration until they die or until $807418d passes.',
             'name': 'Chasing Death (807418 lands on a target below 20% health)', 'variant': 'applies',
             'label_suffix': 'applies', 'trigger_spell': DEATHCHASER, 'gate_spell': CHASING_DEATH, 'target': 'dummy',
             'measure_actor': 'dummy', 'weapon_set': 'Soul', 'metric': 'aura',
             'fields': {'spell': CHASING_DEATH_AURA, 'caster': 'caster'}, 'tolerance': 0, 'expire_ms': 6500,
             'void_on_cast_failure': True, 'target_health_pct': 15, 'before_expected': 0, 'expected': 1,
             'wait_ms': 3000, 'cast_in_before': False, 'aura_state_before_trigger': STATE, **changes}
    return {key: value for key, value in entry.items() if value is not None}


def built(entry: dict):
    return behaviour_scenario(for_entry(load_class_file(30), entry['spell'], 'Soul'), entry)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AuraStateBeforeTriggerTests(unittest.TestCase):
    def test_a_wait_and_the_state_read_sit_between_the_health_fixture_and_the_trigger_cast(self):
        scenario, [expectation] = built(chasing_death_entry())
        run.validate(scenario)
        steps = scenario['steps']
        label = expectation.model['aura_state_before_trigger']['read_labels']['after']
        self.assertEqual(list(expectation.model['aura_state_before_trigger']['read_labels']), ['after'])
        read = next(index for index, step in enumerate(steps) if step.get('label') == label)
        health = max(index for index, step in enumerate(steps[:read]) if step.get('action') == 'set_health_pct')
        cast = max(index for index, step in enumerate(steps)
                   if step.get('action') == 'cast' and step.get('spell') == DEATHCHASER)
        self.assertEqual((steps[read]['metric'], steps[read]['target'], steps[read]['aura_state']),
                         ('has_aura_state', 'dummy', HEALTHLESS_20_PERCENT))
        self.assertEqual(health, read - 2)
        self.assertEqual(read + 1, cast)
        self.assertEqual((steps[read - 1]['action'], steps[read - 1]['ms']), ('wait', 100))
        self.assertIn('AuraState 2 on the dummy is read and judged present', scenario['contract'])

    def test_a_phase_that_casts_in_before_reads_the_state_in_both_phases(self):
        _, [expectation] = built(chasing_death_entry(cast_in_before=True, target_health_pct=None))
        self.assertEqual(list(expectation.model['aura_state_before_trigger']['read_labels']), ['before', 'after'])

    def test_without_the_option_the_scenario_is_unchanged(self):
        plain, _ = built(chasing_death_entry(aura_state_before_trigger=None))
        self.assertFalse(any(step.get('metric') == 'has_aura_state' for step in plain['steps']))
        guarded, _ = built(chasing_death_entry())
        stripped = [step for step in guarded['steps'] if step.get('metric') != 'has_aura_state'
                    and step.get('label') != 'aura_state_before_trigger settle']
        self.assertEqual(stripped, plain['steps'])

    def test_the_option_needs_a_unit_a_state_an_expectation_and_a_wait_of_at_least_100_ms(self):
        for raw in (True, [], {**STATE, 'wait_ms': 99}, {**STATE, 'wait_ms': 5001}, {**STATE, 'state': 0},
                    {**STATE, 'state': 33}, {**STATE, 'expected': 2}, {**STATE, 'expected': True},
                    {**STATE, 'unit': 'enemy'}, {**STATE, 'extra': 1},
                    {key: value for key, value in STATE.items() if key != 'wait_ms'}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                built(chasing_death_entry(aura_state_before_trigger=raw))
        with self.assertRaisesRegex(ValueError, 'not before attack_swings'):
            option.check(SimpleNamespace(spell=CHASING_DEATH, attack_swings=3), option.parse(STATE))

    def test_a_state_off_its_expectation_or_unread_is_unmeasured_and_a_held_one_is_judged_as_without(self):
        _, [bare] = built(chasing_death_entry(aura_state_before_trigger=None))
        _, [present] = built(chasing_death_entry())
        _, [absent] = built(chasing_death_entry(target_health_pct=50, expected=0,
                                                aura_state_before_trigger={**STATE, 'expected': 0}))
        values = {bare.model['before_label']: 0.0, bare.model['after_label']: 1.0}
        plain = judge_behaviour(base_verdict(bare), FakeRun(values), bare).status
        self.assertNotEqual(plain, 'unmeasured')

        def judged(expectation, state):
            label = expectation.model['aura_state_before_trigger']['read_labels']['after']
            held = {**values, **({} if state is None else {label: state})}
            return judge_behaviour(base_verdict(expectation), FakeRun(held), expectation).status

        self.assertEqual(judged(present, 1.0), plain)
        self.assertEqual(judged(present, 0.0), 'unmeasured')
        self.assertEqual(judged(present, None), 'unmeasured')
        self.assertEqual(judged(absent, 1.0), 'unmeasured')
        self.assertNotEqual(judged(absent, 0.0), 'unmeasured')


if __name__ == '__main__':
    unittest.main()
