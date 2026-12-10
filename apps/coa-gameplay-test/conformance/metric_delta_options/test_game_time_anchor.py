import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

RAVAGE = 803864
QUILLS = 561186


def anchor_entry(**changes) -> dict:
    return {'spell': 800077, 'name': 'Barbed Quills (a Quills hit extends Ravage)', 'kind': 'metric_delta',
            'label_suffix': 'extend_ravage', 'quote': 'and extends their duration by $/1000;561161s1 sec.',
            'trigger_spell': QUILLS, 'setup_casts': [RAVAGE], 'setup_target': 'dummy', 'setup_wait_ms': 1600,
            'target': 'dummy', 'measure_actor': 'dummy', 'cast_power': 100, 'metric': 'aura',
            'fields': {'spell': RAVAGE, 'caster': 'caster'}, 'before_expected': 0, 'expected': 1,
            'after_expiry_expected': 0, 'wait_ms': 12000, 'expiry_wait_ms': 700,
            'game_time': {'after': [11800, 12300], 'expired': [12500, 13000]},
            'game_time_anchor': {'setup_spell': RAVAGE, 'after': [13450, 13950], 'expired': [14150, 14650],
                                 'source': 'Ravage 12000 ms plus 2000 ms'},
            'gate_timing': 'start', 'trigger_only_after': True, **changes}


def without_anchor() -> dict:
    return {key: value for key, value in anchor_entry().items() if key != 'game_time_anchor'}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class GameTimeAnchorTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.class_file = load_class_file(21)

    def scenario(self, entry: dict):
        return behaviour_scenario(self.class_file, entry)

    def test_the_setup_cast_is_stamped_and_the_trigger_stamp_stays(self):
        scenario, [expectation] = self.scenario(anchor_entry())
        run.validate(scenario)
        steps = scenario['steps']
        labels = [step.get('label') for step in steps]
        anchor = labels.index('800077 game_time setup 803864')
        self.assertEqual(steps[anchor]['metric'], 'game_time_ms')
        self.assertEqual((steps[anchor + 1]['action'], steps[anchor + 1]['spell']), ('cast', RAVAGE))
        self.assertGreater(anchor, labels.index(expectation.model['before_label']))
        cast_stamp = labels.index('800077 game_time cast')
        self.assertEqual((steps[cast_stamp + 1]['action'], steps[cast_stamp + 1]['spell']), ('cast', QUILLS))
        self.assertLess(anchor, cast_stamp)

    def test_without_the_option_only_the_stamp_is_missing(self):
        with_option, _ = self.scenario(anchor_entry())
        plain, _ = self.scenario(without_anchor())
        stamped = [step for step in with_option['steps'] if step.get('label') != '800077 game_time setup 803864']
        self.assertEqual(stamped, plain['steps'])

    def judged(self, anchor_ms: float, after_ms: float, expired_ms: float | None, after: float = 1) -> str:
        _, [expectation] = self.scenario(anchor_entry())
        model = expectation.model
        values = {model['before_label']: 0, model['after_label']: after, model['expired_label']: 0,
                  '800077 game_time cast': 1600, '800077 game_time after': after_ms}
        if anchor_ms is not None:
            values['800077 game_time setup 803864'] = anchor_ms
        if expired_ms is not None:
            values['800077 game_time expired'] = expired_ms
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status

    def test_the_reads_must_lie_in_their_windows_from_the_setup_cast(self):
        self.assertEqual(self.judged(0, 13650, 14350), 'ok')
        self.assertEqual(self.judged(250, 13650, 14350), 'alert')
        self.assertEqual(self.judged(-150, 13650, 14550), 'alert')
        self.assertEqual(self.judged(-150, 13650, 14350), 'ok')
        self.assertEqual(self.judged(None, 13650, 14350), 'unmeasured')

    def test_a_failed_reading_stays_an_alert(self):
        self.assertEqual(self.judged(0, 13650, 14350, after=0), 'alert')

    def test_refused_inputs(self):
        anchor = anchor_entry()['game_time_anchor']
        refused = [
            {'game_time_anchor': {**anchor, 'setup_spell': QUILLS}},
            {'game_time_anchor': {**anchor, 'setup_spell': 803851}},
            {'game_time_anchor': {key: value for key, value in anchor.items() if key != 'expired'}},
            {'game_time_anchor': {**anchor, 'after': [13950, 13450]}},
            {'game_time_anchor': {**anchor, 'expired': [13900, 14650]}},
            {'game_time_anchor': {**anchor, 'source': ' '}},
            {'game_time_anchor': {**anchor, 'window': [1, 2]}},
            {'game_time': None},
        ]
        for changes in refused:
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.scenario(anchor_entry(**changes))

    def test_the_model_names_the_stamps(self):
        _, [expectation] = self.scenario(anchor_entry())
        anchor = expectation.model['game_time_anchor']
        self.assertEqual(anchor['anchor_label'], '800077 game_time setup 803864')
        self.assertEqual([read[:2] for read in anchor['reads']],
                         [['after', '800077 game_time after'], ['expired', '800077 game_time expired']])
        self.assertEqual(anchor['setup_spell'], RAVAGE)



