from dataclasses import dataclass
from pathlib import Path
from types import SimpleNamespace
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from behaviours import behaviour_scenario
from metric_delta_options import aura_timeline
from profile import DBC_DIR, load_class_file
import run

TINKER = 28
Z15 = 524979
STACKS = 573269
PACIFIED = 7056
TURRET = 50046


def z15_entry(timeline: dict, **changes) -> dict:
    return {'spell': Z15, 'kind': 'metric_delta', 'name': 'Turret Upgrade Z-15 (stacks on the turret)',
            'label_suffix': 'z15_test', 'quote': 'stacking $573269u times,', 'trigger_spell': 706689,
            'target': 'dummy', 'attack_swings': 4, 'measure_actor': 'owned_turret', 'metric': 'aura_apply_count',
            'fields': {'spell': STACKS}, 'phase_auras': [[STACKS, 0, 'owned_turret', 'caster']],
            'before_expected': 0, 'expected': 1, 'after_at_least': 1, 'tolerance': 0, 'wait_ms': 500,
            'expire_ms': 3000,
            'bind_owned': {'entry': TURRET, 'as': 'owned_turret', 'summon': 500239, 'summon_wait_ms': 2500},
            aura_timeline.NAME: timeline, **changes}


CAP = {'aura': STACKS, 'holder': 'owned_turret', 'judge': 'cap', 'cap': 5, 'source': 'StackAmount 5'}
EXPIRY = {'aura': STACKS, 'holder': 'owned_turret', 'judge': 'expiry', 'window': [7600, 8400],
          'stop_aura': PACIFIED, 'source': 'DurationIndex 31 = 8000 ms'}
SCRAP = 801816
GAIN = {'aura': SCRAP, 'holder': 'caster', 'judge': 'gain', 'amount': 5, 'ignore_steps': [-1],
        'source': '707579 MiscValue 5'}


@dataclass(frozen=True)
class FakeVerdict:
    status: str
    explanation: str


def applied(at: int, stacks: int, target: str = 'owned_turret', spell: int = STACKS) -> dict:
    return {'at_ms': str(at), 'event': 'aura_applied', 'source_entry': '0', 'spell': str(spell), 'target': target,
            'value': str(stacks)}


def removed(at: int, mode: int = aura_timeline.AURA_REMOVE_BY_EXPIRE) -> dict:
    return {'at_ms': str(at), 'event': 'aura_removed', 'source_entry': '0', 'spell': str(STACKS),
            'target': 'owned_turret', 'value': str(mode)}


def stacked(at: int, previous: int, stacks: int, target: str = 'caster', spell: int = SCRAP) -> dict:
    return {'at_ms': str(at), 'event': 'aura_stack', 'source_entry': '0', 'spell': str(spell), 'target': target,
            'value': str(stacks), 'previous': str(previous)}


def drained(start: int, ticks: int, at: int = 0) -> list[dict]:
    return [stacked(at + 200 * tick, start - tick + 1, start - tick) for tick in range(1, ticks + 1)]


