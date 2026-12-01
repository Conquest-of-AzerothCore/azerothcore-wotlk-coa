from pathlib import Path
import sys
import unittest

from procs import PROC_CHECK, proc_plan, proc_scenario
from proc_target_state import KEY
from profile import DBC_DIR
from test_compare import CLASS_FILE, Workspace, assert_step, constant_reader
from tooltip import Displayed
from values import Expectation

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run

CONDEMNATION = 706325
BLADE_OF_FAITH = 803880
SLAUGHTER = 500434
HEALTHLESS_35_PERCENT = 13
SCOURGEBANE = 92111
LABELS = {'trials': '92111 proc trials', 'events': '92111 proc events', 'attempts': '92111 proc attempts',
          'aura': '92111 proc aura'}
START = '92111 proc target state 13 start'
END = '92111 proc target state 13 end'
PROC_KEY = 'conformance-templar-proc-92111-part-1'


def templar_proc(aura):
    return next(entry for entry in CLASS_FILE['procs'] if entry['aura'] == aura)


def gated_entry(**changes):
    return {**templar_proc(CONDEMNATION), 'trigger': {'action': 'cast', 'spell': SLAUGHTER},
            KEY: {'wait_ms': 1600}, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ProcTargetStateScenarioTests(unittest.TestCase):
    def test_the_dummy_is_set_below_the_gate_and_read_before_the_first_cast_and_after_the_last(self):
        scenario, [expectation] = proc_scenario(CLASS_FILE, gated_entry(baseline=True))
        steps = run.validate(scenario)['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        health = [index for index, step in enumerate(steps) if step['action'] == 'set_health_pct']
        self.assertEqual(len(health), 1)
        self.assertEqual((steps[health[0]]['target'], steps[health[0]]['pct']), ('dummy', 30))
        self.assertEqual((steps[health[0] + 1]['action'], steps[health[0] + 1]['ms']), ('wait', 1600))
        start = steps[health[0] + 2]
        self.assertEqual((start['label'], start['metric'], start['target'], start['aura_state']),
                         (START.replace('92111', str(CONDEMNATION)), 'has_aura_state', 'dummy', HEALTHLESS_35_PERCENT))
        self.assertLess(health[0] + 2, casts[0])
        learns = [index for index, step in enumerate(steps) if step['action'] == 'learn' and step['spell'] == SLAUGHTER]
        self.assertLess(health[0], learns[0])
        end = [index for index, step in enumerate(steps)
               if step.get('label') == END.replace('92111', str(CONDEMNATION))]
        self.assertEqual(len(end), 1)
        self.assertGreater(end[0], casts[-1])
        held = expectation.model[KEY]
        self.assertEqual((held['aura_state'], held['pct'], held['wait_ms']), (HEALTHLESS_35_PERCENT, 30, 1600))
        self.assertEqual(sorted(held['read_labels']), ['end', 'start'])
        self.assertIn('AuraState 13', expectation.rule)

    def test_without_the_option_the_scenario_has_no_health_fixture_or_state_read(self):
        entry = {key: value for key, value in gated_entry().items() if key != KEY}
        scenario, [expectation] = proc_scenario(CLASS_FILE, entry)
        self.assertFalse([step for step in scenario['steps'] if step['action'] == 'set_health_pct'
                          or step.get('metric') == 'has_aura_state'])
        self.assertNotIn(KEY, expectation.model)

    def test_the_wait_counts_in_the_part_budget(self):
        plain = {key: value for key, value in gated_entry().items() if key != KEY}
        gated_plan, plain_plan = proc_plan(CLASS_FILE, gated_entry()), proc_plan(CLASS_FILE, plain)
        gated_ms = proc_scenario(CLASS_FILE, gated_entry())[0]['timeout_ms']
        plain_ms = proc_scenario(CLASS_FILE, plain)[0]['timeout_ms']
        self.assertEqual(gated_ms - plain_ms,
                         1600 + (gated_plan.per_part - plain_plan.per_part) * gated_plan.attempt_ms)

    def test_a_malformed_option_is_refused(self):
        for raw in ({'wait_ms': 999}, {'wait_ms': 5001}, {'wait_ms': True}, {'wait_ms': 1600.0},
                    {'wait_ms': 1600, 'pct': 30}, 1600):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                proc_plan(CLASS_FILE, gated_entry(**{KEY: raw}))

    def test_a_trigger_without_a_health_state_is_refused(self):
        with self.assertRaises(ValueError):
            proc_plan(CLASS_FILE, gated_entry(trigger={'action': 'cast', 'spell': BLADE_OF_FAITH}))

    def test_an_attack_trigger_is_refused(self):
        with self.assertRaises(ValueError):
            proc_plan(CLASS_FILE, {**templar_proc(SCOURGEBANE), KEY: {'wait_ms': 1600}})


class ProcTargetStateJudgeTests(unittest.TestCase):
    def verdict(self, start='1', end='1', events=340):
        workspace = Workspace()
        self.addCleanup(workspace.close)
        model = {'part': 0, 'parts': 1, 'chance_pct': 20.0, 'minimum_trials': 1699, 'scheduled_attempts': 2549,
                 'part_attempts': 2549, 'attempt_ms': 2500, 'trigger': {'action': 'attack', 'spell': 0},
                 'proc_spell': 801832, 'event_metric': 'spell_cast_count', 'events_per_proc': 1,
                 'measurements': LABELS,
                 KEY: {'aura_state': HEALTHLESS_35_PERCENT, 'pct': 30, 'wait_ms': 1600,
                       'read_labels': {'start': START, 'end': END}}}
        expectation = Expectation('92111 proc_rate', PROC_CHECK, SCOURGEBANE, SCOURGEBANE, None, '$520007h',
                                  'Wilson 99% interval of the proc rate', model)
        steps = [assert_step(LABELS['aura'], '1'), assert_step(LABELS['trials'], '1699'),
                 assert_step(LABELS['events'], str(events)), assert_step(LABELS['attempts'], '1699')]
        steps += [assert_step(label, value) for label, value in ((START, start), (END, end)) if value is not None]
        workspace.scenario(PROC_KEY, 'proc', [expectation], steps=steps)
        manifest, results = workspace.manifest()
        from compare import compare
        [verdict] = [verdict for verdict in compare(manifest, results,
                                                    tooltips=constant_reader(Displayed('$520007h', 20.0, None,
                                                                                       'chance_pct')))
                     if verdict.check == PROC_CHECK]
        return verdict

    def test_a_state_held_at_both_reads_is_judged(self):
        self.assertEqual(self.verdict().status, 'ok')

    def test_a_state_absent_or_unread_at_either_read_is_unmeasured(self):
        for changes, text in (({'start': '0'}, '0.0 at the start'), ({'end': '0'}, '0.0 at the end'),
                              ({'end': None}, 'None at the end')):
            with self.subTest(changes=changes):
                verdict = self.verdict(**changes)
                self.assertEqual(verdict.status, 'unmeasured')
                self.assertIn(text, verdict.explanation)

    def test_a_wrong_rate_with_the_state_held_still_alerts(self):
        self.assertEqual(self.verdict(events=680).status, 'alert')


if __name__ == '__main__':
    unittest.main()
