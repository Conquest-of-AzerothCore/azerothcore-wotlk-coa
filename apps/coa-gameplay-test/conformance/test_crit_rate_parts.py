import random
import unittest

from behaviours import BEHAVIOUR_CRIT_RATE, behaviour_scenario
from compare import Verdict, behaviour_crit_rate_pooled_verdict, behaviour_crit_rate_verdict, compare, pooled_parts
from profile import DBC_DIR, load_fixture_class_file
from test_compare import Workspace, assert_step, constant_reader

POUCH_OF_STARDUST = 504694
LUNAR_LANCE = 801132
SCATTERED_STAR_HIT = 804995
SCATTERED_STARS = 804378
SPELL_PENETRATION = 823764
TRIALS = 6
HITS_PER_PART = 1000
CONTROL_SHARE, TREATMENT_SHARE = 0.03, 0.13
ENTRY = {'spell': POUCH_OF_STARDUST, 'kind': 'crit_rate', 'name': 'Pouch of Stardust (consumed star critical chance)',
         'variant': 'star_crit_chance', 'label_suffix': 'star_crit_chance',
         'quote': 'Increases the critical strike chance and critical damage of consumed Scattered Stars by $s1%.',
         'expected': 10, 'observe_spell': SCATTERED_STAR_HIT, 'cast_spell': LUNAR_LANCE, 'cast_power': 2000,
         'dummy_distance': 20, 'target_auras': [[SCATTERED_STARS, 4]],
         'control': {'auras': [[SPELL_PENETRATION, 1]], 'wait_ms': 5000},
         'treatment': {'auras': [[SPELL_PENETRATION, 1], [POUCH_OF_STARDUST, 1]], 'wait_ms': 5000},
         'trials': TRIALS}


class FakeRun:
    def __init__(self, values: dict):
        self.values = values
        self.key = 'fake'
        self.status = 'completed'
        self.message = ''
        self.steps = []
        self.max_step_ms = None
        self.cast_failures = {}


def seeded_part(model: dict, seed: int, treatment_share: float = TREATMENT_SHARE) -> dict[str, float]:
    draw = random.Random(seed)
    values = {}
    for arm, share in (('control', CONTROL_SHARE), ('treatment', treatment_share)):
        marks = model['reads'][arm]
        crits = sum(draw.random() < share for _ in range(HITS_PER_PART))
        values.update({marks['start']['hits']: 40.0, marks['start']['crits']: 3.0,
                       marks['end']['hits']: 40.0 + HITS_PER_PART, marks['end']['crits']: 3.0 + crits})
    return values


def base_of(expectation) -> Verdict:
    return Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                   expectation.rank_id, expectation.check)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CritRatePartsTests(unittest.TestCase):
    def built(self, **changes):
        return behaviour_scenario(load_fixture_class_file(23), {**ENTRY, **changes})

    def pooled(self, parts: int, seed: int, treatment_share: float = TREATMENT_SHARE) -> Verdict:
        _, [expectation] = self.built(parts=parts)
        runs = [FakeRun(seeded_part(expectation.model, seed * 100 + part, treatment_share)) for part in range(parts)]
        return behaviour_crit_rate_pooled_verdict(base_of(expectation), runs, expectation.model)

    def test_parts_state_the_summing_in_the_contract_and_the_model(self):
        scenario, [expectation] = self.built(parts=13)
        self.assertEqual(expectation.model['parts'], 13)
        self.assertIn('one of 13 identical parts whose landed and critical hits are summed per arm before the judge',
                      scenario['contract'])
        self.assertTrue(pooled_parts(BEHAVIOUR_CRIT_RATE, expectation.model))

    def test_without_parts_the_scenario_and_model_are_unchanged(self):
        plain, [plain_expectation] = self.built()
        single, [single_expectation] = self.built(parts=1)
        self.assertEqual(plain, single)
        self.assertEqual(plain_expectation, single_expectation)
        self.assertNotIn('parts', plain_expectation.model)
        self.assertNotIn('identical parts', plain['contract'])
        self.assertFalse(pooled_parts(BEHAVIOUR_CRIT_RATE, plain_expectation.model))

    def test_a_part_count_below_one_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'crit_rate needs at least one part'):
            self.built(parts=0)

    def test_one_run_judges_as_before(self):
        _, [expectation] = self.built()
        run = FakeRun(seeded_part(expectation.model, 7))
        single = behaviour_crit_rate_verdict(base_of(expectation), run, expectation.model)
        pooled = behaviour_crit_rate_pooled_verdict(base_of(expectation), [run], expectation.model)
        self.assertEqual(single, pooled)
        self.assertNotIn('parts summed', single.explanation)
        self.assertNotIn('parts', single.detail)

    def test_seeded_summed_parts_pass_where_one_part_stays_measured(self):
        for seed in (1, 2, 3):
            with self.subTest(seed=seed):
                self.assertEqual(self.pooled(1, seed).status, 'measured')
                verdict = self.pooled(13, seed)
                self.assertEqual(verdict.status, 'ok')
                self.assertEqual(verdict.detail['parts'], 13)
                self.assertEqual(verdict.detail['crit_rate']['control'][0], 13 * HITS_PER_PART)
                self.assertEqual(verdict.detail['crit_rate']['treatment'][0], 13 * HITS_PER_PART)
                self.assertIn('13 parts summed per arm before the judge', verdict.explanation)

    def test_seeded_summed_parts_without_the_bonus_alert(self):
        for seed in (1, 2, 3):
            with self.subTest(seed=seed):
                self.assertEqual(self.pooled(13, seed, treatment_share=CONTROL_SHARE).status, 'alert')

    def test_a_part_short_of_hits_names_the_part(self):
        _, [expectation] = self.built(parts=2)
        runs = [FakeRun(seeded_part(expectation.model, 1)), FakeRun(seeded_part(expectation.model, 2))]
        runs[1].values[expectation.model['reads']['treatment']['end']['hits']] = 41.0
        verdict = behaviour_crit_rate_pooled_verdict(base_of(expectation), runs, expectation.model)
        self.assertEqual(verdict.status, 'insufficient_trials')
        self.assertTrue(verdict.explanation.startswith('part 2: treatment: 1 landed hits'))

    def compared(self, parts_run: int) -> Verdict:
        _, [expectation] = self.built(parts=3)
        workspace = Workspace()
        self.addCleanup(workspace.close)
        for part in range(1, 4):
            values = seeded_part(expectation.model, part)
            steps = [assert_step(name, f'{value:g}') for name, value in values.items()] if part <= parts_run else None
            workspace.scenario(f'conformance-test-behaviour-504694-crit-rate-part-{part}', 'behaviour', [expectation],
                               steps=steps)
        manifest, results = workspace.manifest()
        found = [verdict for verdict in compare(manifest, results, tooltips=constant_reader())
                 if verdict.label == expectation.label]
        self.assertEqual(len(found), 1)
        return found[0]

    def test_compare_judges_the_parts_as_one_label(self):
        verdict = self.compared(3)
        self.assertIn('3 parts summed per arm before the judge', verdict.explanation)
        self.assertEqual(verdict.detail['crit_rate']['treatment'][0], 3 * HITS_PER_PART)

    def test_compare_leaves_a_label_with_a_missing_part_unmeasured(self):
        verdict = self.compared(2)
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('2 of 3 pooled parts ran', verdict.explanation)


if __name__ == '__main__':
    unittest.main()
