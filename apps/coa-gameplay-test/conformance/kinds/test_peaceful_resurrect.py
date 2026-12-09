import unittest

from behaviours import behaviour_scenario
from compare import elapsed_bound, judge_behaviour
from kinds.peaceful_resurrect import peaceful_resurrect_spec
from profile import CASTER, DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict
from values import ALLY

ENTRY = {
    'spell': 803624, 'kind': 'peaceful_resurrect', 'variant': 'peaceful', 'name': 'Reclaim Soul',
    'quote': 'Brings a dead ally back to life with $s1 health', 'label_suffix': 'peaceful',
    'claims': [{'claim': 'health', 'quote': 'Brings a dead ally back to life with $s1 health'},
               {'claim': 'mana', 'quote': 'and $q1 mana.'},
               {'claim': 'refusal', 'quote': 'Cannot be cast when in combat.'}]}
EFFECT18_ENTRY = {
    'spell': 803585, 'kind': 'peaceful_resurrect', 'variant': 'peaceful', 'name': 'Vampyr Bite',
    'quote': 'Brings a dead player back to life with $s1% health and mana.', 'label_suffix': 'peaceful',
    'ally_class': 13,
    'claims': [{'claim': 'health', 'quote': 'Brings a dead player back to life with $s1% health and mana.'},
               {'claim': 'mana', 'quote': 'Brings a dead player back to life with $s1% health and mana.'},
               {'claim': 'refusal', 'quote': 'Cannot be cast when in combat.'}]}
EFFECT18_RANK1_ENTRY = {**EFFECT18_ENTRY, 'spell': 801563}
SERVER = {'alive_unoffered': 0, 'combat_peaceful': 0, 'cast_failure_peaceful': 0, 'alive_peaceful': 1,
          'health_peaceful': 820, 'mana_peaceful': 1030, 'combat_fighting': 1, 'cast_failure_fighting': 1,
          'alive_fighting': 0}


def reading(name: str) -> str:
    return f'803624 peaceful_resurrect peaceful {name}'


