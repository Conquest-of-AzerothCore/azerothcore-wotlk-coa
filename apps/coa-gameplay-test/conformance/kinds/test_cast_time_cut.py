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


STARFIRE_SHOT = 804469
STAR = {'action': 'set_aura', 'actor': 'caster', 'spell': 804378, 'stacks': 1, 'target': 'dummy', 'caster': 'caster'}
MARKSMAN = {
    'spell': 680801, 'kind': 'cast_time_cut', 'name': 'Marksman (Starfire Shot cast time -0.5 sec)',
    'label_suffix': 'starfire_cast', 'quote': 'Reduces the cast time of Starfire Shot by', 'cast_spell': STARFIRE_SHOT,
    'cast_target': 'dummy', 'cast_power': 2000, 'dummy_distance': 20, 'base_cast_ms': 1879, 'expected_pct': 20,
    'windows': [[1750, 2000], [1400, 1650]], 'repeats': 2, 'treatment_learn': [680801],
    'target_auras': [[804378, 1]]}
STARFIRE_LOWS = {'control': 1750, 'treatment': 1400}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CastTimeCutTargetAurasTests(unittest.TestCase):
    def built(self, **changes):
        return behaviour_scenario(load_class_file(26), {**MARKSMAN, **changes})

    def judged(self, ends: dict) -> str:
        _, [expectation] = self.built()
        values = {}
        for arm, samples in expectation.model['samples'].items():
            for index, phase in enumerate(samples):
                start = 100000.0 * (index + 1) + (50000.0 if arm == 'treatment' else 0.0)
                values[phase['start']] = start
                for poll, (time_label, casting_label) in enumerate(phase['polls']):
                    at = start + STARFIRE_LOWS[arm] + poll
                    values[time_label], values[casting_label] = at, 1.0 if at - start < ends[arm][index] else 0.0
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status

    def test_the_star_is_set_on_the_dummy_right_before_every_cast_in_both_arms(self):
        scenario, _ = self.built()
        steps = run.validate(scenario, run.SIMULATED_CLOCK)['steps']
        casts = [index for index, step in enumerate(steps)
                 if step['action'] == 'cast' and step['spell'] == STARFIRE_SHOT]
        self.assertEqual(len(casts), 4)
        for index in casts:
            star = max(position for position in range(index) if steps[position] == STAR)
            self.assertFalse(any(step['action'] == 'cast' for step in steps[star + 1:index]))
            self.assertTrue(steps[index - 1]['label'].endswith(' start'))
        self.assertIn('sets [[804378, 1]] (spell, stacks) on the dummy right before every cast of 804469',
                      scenario['contract'])

    def test_mutant_without_the_key_the_scenario_has_no_star_and_is_otherwise_the_same(self):
        plain, plain_expectations = self.built(target_auras=[])
        starred, starred_expectations = self.built()
        self.assertNotIn(STAR, plain['steps'])
        self.assertEqual(plain['steps'], [step for step in starred['steps'] if step != STAR])
        self.assertEqual(plain_expectations, starred_expectations)

    def test_seeded_fifth_cut_off_server_baseline_is_ok_and_an_uncut_cast_alerts(self):
        self.assertEqual(self.judged({'control': [1879, 1880], 'treatment': [1503, 1504]}), 'ok')
        self.assertEqual(self.judged({'control': [1879, 1880], 'treatment': [1650, 1651]}), 'alert')

    def test_base_cast_ms_validation(self):
        for bad in (0, -1, True, '1500'):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                self.built(base_cast_ms=bad)
        with self.assertRaisesRegex(ValueError, 'is instant'):
            behaviour_scenario(load_class_file(26),
                               {**MARKSMAN, 'cast_spell': 801132, 'base_cast_ms': 1500, 'target_auras': []})

    def test_target_auras_need_the_dummy_and_whole_pairs(self):
        for raw in ([804378], [[804378, 0]], [[804378, True]], 'star', [[804378, 1, 2]]):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                self.built(target_auras=raw)
        with self.assertRaisesRegex(ValueError, 'needs the dummy as its target'):
            self.built(cast_target='caster')


if __name__ == '__main__':
    unittest.main()