def judged(timeline: dict, events: list[dict], status: str = 'ok') -> FakeVerdict:
    recorded = aura_timeline.model(None, aura_timeline.parse(timeline))[aura_timeline.NAME]
    return aura_timeline.verdict(FakeVerdict(status, 'base'), SimpleNamespace(timeline=tuple(events)), recorded)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AuraTimelineScenarioTests(unittest.TestCase):
    def test_the_timeline_opens_in_the_after_phase_after_its_phase_auras(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(TINKER), z15_entry(CAP))
        run.validate(scenario)
        steps = scenario['steps']
        openings = [index for index, step in enumerate(steps) if step['action'] == 'encounter_start']
        learn = next(index for index, step in enumerate(steps) if step == {'action': 'learn', 'actor': 'caster',
                                                                          'spell': Z15})
        self.assertEqual(len(openings), 1)
        self.assertLess(learn, openings[0])
        self.assertEqual(steps[openings[0]]['boss_entry'], 36)
        self.assertEqual(steps[openings[0] - 1]['spell'], STACKS)
        self.assertEqual(expectation.model[aura_timeline.NAME]['cap'], 5)
        self.assertIn('Aura timeline', scenario['contract'])
        self.assertNotIn(PACIFIED, [step.get('spell') for step in steps])

    def test_the_stop_aura_follows_the_after_phase_swings_only(self):
        scenario, _ = behaviour_scenario(load_class_file(TINKER), z15_entry(EXPIRY, post_swing_wait_ms=10000))
        run.validate(scenario)
        steps = scenario['steps']
        stops = [index for index, step in enumerate(steps) if step.get('spell') == PACIFIED]
        self.assertEqual(len(stops), 1)
        self.assertEqual(steps[stops[0] - 1], {'action': 'stop_attack', 'actor': 'caster'})
        self.assertEqual(steps[stops[0]]['target'], 'owned_turret')
        self.assertLess(next(index for index, step in enumerate(steps) if step['action'] == 'encounter_start'),
                        stops[0])

    def test_an_entry_without_the_option_has_no_timeline(self):
        entry = {key: value for key, value in z15_entry(CAP).items() if key != aura_timeline.NAME}
        scenario, _ = behaviour_scenario(load_class_file(TINKER), entry)
        self.assertNotIn('encounter_start', [step['action'] for step in scenario['steps']])

    def test_without_a_dummy_the_timeline_opens_on_the_bound_creature(self):
        entry = z15_entry(CAP, target='caster', attack_swings=0, trigger_spell=800349, gate_timing='start',
                          trigger_only_after=True, metric='aura', fields={'spell': STACKS}, after_at_least=None,
                          expected=1)
        entry = {key: value for key, value in entry.items() if value is not None}
        scenario, _ = behaviour_scenario(load_class_file(TINKER), entry)
        opening = next(step for step in scenario['steps'] if step['action'] == 'encounter_start')
        self.assertEqual(opening['boss_entry'], TURRET)
        without = {key: value for key, value in entry.items() if key != 'bind_owned'}
        without.update(measure_actor='caster', phase_auras=[], **{aura_timeline.NAME: {**CAP, 'holder': 'caster'}})
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(TINKER), without)

    def test_the_gain_judge_opens_after_the_phase_auras_and_states_its_steps(self):
        entry = z15_entry(GAIN, measure_actor='caster', metric='spell_cast_count', fields={'spell': 707579},
                          phase_auras=[[STACKS, 0, 'owned_turret', 'caster'], [SCRAP, 80, 'caster', 'caster']])
        scenario, [expectation] = behaviour_scenario(load_class_file(TINKER), entry)
        run.validate(scenario)
        steps = scenario['steps']
        opening = next(index for index, step in enumerate(steps) if step['action'] == 'encounter_start')
        self.assertEqual(steps[opening - 1], {'action': 'set_aura', 'actor': 'caster', 'spell': SCRAP, 'stacks': 80})
        self.assertEqual(expectation.model[aura_timeline.NAME],
                         {'aura': SCRAP, 'holder': 'caster', 'judge': 'gain', 'amount': 5, 'ignore_steps': [-1],
                          'source': '707579 MiscValue 5'})
        self.assertIn('every step other than the ignored ones (-1) is exactly +5', scenario['contract'])

    def test_the_cap_model_keeps_its_keys(self):
        _, [expectation] = behaviour_scenario(load_class_file(TINKER), z15_entry(CAP))
        self.assertEqual(set(expectation.model[aura_timeline.NAME]),
                         {'aura', 'holder', 'judge', 'cap', 'window', 'source'})

    def test_another_dummy_entry_is_refused(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(TINKER), z15_entry(CAP, target_entry=6))