def judged(expectation, **changes):
    values = {reading(name): float(value) for name, value in {**SERVER, **changes}.items()}
    return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PeacefulResurrectTests(unittest.TestCase):
    def setUp(self):
        self.scenario, self.expectations = behaviour_scenario(load_class_file(13), ENTRY)
        self.by_claim = {expectation.model['claim']: expectation for expectation in self.expectations}

    def test_the_out_of_combat_arm_runs_before_the_fight(self):
        run.validate(self.scenario)
        steps = self.scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        attack = next(index for index, step in enumerate(steps) if step['action'] == 'attack')
        self.assertEqual(len(casts), 2)
        self.assertLess(casts[0], attack)
        self.assertLess(attack, casts[1])
        self.assertEqual(steps[casts[0] + 1], {'action': 'wait', 'ms': 8500})
        self.assertEqual([step['actor'] for step in steps if step['action'] == 'die'], [ALLY, ALLY])
        self.assertEqual([player['id'] for player in self.scenario['players']], [CASTER, ALLY])
        self.assertEqual([expectation.label for expectation in self.expectations],
                         ['803624 behaviour_cast_combat peaceful health', '803624 behaviour_cast_combat peaceful mana',
                          '803624 behaviour_cast_combat peaceful refusal'])
        self.assertEqual([expectation.displayed for expectation in self.expectations], ['820', '1030', '1'])

    def test_the_server_shape_passes_every_claim(self):
        for claim, expectation in self.by_claim.items():
            with self.subTest(claim=claim):
                self.assertEqual(judged(expectation).status, 'ok')

    def test_a_cast_allowed_in_combat_or_refused_out_of_it_alerts(self):
        self.assertEqual(judged(self.by_claim['refusal'], cast_failure_fighting=0).status, 'alert')
        self.assertEqual(judged(self.by_claim['refusal'], cast_failure_peaceful=1, alive_peaceful=0).status, 'alert')

    def test_a_fighting_arm_that_never_reached_combat_is_unmeasured(self):
        self.assertEqual(judged(self.by_claim['refusal'], combat_fighting=0).status, 'unmeasured')

    def test_other_amounts_or_a_living_unoffered_ally_alert(self):
        self.assertEqual(judged(self.by_claim['health'], health_peaceful=819).status, 'alert')
        self.assertEqual(judged(self.by_claim['mana'], mana_peaceful=1029).status, 'alert')
        self.assertEqual(judged(self.by_claim['health'], alive_unoffered=1).status, 'alert')

    def test_a_missing_reading_keeps_the_alert_of_a_missing_measurement(self):
        values = {reading(name): float(value) for name, value in SERVER.items() if name != 'mana_peaceful'}
        verdict = judge_behaviour(base_verdict(self.by_claim['mana']), FakeRun(values), self.by_claim['mana'])
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('no measurement', verdict.explanation)

    def test_a_spell_usable_in_combat_is_refused(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(13), {**ENTRY, 'spell': 801670,
                                                     'quote': 'Brew a potion and then throw it to an ally target',
                                                     'claims': [{'claim': 'health'}]})

    def test_effect_18_reads_max_pools_and_judges_percentage_without_clamping_over_100(self):
        scenario, expectations = behaviour_scenario(load_class_file(20), EFFECT18_ENTRY)
        run.validate(scenario)
        by_claim = {expectation.model['claim']: expectation for expectation in expectations}
        self.assertEqual([player['class'] for player in scenario['players']], [20, 13])
        self.assertEqual([expectation.displayed for expectation in expectations], ['820%', '820%', '1'])
        values = {
            f'803585 peaceful_resurrect peaceful {name}': float(value)
            for name, value in {
                'alive_unoffered': 0, 'combat_peaceful': 0, 'cast_failure_peaceful': 0, 'alive_peaceful': 1,
                'health_peaceful': 4000, 'mana_peaceful': 2000, 'max_health_peaceful': 4000,
                'max_power_peaceful': 2000, 'combat_fighting': 1, 'cast_failure_fighting': 1, 'alive_fighting': 0,
            }.items()}
        health_verdict = judge_behaviour(base_verdict(by_claim['health']), FakeRun(values), by_claim['health'])
        mana_verdict = judge_behaviour(base_verdict(by_claim['mana']), FakeRun(values), by_claim['mana'])
        refusal_verdict = judge_behaviour(base_verdict(by_claim['refusal']), FakeRun(values), by_claim['refusal'])
        self.assertEqual((health_verdict.status, health_verdict.measured, health_verdict.expected),
                         ('alert', 4000.0, 32800.0))
        self.assertEqual((mana_verdict.status, mana_verdict.measured, mana_verdict.expected),
                         ('alert', 2000.0, 16400.0))
        self.assertEqual(refusal_verdict.status, 'ok')

    def test_effect_18_valid_percentage_passes_and_zero_max_is_unmeasured(self):
        scenario, expectations = behaviour_scenario(load_class_file(20), EFFECT18_RANK1_ENTRY)
        run.validate(scenario)
        by_claim = {expectation.model['claim']: expectation for expectation in expectations}
        values = {
            f'801563 peaceful_resurrect peaceful {name}': float(value)
            for name, value in {
                'alive_unoffered': 0, 'combat_peaceful': 0, 'cast_failure_peaceful': 0, 'alive_peaceful': 1,
                'health_peaceful': 2800, 'mana_peaceful': 1400, 'max_health_peaceful': 4000,
                'max_power_peaceful': 2000, 'combat_fighting': 1, 'cast_failure_fighting': 1, 'alive_fighting': 0,
            }.items()}
        self.assertEqual(judge_behaviour(base_verdict(by_claim['health']), FakeRun(values), by_claim['health']).status,
                         'ok')
        self.assertEqual(judge_behaviour(base_verdict(by_claim['mana']), FakeRun(values), by_claim['mana']).status,
                         'ok')
        self.assertEqual(judge_behaviour(base_verdict(by_claim['health']),
                                         FakeRun({**values, '801563 peaceful_resurrect peaceful health_peaceful': 2799.0}),
                                         by_claim['health']).status, 'alert')
        self.assertEqual(judge_behaviour(base_verdict(by_claim['mana']),
                                         FakeRun({**values, '801563 peaceful_resurrect peaceful max_power_peaceful': 0.0,
                                                  '801563 peaceful_resurrect peaceful mana_peaceful': 0.0}),
                                         by_claim['mana']).status, 'unmeasured')
        missing = {key: value for key, value in values.items() if not key.endswith('max_health_peaceful')}
        missing_verdict = judge_behaviour(base_verdict(by_claim['health']), FakeRun(missing), by_claim['health'])
        self.assertEqual(missing_verdict.status, 'alert')
        self.assertIn('no measurement', missing_verdict.explanation)
        for bad_class in (1, 11, 33, True, '13'):
            with self.subTest(bad_class=bad_class), self.assertRaisesRegex(ValueError, 'ally_class'):
                peaceful_resurrect_spec({**EFFECT18_ENTRY, 'ally_class': bad_class})
        with self.assertRaisesRegex(ValueError, 'clamp_percent'):
            peaceful_resurrect_spec({**EFFECT18_ENTRY, 'clamp_percent': 'yes'})

    def test_effect_18_opt_in_clamp_percent_accepts_100_percent_and_alerts_below(self):
        scenario, expectations = behaviour_scenario(load_class_file(20), {**EFFECT18_ENTRY, 'clamp_percent': True})
        run.validate(scenario)
        by_claim = {expectation.model['claim']: expectation for expectation in expectations}
        values = {
            f'803585 peaceful_resurrect peaceful {name}': float(value)
            for name, value in {
                'alive_unoffered': 0, 'combat_peaceful': 0, 'cast_failure_peaceful': 0, 'alive_peaceful': 1,
                'health_peaceful': 4000, 'mana_peaceful': 2000, 'max_health_peaceful': 4000,
                'max_power_peaceful': 2000, 'combat_fighting': 1, 'cast_failure_fighting': 1, 'alive_fighting': 0,
            }.items()}
        health_ok = judge_behaviour(base_verdict(by_claim['health']), FakeRun(values), by_claim['health'])
        mana_ok = judge_behaviour(base_verdict(by_claim['mana']), FakeRun(values), by_claim['mana'])
        self.assertEqual((health_ok.status, health_ok.measured, health_ok.expected), ('ok', 4000.0, 4000.0))
        self.assertEqual((mana_ok.status, mana_ok.measured, mana_ok.expected), ('ok', 2000.0, 2000.0))
        short_hp = judge_behaviour(base_verdict(by_claim['health']),
                                   FakeRun({**values, '803585 peaceful_resurrect peaceful health_peaceful': 3999.0}),
                                   by_claim['health'])
        self.assertEqual(short_hp.status, 'alert')



