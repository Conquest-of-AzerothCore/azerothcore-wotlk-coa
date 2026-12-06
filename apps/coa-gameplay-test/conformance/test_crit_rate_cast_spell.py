import unittest

from behaviours import behaviour_scenario
from compare import Verdict, judge_behaviour
from profile import DBC_DIR, load_fixture_class_file
from pathlib import Path
import sys

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run

POUCH_OF_STARDUST = 504694
LUNAR_LANCE = 801132
SCATTERED_STAR_HIT = 804995
SCATTERED_STARS = 804378
SPELL_PENETRATION = 823764
TRIALS = 6
ENTRY = {'spell': POUCH_OF_STARDUST, 'kind': 'crit_rate', 'name': 'Pouch of Stardust (consumed star critical chance)',
         'variant': 'star_crit_chance', 'label_suffix': 'star_crit_chance',
         'quote': 'Increases the critical strike chance and critical damage of consumed Scattered Stars by $s1%.',
         'expected': 10, 'observe_spell': SCATTERED_STAR_HIT, 'cast_spell': LUNAR_LANCE, 'cast_power': 2000,
         'dummy_distance': 20, 'target_auras': [[SCATTERED_STARS, 1]],
         'control': {'auras': [[SPELL_PENETRATION, 1]], 'wait_ms': 3500},
         'treatment': {'auras': [[SPELL_PENETRATION, 1], [POUCH_OF_STARDUST, 1]], 'wait_ms': 3500},
         'trials': TRIALS}
STARS = {'action': 'set_aura', 'actor': 'caster', 'spell': SCATTERED_STARS, 'stacks': 1, 'target': 'dummy',
         'caster': 'caster'}


class FakeRun:
    def __init__(self, values: dict):
        self.values = values
        self.key = 'fake'
        self.status = 'completed'
        self.message = ''
        self.steps = []
        self.max_step_ms = None
        self.cast_failures = {}