class AuraTimelineParseTests(unittest.TestCase):
    def test_refused_inputs(self):
        for raw in ({**CAP, 'cap': 1}, {**CAP, 'window': [1, 2]}, {**CAP, 'judge': 'other'},
                    {**EXPIRY, 'window': [8400, 7600]}, {**EXPIRY, 'cap': 5}, {**CAP, 'stop_aura': PACIFIED},
                    {**EXPIRY, 'stop_aura': 0}, {**CAP, 'source': ' '}, {**CAP, 'extra': 1},
                    {key: value for key, value in CAP.items() if key != 'holder'},
                    {**GAIN, 'amount': 0}, {**GAIN, 'amount': True}, {**GAIN, 'amount': '5'},
                    {key: value for key, value in GAIN.items() if key != 'amount'}, {**GAIN, 'ignore_steps': [0]},
                    {**GAIN, 'ignore_steps': [5]}, {**GAIN, 'ignore_steps': [-1, -1]},
                    {**GAIN, 'ignore_steps': -1}, {**GAIN, 'cap': 5}, {**GAIN, 'window': [1, 2]},
                    {**GAIN, 'stop_aura': PACIFIED}, {**CAP, 'amount': 5}, {**EXPIRY, 'ignore_steps': [-1]}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                aura_timeline.parse(raw)

    def test_the_gain_judge_without_ignored_steps(self):
        self.assertEqual(aura_timeline.parse({**GAIN, 'ignore_steps': []}).ignore_steps, ())
        without = {key: value for key, value in GAIN.items() if key != 'ignore_steps'}
        self.assertEqual(aura_timeline.parse(without).amount, 5)


class AuraTimelineVerdictTests(unittest.TestCase):
    def test_the_cap_is_held_by_a_further_application_at_the_cap(self):
        events = [applied(100 * index, min(index, 5)) for index in range(1, 7)]
        verdict = judged(CAP, events)
        self.assertEqual(verdict.status, 'ok')
        self.assertIn('1 further applications at the cap', verdict.explanation)

    def test_stacks_above_the_cap_alert(self):
        self.assertEqual(judged(CAP, [applied(100 * index, index) for index in range(1, 7)]).status, 'alert')

    def test_a_cap_reached_once_or_never_is_unmeasured(self):
        for events in ([applied(100 * index, index) for index in range(1, 6)],
                       [applied(100, 4), applied(200, 5), removed(300), applied(400, 5)], []):
            with self.subTest(events=len(events)):
                self.assertEqual(judged(CAP, events).status, 'unmeasured')

    def test_events_of_other_units_or_auras_are_ignored(self):
        events = [applied(100, 5, target='dummy'), applied(200, 5, target='dummy'), applied(300, 5, spell=1)]
        self.assertEqual(judged(CAP, events).status, 'unmeasured')

    def test_each_expiry_is_timed_from_the_last_application_before_it(self):
        events = [applied(1000, 1), applied(3000, 2), removed(11000), applied(20000, 1), removed(27990)]
        verdict = judged(EXPIRY, events)
        self.assertEqual(verdict.status, 'ok')
        self.assertIn('2 expiries, 7990..8000 ms', verdict.explanation)

    def test_an_expiry_outside_the_window_alerts(self):
        self.assertEqual(judged(EXPIRY, [applied(1000, 1), removed(10000)]).status, 'alert')

    def test_no_expiry_or_another_removal_mode_is_unmeasured(self):
        for events in ([applied(1000, 1)], [applied(1000, 1), removed(9000, mode=1)], [removed(9000)]):
            with self.subTest(events=events):
                self.assertEqual(judged(EXPIRY, events).status, 'unmeasured')

    def test_seeded_grants_of_exactly_the_amount_between_drain_ticks_are_ok(self):
        events = drained(80, 10) + [stacked(2100, 70, 75)] + drained(75, 10, at=2100) + [stacked(4200, 65, 70)]
        verdict = judged(GAIN, events)
        self.assertEqual(verdict.status, 'ok')
        self.assertIn('22 stack steps, 20 ignored (-1), 2 judged against +5', verdict.explanation)

    def test_mutant_grant_of_another_amount_alerts(self):
        for step in (4, 6, 10, 3):
            with self.subTest(step=step):
                events = drained(80, 3) + [stacked(700, 77, 77 + step)] + [stacked(900, 70, 75)]
                verdict = judged(GAIN, events)
                self.assertEqual(verdict.status, 'alert')
                self.assertIn(f'steps {step:+d} differ from +5', verdict.explanation)

    def test_mutant_drain_of_another_size_alerts(self):
        self.assertEqual(judged(GAIN, [stacked(200, 80, 78), stacked(400, 78, 83)]).status, 'alert')

    def test_drain_only_or_other_units_and_auras_are_unmeasured(self):
        for events in (drained(80, 20), [], [stacked(100, 70, 75, target='dummy'), stacked(200, 70, 75, spell=1)],
                       [stacked(100, 70, 70)]):
            with self.subTest(events=len(events)):
                self.assertEqual(judged(GAIN, events).status, 'unmeasured')

    def test_application_and_removal_events_are_not_steps(self):
        self.assertEqual(judged(GAIN, [applied(100, 80, target='caster', spell=SCRAP)]).status, 'unmeasured')

    def test_an_alert_or_unmeasured_base_verdict_is_kept(self):
        events = [applied(1000, 1), removed(9000)]
        self.assertEqual(judged(EXPIRY, events, status='alert').status, 'alert')
        self.assertEqual(judged(EXPIRY, [], status='unmeasured').explanation, 'base')


if __name__ == '__main__':
    unittest.main()