CELESTIAL_AWAKENING = {
    'spell': 803617, 'kind': 'peaceful_resurrect', 'variant': 'peaceful', 'name': 'Celestial Awakening',
    'quote': 'The target gains $s2% increased Mana regeneration for $d.', 'label_suffix': 'peaceful',
    'aura_effect': 1, 'claims': [{'claim': 'aura'}]}
AWAKENED = {'alive_unoffered': 0, 'combat_peaceful': 0, 'cast_failure_peaceful': 0, 'alive_peaceful': 1,
            'aura_peaceful': 1, 'aura_amount_peaceful': 200, 'aura_duration_peaceful': 10000}
AWAKENING_DURATION_MS = 10000
AWAKENING_CAST_MS = 8000
MAX_STEP_MS = 50


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PeacefulResurrectAuraTests(unittest.TestCase):
    def setUp(self):
        self.scenario, (self.expectation,) = behaviour_scenario(load_class_file(26), CELESTIAL_AWAKENING)

    def run_of(self, timed_steps: bool = True, **changes):
        values = {f'803617 peaceful_resurrect peaceful {name}': float(value)
                  for name, value in {**AWAKENED, **changes}.items()}
        fake = FakeRun(values, MAX_STEP_MS if timed_steps else None)
        fake.steps = [{**step, 'elapsed_ms': step['ms'] if step['action'] == 'wait' else 0}
                      for step in self.scenario['steps']]
        return fake

    def judged(self, timed_steps: bool = True, **changes):
        return judge_behaviour(base_verdict(self.expectation), self.run_of(timed_steps, **changes), self.expectation)

    def window(self) -> float:
        return (elapsed_bound(self.run_of(), '803617 peaceful_resurrect peaceful aura_duration_peaceful')
                - AWAKENING_CAST_MS)

    def test_the_aura_of_the_cast_is_read_on_the_revived_ally(self):
        run.validate(self.scenario)
        steps = self.scenario['steps']
        alive = steps.index(next(step for step in steps
                                 if step.get('label') == '803617 peaceful_resurrect peaceful alive_peaceful'))
        self.assertEqual(steps[alive + 3:alive + 5], [
            {**steps[alive + 3], 'label': '803617 peaceful_resurrect peaceful aura_peaceful', 'actor': ALLY,
             'metric': 'aura', 'spell': 803617, 'caster': CASTER},
            {**steps[alive + 4], 'label': '803617 peaceful_resurrect peaceful aura_amount_peaceful', 'actor': ALLY,
             'metric': 'aura_amount', 'spell': 803617, 'effect': 1, 'caster': CASTER}])
        self.assertEqual((self.expectation.label, self.expectation.displayed),
                         ('803617 behaviour_cast_combat peaceful aura', '200'))

    def test_the_remaining_duration_of_the_aura_is_read_after_its_amount(self):
        steps = self.scenario['steps']
        amount = steps.index(next(step for step in steps
                                  if step.get('label') == '803617 peaceful_resurrect peaceful aura_amount_peaceful'))
        self.assertEqual(steps[amount + 1], {
            **steps[amount + 1], 'label': '803617 peaceful_resurrect peaceful aura_duration_peaceful', 'actor': ALLY,
            'metric': 'aura_duration_ms', 'spell': 803617, 'caster': CASTER})
        self.assertEqual(self.expectation.model['duration_check'],
                         {'label': '803617 peaceful_resurrect peaceful aura_duration_peaceful',
                          'duration_ms': AWAKENING_DURATION_MS, 'cast_time_ms': AWAKENING_CAST_MS})
        self.assertIn(f'at most {AWAKENING_DURATION_MS} ms', self.scenario['contract'])

    def test_the_remaining_duration_holds_from_the_stated_duration_down_by_the_time_since_the_cast(self):
        window = self.window()
        self.assertGreater(window, 0)
        self.assertLess(window, AWAKENING_DURATION_MS / 4)
        for remaining in (AWAKENING_DURATION_MS, AWAKENING_DURATION_MS - window):
            with self.subTest(remaining=remaining):
                verdict = self.judged(aura_duration_peaceful=remaining)
                self.assertEqual(verdict.status, 'ok', verdict.explanation)
        for remaining in (AWAKENING_DURATION_MS + 1, AWAKENING_DURATION_MS - window - 1,
                          AWAKENING_DURATION_MS // 2, 0, -1):
            with self.subTest(remaining=remaining):
                verdict = self.judged(aura_duration_peaceful=remaining)
                self.assertEqual(verdict.status, 'alert', verdict.explanation)
                self.assertIn("'aura_duration_peaceful'", verdict.explanation)

    def test_a_run_without_step_timing_cannot_pass_the_duration(self):
        verdict = self.judged(timed_steps=False)
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('no step timing bounds the time elapsed since the cast', verdict.explanation)

    def test_the_entries_without_the_aura_claim_keep_their_models(self):
        _, expectations = behaviour_scenario(load_class_file(13), ENTRY)
        self.assertFalse([expectation for expectation in expectations if 'duration_check' in expectation.model])

    def test_the_aura_claim_passes_on_the_stated_amount_and_alerts_otherwise(self):
        self.assertEqual(self.judged().status, 'ok', self.judged().explanation)
        self.assertEqual(self.judged(aura_amount_peaceful=0, aura_peaceful=0).status, 'alert')
        self.assertEqual(self.judged(aura_amount_peaceful=199).status, 'alert')
        self.assertEqual(self.judged(alive_peaceful=0).status, 'alert')

    def test_an_entry_without_the_aura_claim_reads_no_aura(self):
        scenario, _ = behaviour_scenario(load_class_file(13), ENTRY)
        self.assertFalse([step for step in scenario['steps'] if str(step.get('metric', '')).startswith('aura')])

    def test_a_malformed_aura_claim_is_refused(self):
        without_claim = {**CELESTIAL_AWAKENING, 'claims': [{'claim': 'health'}]}
        without_effect = {key: value for key, value in CELESTIAL_AWAKENING.items() if key != 'aura_effect'}
        for entry in (without_claim, without_effect, {**CELESTIAL_AWAKENING, 'aura_effect': 3},
                      {**CELESTIAL_AWAKENING, 'aura_effect': True}):
            with self.subTest(entry=entry), self.assertRaisesRegex(ValueError, 'aura'):
                peaceful_resurrect_spec(entry)
        with self.assertRaisesRegex(ValueError, 'no SPELL_EFFECT_APPLY_AURA'):
            behaviour_scenario(load_class_file(26), {**CELESTIAL_AWAKENING, 'aura_effect': 0})


if __name__ == '__main__':
    unittest.main()


COUNT_ENTRY = {
    'spell': 803631, 'kind': 'peaceful_resurrect', 'variant': 'peaceful', 'label_suffix': 'peaceful',
    'name': 'Defibrillate', 'quote': 'Brings up to $i dead allies within $a1 yds back to life with $s1 health',
    'combat_cast': 500232, 'dead_allies': 6, 'outside_yd': 20,
    'claims': [{'claim': 'health'}, {'claim': 'count'}]}


def count_reading(ally: str) -> str:
    return f'803631 peaceful_resurrect peaceful count_alive {ally}'


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PeacefulResurrectCountTests(unittest.TestCase):
    def setUp(self):
        self.scenario, expectations = behaviour_scenario(load_class_file(28), COUNT_ENTRY)
        self.count = next(expectation for expectation in expectations if expectation.model['claim'] == 'count')

    def judged(self, raised: int, outside: int = 0):
        allies = [ALLY] + [f'{ALLY}_{index}' for index in range(2, 7)]
        values = {count_reading(ally): float(index < raised) for index, ally in enumerate(allies)}
        values[count_reading(f'{ALLY}_outside')] = float(outside)
        return judge_behaviour(base_verdict(self.count), FakeRun(values), self.count)

    def test_six_dead_allies_and_one_outside_take_one_more_cast_and_each_answer(self):
        run.validate(self.scenario)
        steps = self.scenario['steps']
        allies = [ALLY] + [f'{ALLY}_{index}' for index in range(2, 7)] + [f'{ALLY}_outside']
        self.assertEqual([player['id'] for player in self.scenario['players']], [CASTER] + allies)
        self.assertIn({'action': 'relocate', 'actor': f'{ALLY}_outside', 'dx': 20}, steps)
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == 803631]
        self.assertEqual(len(casts), 3)
        dying = [step['actor'] for step in steps[casts[0]:casts[1]] if step['action'] == 'die']
        self.assertEqual(dying, allies)
        answers = [step['actor'] for step in steps[casts[1]:casts[2]] if step['action'] == 'client_packet']
        self.assertEqual(answers[:len(allies)], allies)
        self.assertEqual(self.count.displayed, '5')
        self.assertIn('exactly 5 (MaxAffectedTargets)', self.scenario['contract'])

    def test_the_count_holds_only_at_the_cap_with_the_outside_ally_dead(self):
        self.assertEqual(self.judged(5).status, 'ok')
        self.assertEqual(self.judged(6).status, 'alert')
        self.assertEqual(self.judged(4).status, 'alert')
        self.assertEqual(self.judged(5, outside=1).status, 'alert')

    def test_a_count_needs_more_dead_allies_than_the_cap_and_an_outside_ally_past_the_radius(self):
        for changes in ({'dead_allies': 5}, {'dead_allies': 7}, {'dead_allies': None}, {'outside_yd': 17},
                        {'outside_yd': 21}, {'claims': [{'claim': 'health'}]}):
            entry = {key: value for key, value in {**COUNT_ENTRY, **changes}.items() if value is not None}
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(28), entry)