def casts(steps: list[dict], spell: int) -> list[int]:
    return [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == spell]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CritRateCastSpellTests(unittest.TestCase):
    def built(self, entry: dict = ENTRY):
        scenario, expectations = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        return scenario, expectations

    def test_every_trial_casts_the_cast_spell_on_the_prepared_target_and_counts_the_observed_hits(self):
        scenario, [expectation] = self.built()
        steps = scenario['steps']
        lances = casts(steps, LUNAR_LANCE)
        self.assertEqual(len(lances), 2 * TRIALS)
        self.assertEqual(casts(steps, SCATTERED_STAR_HIT), [])
        for cast in lances:
            self.assertEqual(steps[cast]['target'], 'dummy')
            previous = max(index for index in lances + [-1] if index < cast)
            self.assertIn(STARS, steps[previous + 1:cast])
        reads = [step for step in steps if step.get('metric') == 'spell_damage_count']
        self.assertEqual({(step['spell'], step['target']) for step in reads}, {(SCATTERED_STAR_HIT, 'dummy')})
        self.assertEqual(len(reads), 8)
        learned = [step['spell'] for step in steps if step['action'] == 'learn']
        self.assertIn(LUNAR_LANCE, learned)
        self.assertNotIn(SCATTERED_STAR_HIT, learned)
        self.assertEqual(expectation.model['cast_spell'], LUNAR_LANCE)
        self.assertNotIn('observed', expectation.model)
        self.assertTrue(scenario['contract'].startswith(f'{TRIALS} casts of {LUNAR_LANCE} by caster at dummy'))
        self.assertIn(f'every arm casts {LUNAR_LANCE} and counts the hits of its observed spell', scenario['contract'])
        self.assertIn(f'the fixture auras [(804378, 1)] are set on the dummy', scenario['contract'])

    def test_without_a_cast_spell_the_model_and_contract_name_no_cast_spell(self):
        entry = {key: value for key, value in ENTRY.items() if key not in ('cast_spell', 'target_auras')}
        scenario, [expectation] = self.built({**entry, 'observe_spell': LUNAR_LANCE})
        self.assertNotIn('cast_spell', expectation.model)
        self.assertNotIn('every arm casts', scenario['contract'])
        self.assertNotIn(SCATTERED_STARS, [step.get('spell') for step in scenario['steps']])

    def test_refusals(self):
        with self.assertRaisesRegex(ValueError, 'cast_spell'):
            behaviour_scenario(load_fixture_class_file(23), {**ENTRY, 'cast_spell': SCATTERED_STAR_HIT})
        with self.assertRaisesRegex(ValueError, 'cast_wait_ms'):
            behaviour_scenario(load_fixture_class_file(23), {**ENTRY, 'cast_wait_ms': 3500})
        with self.assertRaisesRegex(ValueError, 'no forced crit'):
            behaviour_scenario(load_fixture_class_file(23), {**ENTRY, 'force_crit': 'spell'})

    def judged(self, treatment_crits: int, hits: int = 30000) -> str:
        _, [expectation] = self.built()
        values = {}
        for arm, crits in (('control', hits // 10), ('treatment', treatment_crits)):
            marks = expectation.model['reads'][arm]
            values.update({marks['start']['hits']: 0.0, marks['start']['crits']: 0.0,
                           marks['end']['hits']: float(hits), marks['end']['crits']: float(crits)})
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        return judge_behaviour(base, FakeRun(values), expectation).status

    def test_the_stated_ten_points_pass_and_no_change_alerts(self):
        self.assertEqual(self.judged(6000), 'ok')
        self.assertEqual(self.judged(3000), 'alert')


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CritRateArmRouteTests(unittest.TestCase):
    ROUTED = {**{key: value for key, value in ENTRY.items() if key not in ('cast_spell', 'target_auras')},
              'control': {'auras': [[SPELL_PENETRATION, 1]], 'observe_spell': LUNAR_LANCE},
              'treatment': {'auras': [[SPELL_PENETRATION, 1]], 'cast_spell': LUNAR_LANCE, 'wait_ms': 3500}}

    def built(self, entry: dict):
        scenario, expectations = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        return scenario, expectations

    def test_an_arm_cast_spell_starts_the_arm_hits_while_the_other_arm_casts_its_observed_spell(self):
        scenario, [expectation] = self.built(self.ROUTED)
        steps = scenario['steps']
        lances = casts(steps, LUNAR_LANCE)
        self.assertEqual(len(lances), 2 * TRIALS)
        self.assertEqual(casts(steps, SCATTERED_STAR_HIT), [])
        reads = [step for step in steps if step.get('metric') == 'spell_damage_count']
        self.assertEqual([step['spell'] for step in reads], [LUNAR_LANCE] * 4 + [SCATTERED_STAR_HIT] * 4)
        learned = [step['spell'] for step in steps if step['action'] == 'learn']
        self.assertIn(LUNAR_LANCE, learned)
        self.assertNotIn(SCATTERED_STAR_HIT, learned)
        self.assertEqual(expectation.model['cast_spells'], {'control': LUNAR_LANCE, 'treatment': LUNAR_LANCE})
        self.assertIn(f'the treatment arm casts {LUNAR_LANCE} and counts the hits of {SCATTERED_STAR_HIT} it starts',
                      scenario['contract'])

    def test_an_arm_target_entry_casts_at_and_reads_a_second_creature(self):
        entry = {**ENTRY, 'control': {**ENTRY['control'], 'target_entry': 6}}
        scenario, [expectation] = self.built(entry)
        self.assertEqual([(creature['id'], creature['entry']) for creature in scenario['creatures']],
                         [('dummy', 36), ('dummy_6', 6)])
        steps = scenario['steps']
        lances = casts(steps, LUNAR_LANCE)
        self.assertEqual([steps[index]['target'] for index in lances], ['dummy_6'] * TRIALS + ['dummy'] * TRIALS)
        reads = [step for step in steps if step.get('metric') == 'spell_damage_count']
        self.assertEqual([step['target'] for step in reads], ['dummy_6'] * 4 + ['dummy'] * 4)
        stars = [step for step in steps if step['action'] == 'set_aura' and step.get('spell') == SCATTERED_STARS]
        self.assertEqual([step['target'] for step in stars], ['dummy_6'] * TRIALS + ['dummy'] * TRIALS)
        self.assertEqual(expectation.model['target_entries'], {'control': 6, 'treatment': 36})
        self.assertIn('the control arm casts at and reads its hits on dummy_6, a second creature of entry 6',
                      scenario['contract'])

    def test_without_arm_routes_the_model_names_none(self):
        _, [expectation] = self.built(ENTRY)
        self.assertNotIn('cast_spells', expectation.model)
        self.assertNotIn('target_entries', expectation.model)

    def test_arm_route_refusals(self):
        fixture = load_fixture_class_file(23)
        for arm in ({'observe_spell': LUNAR_LANCE, 'cast_spell': LUNAR_LANCE}, {'target_entry': 0},
                    {'cast_spell': '801132'}):
            with self.subTest(arm=arm), self.assertRaises(ValueError):
                behaviour_scenario(fixture, {**self.ROUTED, 'control': {**self.ROUTED['control'], **arm}})
        same = {**ENTRY, 'control': {**ENTRY['control'], 'target_entry': 6},
                'treatment': {**ENTRY['control'], 'target_entry': 6}}
        with self.assertRaisesRegex(ValueError, 'two different arms'):
            behaviour_scenario(fixture, same)


if __name__ == '__main__':
    unittest.main()