CHRONOLOGICAL = 592008
GREATNESS = 60229
LEARN_STAMP = '592008 game_time learn 592008'


def learn_entry(**changes) -> dict:
    return {'spell': CHRONOLOGICAL, 'name': 'Chronological (542728 at 18 s and 22 s after the learn)',
            'kind': 'metric_delta', 'label_suffix': 'chron_tick_one', 'quote': 'Every $t1 sec,',
            'trigger_spell': GREATNESS, 'gate_spell': CHRONOLOGICAL, 'target': 'caster', 'measure_actor': 'caster',
            'gate_timing': 'start', 'trigger_only_after': True, 'metric': 'aura', 'fields': {'spell': 542728}, 'before_expected': 0,
            'expected': 0, 'after_expiry_expected': 1, 'tolerance': 0, 'wait_ms': 17500, 'expiry_wait_ms': 4000,
            'expire_ms': 500, 'game_time': {'after': [17000, 19000], 'expired': [20500, 24500]},
            'game_time_anchor': {'learn': True, 'after': [17500, 19500], 'expired': [21000, 25000],
                                 'source': 'amplitude 20000 ms, buff 10000 ms'}, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class LearnAnchorTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.class_file = load_class_file(22)

    def scenario(self, entry: dict):
        return behaviour_scenario(self.class_file, entry)

    def test_the_gate_learn_is_stamped_before_the_before_reading_and_the_trigger(self):
        scenario, [expectation] = self.scenario(learn_entry())
        run.validate(scenario)
        steps = scenario['steps']
        labels = [step.get('label') for step in steps]
        anchor = labels.index(LEARN_STAMP)
        self.assertEqual(steps[anchor]['metric'], 'game_time_ms')
        self.assertEqual((steps[anchor + 1]['action'], steps[anchor + 1]['spell']), ('learn', CHRONOLOGICAL))
        self.assertLess(anchor, labels.index(expectation.model['before_label']))
        self.assertLess(anchor, labels.index('592008 game_time cast'))
        self.assertIn('right before the learn of 592008', scenario['contract'])

    def test_without_the_option_only_the_stamp_is_missing(self):
        with_option, _ = self.scenario(learn_entry())
        plain, _ = self.scenario({key: value for key, value in learn_entry().items() if key != 'game_time_anchor'})
        self.assertEqual([step for step in with_option['steps'] if step.get('label') != LEARN_STAMP], plain['steps'])

    def judged(self, learn_ms: float | None, after_ms: float, expired_ms: float) -> str:
        _, [expectation] = self.scenario(learn_entry())
        model = expectation.model
        values = {model['before_label']: 0, model['after_label']: 0, model['expired_label']: 1,
                  '592008 game_time cast': 500, '592008 game_time after': after_ms,
                  '592008 game_time expired': expired_ms}
        if learn_ms is not None:
            values[LEARN_STAMP] = learn_ms
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status

    def test_the_reads_are_judged_from_the_learn(self):
        self.assertEqual(self.judged(0, 18500, 22500), 'ok')
        self.assertEqual(self.judged(-1500, 18500, 22500), 'alert')
        self.assertEqual(self.judged(None, 18500, 22500), 'unmeasured')

    def test_the_model_names_the_learn(self):
        _, [expectation] = self.scenario(learn_entry())
        anchor = expectation.model['game_time_anchor']
        self.assertEqual((anchor['anchor_label'], anchor['learn'], anchor['anchor_text']),
                         (LEARN_STAMP, True, 'the learn of 592008'))

    def test_refused_inputs(self):
        anchor = learn_entry()['game_time_anchor']
        refused = [
            {'game_time_anchor': {**anchor, 'setup_spell': GREATNESS}},
            {'game_time_anchor': {**anchor, 'learn': False}},
            {'setup_casts': [GREATNESS + 1], 'setup_only_after': True},
        ]
        for changes in refused:
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.scenario(learn_entry(**changes))


if __name__ == '__main__':
    unittest.main()
