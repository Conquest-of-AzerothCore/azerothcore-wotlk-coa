from dataclasses import dataclass
from types import SimpleNamespace
import unittest

from behaviours import behaviour_scenario, metric_delta_label
import metric_delta_options.after_trigger_casts as casts_option
import metric_delta_options.after_trigger_casts_landed as option
from metric_delta_options.test_after_trigger_casts import BEAM, SPLASH, channel_entry
from profile import DBC_DIR, load_fixture_class_file
import run


@dataclass(frozen=True)
class FakeVerdict:
    status: str
    explanation: str


def spec_of(casts: list[dict], trigger: int = BEAM, **changes) -> SimpleNamespace:
    fields = {'spell': BEAM, 'trigger_spell': trigger, 'attack_swings': 0, 'setup_casts': (),
              'options': ((casts_option.NAME, casts_option.parse(casts)),), **changes}
    return SimpleNamespace(**fields)


def judged(counts: list[dict], values: dict, status: str = 'ok') -> FakeVerdict:
    return option.verdict(FakeVerdict(status, 'base'), SimpleNamespace(values=values), counts)


ONE = [{'spell': SPLASH, 'pet': False, 'casts': 1, 'mark': 'm', 'reading': 'r'}]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AfterTriggerCastsLandedScenarioTests(unittest.TestCase):
    def test_the_count_is_marked_before_the_trigger_and_read_after_the_reading(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23),
                                                     channel_entry(**{option.NAME: True}))
        run.validate(scenario)
        steps = scenario['steps']
        labels = [step.get('label') for step in steps]
        mark = labels.index(f'{BEAM} {option.NAME} {SPLASH} at the trigger')
        reading = labels.index(f'{BEAM} {option.NAME} {SPLASH} at the reading')
        trigger = max(index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == BEAM)
        self.assertLess(mark, trigger)
        self.assertEqual(reading, labels.index(metric_delta_label(SimpleNamespace(
            spell=BEAM, metric='spell_cast_count'), 'after')) + 1)
        self.assertEqual(labels.count(f'{BEAM} {option.NAME} {SPLASH} at the trigger'), 1)
        self.assertEqual((steps[mark]['metric'], steps[mark]['spell']), ('spell_go_count', SPLASH))
        self.assertEqual(expectation.model[option.NAME][0]['casts'], 1)
        self.assertIn('After trigger casts landed', scenario['contract'])

    def test_an_entry_without_the_option_is_unchanged(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), channel_entry())
        self.assertNotIn('spell_go_count', [step.get('metric') for step in scenario['steps']])

    def test_a_shared_setup_cast_is_refused(self):
        entry = channel_entry(**{option.NAME: True})
        entry['after_trigger_casts'] = [{'spell': 801664, 'target': 'caster', 'delay_ms': 1700}]
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), entry)


class AfterTriggerCastsLandedCountTests(unittest.TestCase):
    def test_the_trigger_counts_when_it_is_the_same_spell(self):
        casts = [{'spell': BEAM, 'delay_ms': 0}, {'spell': SPLASH, 'delay_ms': 0}, {'spell': SPLASH, 'delay_ms': 0}]
        self.assertEqual(option.counted_casts(spec_of(casts)), {(BEAM, False): 2, (SPLASH, False): 2})

    def test_pet_casts_are_counted_apart_and_charm_casts_not_at_all(self):
        casts = [{'spell': SPLASH, 'target': 'dummy', 'delay_ms': 0, 'pet': True},
                 {'spell': SPLASH, 'delay_ms': 0, 'charm': True}]
        self.assertEqual(option.counted_casts(spec_of(casts, trigger=SPLASH)), {(SPLASH, True): 1})

    def test_refused_entries(self):
        charm_only = spec_of([{'spell': SPLASH, 'delay_ms': 0, 'charm': True}])
        swings = spec_of([{'spell': SPLASH, 'delay_ms': 0}], attack_swings=3)
        shared = spec_of([{'spell': SPLASH, 'delay_ms': 0}], setup_casts=(SPLASH,))
        bare = SimpleNamespace(spell=BEAM, trigger_spell=BEAM, attack_swings=0, setup_casts=(), options=())
        for spec in (charm_only, swings, shared, bare):
            with self.subTest(spec=spec), self.assertRaises(ValueError):
                option.check(spec, True)
        for raw in (False, 1, 'yes'):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                option.parse(raw)


class AfterTriggerCastsLandedVerdictTests(unittest.TestCase):
    def test_every_cast_landed_keeps_the_verdict(self):
        verdict = judged(ONE, {'m': 2, 'r': 3})
        self.assertEqual(verdict.status, 'ok')
        self.assertIn(f'after_trigger_casts landed ({SPLASH}: 1 of 1 casts)', verdict.explanation)

    def test_a_refused_silent_or_unread_cast_is_unmeasured(self):
        for values in ({'m': 2, 'r': 2}, {'m': 2}, {}):
            for status in ('ok', 'alert'):
                with self.subTest(values=values, status=status):
                    self.assertEqual(judged(ONE, values, status).status, 'unmeasured')

    def test_an_unmeasured_verdict_is_kept(self):
        self.assertEqual(judged(ONE, {}, 'unmeasured').explanation, 'base')


if __name__ == '__main__':
    unittest.main()