DEAD_ENTRY = {
    'spell': 807949, 'kind': 'peaceful_resurrect', 'variant': 'peaceful', 'name': 'Resynchronize',
    'quote': 'returning all party members to life with $s1 health', 'label_suffix': 'peaceful',
    'claims': [{'claim': 'refusal', 'quote': 'but cannot be used in combat.'},
               {'claim': 'dead', 'quote': 'Can be cast while dead,'}]}
DEAD_SERVER = {'alive_fighting': 0, 'caster_alive_dead': 0, 'combat_dead': 0, 'cast_failure_dead': 0, 'alive_dead': 1}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PeacefulResurrectDeadCasterTests(unittest.TestCase):
    def setUp(self):
        self.scenario, expectations = behaviour_scenario(load_class_file(22), DEAD_ENTRY)
        self.dead = next(expectation for expectation in expectations if expectation.model['claim'] == 'dead')

    def judged(self, **changes):
        values = {f'807949 peaceful_resurrect peaceful {name}': float(value)
                  for name, value in {**DEAD_SERVER, **changes}.items()}
        return judge_behaviour(base_verdict(self.dead), FakeRun(values), self.dead)

    def test_the_caster_dies_after_the_fight_and_casts_while_dead(self):
        run.validate(self.scenario)
        steps = self.scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == 807949]
        deaths = [(index, step['actor']) for index, step in enumerate(steps) if step['action'] == 'die']
        self.assertEqual(len(casts), 3)
        self.assertEqual([actor for _, actor in deaths], [ALLY, ALLY, CASTER])
        self.assertLess(deaths[-1][0], casts[-1])
        self.assertEqual(steps[-1]['label'], '807949 peaceful_resurrect peaceful alive_dead')
        self.assertEqual(self.dead.label, '807949 behaviour_cast_combat peaceful dead')
        self.assertIn('casts the same spell while dead', self.scenario['contract'])

    def test_the_dead_cast_passes_and_a_refused_one_alerts(self):
        self.assertEqual(self.judged().status, 'ok')
        self.assertEqual(self.judged(cast_failure_dead=23, alive_dead=0).status, 'alert')

    def test_an_ally_the_in_combat_cast_raised_alerts_the_dead_claim(self):
        raised = self.judged(alive_fighting=1)
        self.assertEqual(raised.status, 'alert')
        self.assertIn('alive_fighting', raised.explanation)
        self.assertEqual(self.judged(alive_fighting=0).status, 'ok')
        self.assertIn('alive_fighting', self.dead.model['readings'])

    def test_a_caster_still_alive_or_fighting_is_unmeasured(self):
        self.assertEqual(self.judged(caster_alive_dead=1).status, 'unmeasured')
        self.assertEqual(self.judged(combat_dead=1).status, 'unmeasured')

    def test_a_spell_without_the_cast_while_dead_attribute_is_refused(self):
        entry = {**DEAD_ENTRY, 'spell': 803578, 'quote': 'Restores a dead ally to life with $s1 health',
                 'claims': [{'claim': 'refusal', 'quote': 'Cannot be cast when in combat.'},
                            {'claim': 'dead', 'quote': 'Cannot be cast when in combat.'}]}
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(22), entry)

    def test_without_the_dead_claim_no_dead_arm_is_added(self):
        plain = {**DEAD_ENTRY, 'claims': DEAD_ENTRY['claims'][:1]}
        scenario, _ = behaviour_scenario(load_class_file(22), plain)
        self.assertEqual([step['actor'] for step in scenario['steps'] if step['action'] == 'die'], [ALLY, ALLY])
        self.assertEqual(scenario['steps'], self.scenario['steps'][:len(scenario['steps'])])
        self.assertNotIn('while dead', scenario['contract'])
