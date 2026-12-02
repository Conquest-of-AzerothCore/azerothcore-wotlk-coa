import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

HAND_OF_ELUNE = 801990
MOON_ARROW = 803925
LUNAR_SWIFTNESS = {
    'spell': 503779, 'kind': 'cast_time_cut', 'name': 'Lunar Swiftness (Hand of Elune cast time -20%)',
    'label_suffix': 'cast_time_cut', 'quote': 'now reduces the cast time of the next Hand of Elune',
    'cast_spell': HAND_OF_ELUNE, 'cast_target': 'caster', 'expected_pct': 20, 'windows': [[1900, 2150], [1500, 1750]],
    'repeats': 2, 'treatment_learn': [503779], 'treatment_casts': [{'spell': MOON_ARROW, 'target': 'dummy'}]}
WINDOW_LOWS = {'control': 1900, 'treatment': 1500}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CastTimeCutTests(unittest.TestCase):
    def built(self, **changes):
        return behaviour_scenario(load_class_file(26), {**LUNAR_SWIFTNESS, **changes})

    def judged(self, ends: dict) -> str:
        _, [expectation] = self.built()
        values = {}
        for arm, samples in expectation.model['samples'].items():
            for index, phase in enumerate(samples):
                start = 100000.0 * (index + 1) + (50000.0 if arm == 'treatment' else 0.0)
                values[phase['start']] = start
                for poll, (time_label, casting_label) in enumerate(phase['polls']):
                    at = start + WINDOW_LOWS[arm] + poll
                    values[time_label], values[casting_label] = at, 1.0 if at - start < ends[arm][index] else 0.0
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status

    def test_every_cast_start_is_stamped_and_each_treatment_cast_follows_a_moon_arrow(self):
        scenario, [expectation] = self.built()
        steps = run.validate(scenario, run.SIMULATED_CLOCK)['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        self.assertEqual([steps[index]['spell'] for index in casts],
                         [HAND_OF_ELUNE, HAND_OF_ELUNE, MOON_ARROW, HAND_OF_ELUNE, MOON_ARROW, HAND_OF_ELUNE])
        for index in casts:
            if steps[index]['spell'] == HAND_OF_ELUNE:
                self.assertEqual(steps[index - 1]['metric'], 'game_time_ms')
                self.assertTrue(steps[index - 1]['label'].endswith(' start'))
        learn = next(index for index, step in enumerate(steps)
                     if step['action'] == 'learn' and step['spell'] == 503779)
        self.assertLess(casts[1], learn)
        self.assertLess(learn, casts[2])
        self.assertEqual([len(sample['polls']) for arm in ('control', 'treatment')
                          for sample in expectation.model['samples'][arm]], [251, 251, 251, 251])
        self.assertEqual(expectation.model['contrast'], 'learned')
        self.assertIn('cut the cast time by 20%', scenario['contract'])

    def test_a_fifth_cut_is_ok(self):
        self.assertEqual(self.judged({'control': [2000, 2001], 'treatment': [1600, 1601]}), 'ok')

    def test_mutant_no_cut_or_half_the_cut_alerts(self):
        self.assertEqual(self.judged({'control': [2000, 2001], 'treatment': [1999, 2000]}), 'alert')
        self.assertEqual(self.judged({'control': [2000, 2001], 'treatment': [1800, 1801]}), 'alert')

    def test_a_cast_past_its_window_bounds_the_cut_and_decides_only_outside_the_band(self):
        self.assertEqual(self.judged({'control': [2000, 2160], 'treatment': [1640, 1641]}), 'unmeasured')
        self.assertEqual(self.judged({'control': [2000, 2001], 'treatment': [1600, 9999]}), 'alert')

    def test_refused_inputs(self):
        refused = {
            'instant cast spell': {'cast_spell': 801132, 'cast_target': 'dummy'},
            'window misses the end': {'windows': [[2100, 2300], [1500, 1750]]},
            'one repeat': {'repeats': 1},
            'no treatment': {'treatment_learn': [], 'treatment_casts': []},
            'one window': {'windows': [[1900, 2150]]},
            'bad cast': {'treatment_casts': [{'spell': MOON_ARROW, 'target': 'ally'}]},
        }
        for why, changes in refused.items():
            with self.subTest(why), self.assertRaises(ValueError):
                self.built(**changes)


if __name__ == '__main__':
    unittest.main()
