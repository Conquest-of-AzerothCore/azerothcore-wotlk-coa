import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

IMPCALLER = 706755
CALL_HELLFIRE_IMP = 804883
REPLACEMENT = 707666


def impcaller_entry(**changes) -> dict:
    return {'kind': 'metric_delta', 'spell': IMPCALLER,
            'name': 'Impcaller (Call: Hellfire Imp is cast as Impcaller)', 'variant': 'transform',
            'label_suffix': 'transform', 'quote': 'Transforms your Call: Hellfire Imp into Impcaller.',
            'target': 'caster', 'metric': 'temporary_spell_replacement', 'fields': {'spell': CALL_HELLFIRE_IMP},
            'before_expected': CALL_HELLFIRE_IMP, 'expected': REPLACEMENT, 'tolerance': 0, 'wait_ms': 3500,
            'expire_ms': 500, 'void_on_cast_failure': True, 'observe_source': 'AscensionTalentReplacementData.h',
            'trigger_spell': 60235, 'gate_spell': IMPCALLER, 'specialization': 17,
            'learn_after_specialization': [CALL_HELLFIRE_IMP], 'measure_actor': 'caster', **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class LearnAfterSpecializationTests(unittest.TestCase):
    def build(self, **changes):
        return behaviour_scenario(load_class_file(17), impcaller_entry(**changes))

    def judged(self, before, after, **changes):
        _, [expectation] = self.build(**changes)
        values = {}
        if before is not None:
            values[expectation.model['before_label']] = before
        if after is not None:
            values[expectation.model['after_label']] = after
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_learns_run_after_specialization_and_before_the_before_reading(self):
        scenario, [expectation] = self.build()
        run.validate(scenario)
        steps = scenario['steps']
        labels = [step.get('label') for step in steps]
        switched = [index for index, step in enumerate(steps) if step['action'] == 'specialization']
        learned = [index for index, step in enumerate(steps)
                   if step == {'action': 'learn', 'actor': 'caster', 'spell': CALL_HELLFIRE_IMP}]
        talent = steps.index({'action': 'learn', 'actor': 'caster', 'spell': IMPCALLER})
        self.assertEqual(len(switched), 1)
        self.assertEqual(len(learned), 1)
        self.assertLess(switched[0], learned[0])
        self.assertLess(learned[0], labels.index(expectation.model['before_label']))
        self.assertLess(labels.index(expectation.model['before_label']), talent)
        self.assertLess(talent, labels.index(expectation.model['after_label']))
        self.assertIn(f'{[CALL_HELLFIRE_IMP]} are learned before the before reading', scenario['contract'])

    def test_after_unlearn_after_specialization(self):
        scenario, _ = self.build(unlearn_after_specialization=[REPLACEMENT])
        steps = scenario['steps']
        unlearned = steps.index({'action': 'unlearn', 'actor': 'caster', 'spell': REPLACEMENT})
        learned = steps.index({'action': 'learn', 'actor': 'caster', 'spell': CALL_HELLFIRE_IMP})
        self.assertLess(unlearned, learned)

    def test_without_the_option_the_learn_stays_before_the_switch(self):
        entry = {key: value for key, value in impcaller_entry().items() if key != 'learn_after_specialization'}
        scenario, _ = behaviour_scenario(load_class_file(17), {**entry, 'learn': [CALL_HELLFIRE_IMP]})
        steps = scenario['steps']
        learned = [index for index, step in enumerate(steps)
                   if step == {'action': 'learn', 'actor': 'caster', 'spell': CALL_HELLFIRE_IMP}]
        switched = next(index for index, step in enumerate(steps) if step['action'] == 'specialization')
        self.assertEqual(len(learned), 1)
        self.assertLess(learned[0], switched)
        self.assertNotIn('are learned before the before reading', scenario['contract'])

    def test_replacement_after_the_talent_is_ok_and_mutants_alert(self):
        self.assertEqual(self.judged(CALL_HELLFIRE_IMP, REPLACEMENT).status, 'ok')
        self.assertEqual(self.judged(CALL_HELLFIRE_IMP, CALL_HELLFIRE_IMP).status, 'alert')
        self.assertEqual(self.judged(REPLACEMENT, REPLACEMENT).status, 'alert')
        self.assertEqual(self.judged(0.0, REPLACEMENT).status, 'alert')
        self.assertEqual(self.judged(CALL_HELLFIRE_IMP, None).status, 'alert')

    def test_refused_inputs(self):
        for raw in ([], [0], ['804883'], [CALL_HELLFIRE_IMP, CALL_HELLFIRE_IMP], CALL_HELLFIRE_IMP, [True]):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                self.build(learn_after_specialization=raw)
        without_spec = {key: value for key, value in impcaller_entry().items() if key != 'specialization'}
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(17), without_spec)


if __name__ == '__main__':
    unittest.main()
