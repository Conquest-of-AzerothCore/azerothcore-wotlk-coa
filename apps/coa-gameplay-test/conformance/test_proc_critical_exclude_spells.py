from dataclasses import replace
import unittest

from compare import compare
from proc_critical import EXCLUSIONS, exclusion_label
from procs import PROC_CHECK, proc_measurements, proc_scenario
from profile import DBC_DIR, load_class_file
from test_compare import Workspace, assert_step, constant_reader
from tooltip import Displayed

RUNEMASTER_CLASS_ID = 32
PRIMORDIAL_ECHOES = 705572
PRIMORDIAL_BLAST = 502827
ECHO_TRIGGER = 547525
DIRECT_CASTS = 20000
KEY = 'conformance-runemaster-proc-705572-part-2'


def echoes_entry(**critical) -> dict:
    return {'aura': PRIMORDIAL_ECHOES, 'name': 'Primordial Echoes', 'tooltip': 'seeded', 'chance_token': '$h',
            'band': True, 'baseline': True, 'trigger': {'action': 'cast', 'spell': PRIMORDIAL_BLAST},
            'trigger_text': 'Your critical strikes dealt with Primordial Blast',
            'critical_trials': {'rating': 'spell', 'source': 'seeded', **critical},
            'base_mana_per_attempt': True, 'event_metric': 'spell_cast_count', 'proc_spell': ECHO_TRIGGER,
            'events_per_proc': 1, 'proc_spell_source': 'seeded', 'handler': 'seeded', 'spell_proc': {},
            'internal_cooldown_ms': 0}


def cast_steps(scenario: dict) -> int:
    return sum(1 for step in scenario['steps'] if step['action'] == 'cast' and step.get('spell') == PRIMORDIAL_BLAST)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ExcludeSpellsScenarioTest(unittest.TestCase):
    def setUp(self):
        self.runemaster = load_class_file(RUNEMASTER_CLASS_ID)

    def test_the_model_counts_every_direct_cast_and_reads_the_excluded_casts(self):
        for part in (0, 1):
            scenario, [expectation] = proc_scenario(self.runemaster, echoes_entry(exclude_spells=[ECHO_TRIGGER]),
                                                    part)
            with self.subTest(part=part):
                self.assertEqual(expectation.model[EXCLUSIONS], {
                    'casts': proc_measurements(PRIMORDIAL_ECHOES)['attempts'], 'direct_casts': cast_steps(scenario),
                    'excluded': [exclusion_label(PRIMORDIAL_ECHOES, ECHO_TRIGGER)]})
                reads = [step for step in scenario['steps']
                         if step.get('label') == exclusion_label(PRIMORDIAL_ECHOES, ECHO_TRIGGER)]
                self.assertEqual([(step['metric'], step['spell']) for step in reads],
                                 [('spell_cast_count', ECHO_TRIGGER)])
                self.assertIn('exclude_spells [547525]', expectation.rule)

    def test_an_entry_without_the_list_is_unchanged(self):
        plain, [expectation] = proc_scenario(self.runemaster, echoes_entry())
        excluded, _ = proc_scenario(self.runemaster, echoes_entry(exclude_spells=[ECHO_TRIGGER]))
        self.assertNotIn(EXCLUSIONS, expectation.model)
        self.assertNotIn('exclude_spells', expectation.rule)
        read = exclusion_label(PRIMORDIAL_ECHOES, ECHO_TRIGGER)
        self.assertEqual([step for step in excluded['steps'] if step.get('label') != read], plain['steps'])

    def test_the_list_is_refused_unless_it_names_other_spells_once(self):
        for spells in ([], [PRIMORDIAL_BLAST], [ECHO_TRIGGER, ECHO_TRIGGER], [True], ['547525'], ECHO_TRIGGER):
            with self.subTest(spells=spells), self.assertRaisesRegex(ValueError, 'exclude_spells'):
                proc_scenario(self.runemaster, echoes_entry(exclude_spells=spells))
        with self.assertRaisesRegex(ValueError, 'critical_trials'):
            proc_scenario(self.runemaster, echoes_entry(exclude_spells=[ECHO_TRIGGER], other=1))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ExcludeSpellsJudgeTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def judged(self, events: int, echoes: int, excluded: int):
        _, [expectation] = proc_scenario(load_class_file(RUNEMASTER_CLASS_ID),
                                         echoes_entry(exclude_spells=[ECHO_TRIGGER]), 1)
        model = {**expectation.model, 'parts': 1, 'part': 0,
                 EXCLUSIONS: {**expectation.model[EXCLUSIONS], 'direct_casts': DIRECT_CASTS}}
        expectation = replace(expectation, model=model)
        labels = proc_measurements(PRIMORDIAL_ECHOES)
        steps = [assert_step(labels['trials'], str(DIRECT_CASTS + echoes)),
                 assert_step(labels['attempts'], str(DIRECT_CASTS + echoes)),
                 assert_step(labels['events'], str(events)), assert_step(labels['aura'], '1'),
                 assert_step(exclusion_label(PRIMORDIAL_ECHOES, ECHO_TRIGGER), str(excluded))]
        self.workspace.scenario(KEY, 'proc', [expectation], steps=steps, spell=PRIMORDIAL_ECHOES,
                                rank=PRIMORDIAL_ECHOES)
        manifest, results = self.workspace.manifest()
        verdicts = [verdict for verdict in compare(manifest, results, tooltips=constant_reader(
            Displayed('$h', 40.0, None, 'chance_pct'))) if verdict.check == PROC_CHECK]
        self.assertEqual(len(verdicts), 1)
        return verdicts[0]

    def test_procs_per_direct_critical_hit_at_the_chance_are_ok_without_the_echo_hits(self):
        verdict = self.judged(8000, 7000, 8000)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertAlmostEqual(verdict.measured, 0.4)
        self.assertIn('7000 echo casts of 502827 left the trials', verdict.explanation)

    def test_mutant_server_whose_echoes_roll_again_alerts(self):
        self.assertEqual(self.judged(13333, 13333, 13333).status, 'alert')

    def test_casts_the_excluded_spells_do_not_explain_leave_the_part_uncounted(self):
        verdict = self.judged(8000, 9000, 8000)
        self.assertNotEqual(verdict.status, 'ok')
        self.assertIn('the extra casts are not the excluded echoes', verdict.explanation)


if __name__ == '__main__':
    unittest.main()
