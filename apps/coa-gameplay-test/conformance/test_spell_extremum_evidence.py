import unittest

from behaviours import BEHAVIOUR_METRIC_DELTA, behaviour_scenario
from compare import Verdict, judge_behaviour
from coverage import BEHAVIOUR, EVENT, LEARNED_CONTRAST, UNPROVEN, metric_class, metric_evidence
from profile import DBC_DIR, load_class_file
import run
from test_coverage import claim, evidence_of, judged

EXTREMA = ('spell_damage_min', 'spell_damage_max', 'spell_heal_min', 'spell_heal_max')
STRIKE = 800507
ONE_STRIKE = 38.49
ASPECT_STRIKE = {'kind': 'metric_delta', 'spell': 803888, 'quote': 'and deal ${$m2+0+0.1*$spa+0.07*$AP} Arcane damage.',
                 'target': 'dummy', 'measure_actor': 'caster', 'void_on_cast_failure': True, 'expire_ms': 500,
                 'tolerance': 1, 'cast_power': 2000, 'wait_ms': 1000, 'trigger_spell': STRIKE, 'gate_spell': 803888,
                 'gate_cast': True, 'attack_swings': 1, 'forced_roll': 803888,
                 'phase_auras': [[823764, 1, 'caster', 'caster'], [16255, 1, 'caster', 'caster']],
                 'phase_aura_amounts': [[16255, 0, -100]], 'metric': 'spell_damage_max',
                 'fields': {'spell': STRIKE, 'target': 'dummy'}, 'before_expected': 0,
                 'name': 'Aspect of the Stars (the melee strike deals the formula damage)',
                 'variant': 'strike_damage', 'label_suffix': 'strike_damage', 'expected': ONE_STRIKE}


class FakeRun:
    def __init__(self, values: dict):
        self.values = values
        self.key = 'fake'
        self.status = 'completed'
        self.message = ''
        self.steps = []
        self.max_step_ms = None
        self.cast_failures = {}


def base_verdict(expectation) -> Verdict:
    return Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake-key', expectation.spell_id,
                   expectation.rank_id, expectation.check)


class SpellExtremumEvidenceTests(unittest.TestCase):
    def test_the_spell_extrema_are_event_reads(self):
        for metric in EXTREMA:
            with self.subTest(metric=metric):
                self.assertEqual(metric_evidence()[metric], EVENT)

    def test_an_extremum_read_proves_its_clause_and_an_alert_leaves_it_unproven(self):
        label = '803888 behaviour_metric_delta strike_damage'
        clauses = [claim('and deal ${$m2+0+0.1*$spa+0.07*$AP} Arcane damage.', label)]
        landed = judged(label, BEHAVIOUR_METRIC_DELTA, 'spell_damage_max', contrast=LEARNED_CONTRAST)
        self.assertEqual(evidence_of(clauses, [landed])[0], [BEHAVIOUR])
        alerted = judged(label, BEHAVIOUR_METRIC_DELTA, 'spell_damage_max', contrast=LEARNED_CONTRAST,
                         status='alert')
        self.assertEqual(evidence_of(clauses, [alerted])[0], [UNPROVEN])


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SpellExtremumStrikeTests(unittest.TestCase):
    def judged(self, entry: dict, strikes: list[float]):
        scenario, [expectation] = behaviour_scenario(load_class_file(26), entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        model = expectation.model
        reads = {'spell_damage_max': max(strikes, default=0.0), 'spell_damage_total': sum(strikes)}
        values = {model['before_label']: 0.0, model['after_label']: reads[model['metric']],
                  model['forced_roll']['released_label']: 0.0}
        verdict = judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)
        return verdict, expectation

    def test_the_maximum_judges_one_strike_however_many_land(self):
        for strikes in ([ONE_STRIKE], [ONE_STRIKE, ONE_STRIKE], [ONE_STRIKE] * 3):
            with self.subTest(strikes=len(strikes)):
                verdict, expectation = self.judged(ASPECT_STRIKE, strikes)
                self.assertEqual(verdict.status, 'ok')
                self.assertEqual(expectation.model['metric'], 'spell_damage_max')
                self.assertEqual(metric_class(verdict), EVENT)

    def test_seeded_the_total_alerts_on_extra_strikes_where_the_maximum_does_not(self):
        total = {**ASPECT_STRIKE, 'metric': 'spell_damage_total'}
        self.assertEqual(self.judged(total, [ONE_STRIKE] * 3)[0].status, 'alert')
        self.assertEqual(self.judged(ASPECT_STRIKE, [ONE_STRIKE] * 3)[0].status, 'ok')

    def test_mutant_a_missing_or_weak_strike_alerts(self):
        self.assertEqual(self.judged(ASPECT_STRIKE, [])[0].status, 'alert')
        self.assertEqual(self.judged(ASPECT_STRIKE, [31.0, 31.0])[0].status, 'alert')


if __name__ == '__main__':
    unittest.main()
