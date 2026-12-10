from dataclasses import replace
import unittest

from compare import compare
from procs import PRESENCE_READ, PROC_CHECK, baseline_labels, proc_measurements, proc_plan, proc_scenario
from profile import DBC_DIR, load_class_file
from test_compare import Workspace, assert_step, constant_reader
from tooltip import Displayed

KNIGHT_CLASS_ID = 17
REPRIMAND = 706565
IMP = 50301
IMP_PROC_AURA = 800443
READ = {'entry': IMP, 'spell': IMP_PROC_AURA}
KEY = 'conformance-knight-of-xoroth-proc-706565-part-1'
TRIALS = 12000


def reprimand_entry(**changes) -> dict:
    entry = next(entry for entry in load_class_file(KNIGHT_CLASS_ID)['procs'] if entry['aura'] == REPRIMAND)
    return {**entry, PRESENCE_READ: READ, **changes}


def final_read(scenario: dict) -> dict:
    return next(step for step in scenario['steps'] if step.get('label') == proc_measurements(REPRIMAND)['aura'])


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PresenceReadPlanTest(unittest.TestCase):
    def setUp(self):
        self.knight = load_class_file(KNIGHT_CLASS_ID)

    def test_the_aura_read_is_the_imp_holding_its_proc_aura(self):
        scenario, [expectation] = proc_scenario(self.knight, reprimand_entry())
        read = final_read(scenario)
        self.assertEqual((read['metric'], read['entry'], read['spell'], read['caster']),
                         ('owned_creature_count', IMP, IMP_PROC_AURA, 'caster'))
        self.assertEqual(expectation.model[PRESENCE_READ], READ)
        self.assertIn(f'owned creature {IMP} holding {IMP_PROC_AURA}', expectation.rule)

    def test_without_the_key_the_imp_is_read_for_the_passive(self):
        entry = {key: value for key, value in reprimand_entry().items() if key != PRESENCE_READ}
        scenario, [expectation] = proc_scenario(self.knight, entry)
        self.assertEqual(final_read(scenario)['spell'], REPRIMAND)
        self.assertNotIn(PRESENCE_READ, expectation.model)

    def test_the_key_needs_two_positive_ids_and_a_minion_aura_read(self):
        for changes in ({PRESENCE_READ: {'entry': IMP}}, {PRESENCE_READ: {'entry': IMP, 'spell': True}},
                        {PRESENCE_READ: [IMP, IMP_PROC_AURA]}, {'aura_on_minion': None}):
            entry = {key: value for key, value in reprimand_entry(**changes).items() if value is not None}
            with self.assertRaises(ValueError):
                proc_scenario(self.knight, entry)
        self.assertGreater(proc_plan(self.knight, reprimand_entry()).scheduled, 0)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PresenceReadJudgeTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def judged(self, events: int, present: int = 1):
        _, [expectation] = proc_scenario(load_class_file(KNIGHT_CLASS_ID), reprimand_entry())
        model = {**expectation.model, 'parts': 1}
        expectation = replace(expectation, model=model)
        labels, held = proc_measurements(REPRIMAND), baseline_labels(REPRIMAND)
        steps = [assert_step(held['trials'], '22'), assert_step(held['events'], '0'),
                 assert_step(labels['trials'], str(22 + TRIALS)), assert_step(labels['events'], str(events)),
                 assert_step(labels['aura'], str(present))]
        steps += [assert_step(label, '0') for label in model['trial_exclusions']]
        steps += [assert_step(label, '1') for grant in model['grants'] for label in grant['labels']]
        self.workspace.scenario(KEY, 'proc', [expectation], steps=steps, spell=REPRIMAND, rank=REPRIMAND)
        manifest, results = self.workspace.manifest()
        verdicts = [verdict for verdict in compare(manifest, results, tooltips=constant_reader(
            Displayed('$h', 20.0, None, 'chance_pct'))) if verdict.check == PROC_CHECK]
        self.assertEqual(len(verdicts), 1)
        return verdicts[0]

    def test_an_imp_holding_its_proc_aura_counts_the_part_and_the_rate_is_ok(self):
        verdict = self.judged(2400)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertAlmostEqual(verdict.measured, 0.2)

    def test_mutant_server_that_procs_more_often_alerts(self):
        self.assertEqual(self.judged(3000).status, 'alert')

    def test_no_imp_holding_the_proc_aura_leaves_the_part_uncounted(self):
        verdict = self.judged(2400, present=0)
        self.assertNotEqual(verdict.status, 'ok')
        self.assertIn(f'minion {IMP} without {IMP_PROC_AURA}', verdict.explanation)


if __name__ == '__main__':
    unittest.main()
