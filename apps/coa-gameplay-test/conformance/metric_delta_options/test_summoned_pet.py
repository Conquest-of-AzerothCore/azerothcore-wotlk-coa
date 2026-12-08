from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from behaviours import behaviour_scenario
from compare import judge_behaviour
from metric_delta_options import summoned_pet
from profile import CASTER, DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

KNIGHT_CLASS_ID = 17
GREATER_IMP = 92101
SUMMON = 520661
IMP_ENTRY = 510100
BURNING_SLAP = 630930
TRIGGER = 800168
HIT_CHANCE = 43689
OPTION = {'spell': SUMMON, 'entry': IMP_ENTRY, 'pet_stance': 2, 'pet_autocast': [[BURNING_SLAP, True]]}


def slap_entry(**changes) -> dict:
    return {'kind': 'metric_delta', 'weapon_set': 'Hellfire', 'spell': GREATER_IMP, 'target': 'dummy',
            'name': 'Greater Imp (Burning Slap)', 'label_suffix': 'slap', 'quote': 'Teaches you Summon: Greater Imp',
            'trigger_spell': TRIGGER, 'attack_swings': 10, 'wait_ms': 500, 'expire_ms': 500,
            'measure_actor': 'caster', 'metric': 'spell_damage_count', 'fields': {'spell': BURNING_SLAP, 'pet': True},
            'before_expected': 0, 'expected': 1, 'after_at_least': 1, 'tolerance': 0, 'learn': [GREATER_IMP],
            'phase_auras': [[823764, 1, 'caster', 'caster']], summoned_pet.NAME: OPTION, **changes}


def cast_entry(**changes) -> dict:
    return slap_entry(**{'attack_swings': 0, summoned_pet.NAME: {**OPTION, 'pet_attack_ms': 3000}, **changes})


def knight() -> dict:
    return load_class_file(KNIGHT_CLASS_ID)


def indices(steps: list[dict], action: str, **fields) -> list[int]:
    return [index for index, step in enumerate(steps)
            if step['action'] == action and all(step.get(key) == value for key, value in fields.items())]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SummonedPetGenerationTests(unittest.TestCase):
    def test_the_pet_is_summoned_once_after_the_learns_and_set_passive_before_the_phases(self):
        scenario, [expectation] = behaviour_scenario(knight(), slap_entry())
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        summons = indices(steps, 'cast', spell=SUMMON)
        self.assertEqual(len(summons), 1)
        ready = steps[summons[0] + 1]
        self.assertEqual((ready['action'], ready['metric'], ready['equals'], ready['label']),
                         ('assert', 'pet_entry', IMP_ENTRY, f'{GREATER_IMP} summoned_pet ready'))
        self.assertLess(min(indices(steps, 'learn', spell=GREATER_IMP)), summons[0])
        first_stance = indices(steps, 'pet_stance')[0]
        self.assertGreater(first_stance, summons[0])
        self.assertEqual(steps[first_stance]['stance'], 0)
        self.assertEqual(steps[first_stance + 1], {'action': 'pet_autocast', 'actor': CASTER, 'spell': BURNING_SLAP,
                                                   'enabled': True})
        self.assertEqual(expectation.model[summoned_pet.NAME]['entry'], IMP_ENTRY)

    def test_attack_swings_send_the_same_pet_in_both_phases_and_stop_it_after_each(self):
        scenario, [expectation] = behaviour_scenario(knight(), slap_entry())
        steps = scenario['steps']
        attacks = indices(steps, 'attack', pet=True)
        self.assertEqual(len(attacks), 2)
        for attack in attacks:
            self.assertEqual(steps[attack - 1], {'action': 'pet_stance', 'actor': CASTER, 'stance': 2})
            self.assertEqual((steps[attack]['target'], steps[attack + 1]['metric']), ('dummy', 'pet_entry'))
        stops = indices(steps, 'stop_attack', actor=CASTER)
        self.assertEqual(len(stops), 2)
        for stop in stops:
            self.assertEqual(steps[stop + 1], {'action': 'pet_stance', 'actor': CASTER, 'stance': 0})
        self.assertEqual(expectation.model[summoned_pet.NAME]['engaged_labels'],
                         [f'{GREATER_IMP} summoned_pet engaged before', f'{GREATER_IMP} summoned_pet engaged after'])

    def test_a_trigger_cast_sends_the_pet_for_its_window_then_sets_it_passive(self):
        scenario, _ = behaviour_scenario(knight(), cast_entry())
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        triggers = indices(steps, 'cast', spell=TRIGGER)
        attacks = indices(steps, 'attack', pet=True)
        self.assertEqual(len(triggers), 2)
        self.assertEqual(len(attacks), 2)
        for trigger, attack in zip(triggers, attacks):
            self.assertLess(trigger, attack)
            self.assertEqual(steps[attack + 2]['ms'], 3000)
            self.assertEqual(steps[attack + 3], {'action': 'pet_stance', 'actor': CASTER, 'stance': 0})

    def test_pet_auras_are_set_on_the_pet_once_after_the_summon_and_its_autocast(self):
        scenario, [expectation] = behaviour_scenario(knight(), cast_entry(**{summoned_pet.NAME: {
            **OPTION, 'pet_attack_ms': 3000, 'pet_auras': [[HIT_CHANCE, 1]]}}))
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        auras = indices(steps, 'set_aura', spell=HIT_CHANCE)
        self.assertEqual(len(auras), 1)
        self.assertEqual(steps[auras[0]], {'action': 'set_aura', 'actor': CASTER, 'spell': HIT_CHANCE, 'stacks': 1,
                                           'pet': True})
        self.assertEqual(steps[auras[0] - 1], {'action': 'pet_autocast', 'actor': CASTER, 'spell': BURNING_SLAP,
                                               'enabled': True})
        self.assertLess(auras[0], min(indices(steps, 'cast', spell=TRIGGER)))
        self.assertEqual(expectation.model[summoned_pet.NAME]['pet_auras'], [[HIT_CHANCE, 1]])
        self.assertIn(f'the auras [[{HIT_CHANCE}, 1]] (spell, stacks) set on it', scenario['contract'])

    def test_pet_auras_only_add_their_set_aura_step(self):
        plain, [plain_expectation] = behaviour_scenario(knight(), cast_entry())
        with_auras, _ = behaviour_scenario(knight(), cast_entry(**{summoned_pet.NAME: {
            **OPTION, 'pet_attack_ms': 3000, 'pet_auras': [[HIT_CHANCE, 1]]}}))
        self.assertEqual([step for step in with_auras['steps']
                          if not (step['action'] == 'set_aura' and step.get('pet'))], plain['steps'])
        self.assertEqual(indices(plain['steps'], 'set_aura', pet=True), [])
        self.assertNotIn('pet_auras', plain_expectation.model[summoned_pet.NAME])
        self.assertNotIn('set on it', plain['contract'])

    def test_pet_health_is_set_on_the_pet_in_each_phase_before_the_trigger(self):
        scenario, [expectation] = behaviour_scenario(knight(), cast_entry(**{summoned_pet.NAME: {
            **OPTION, 'pet_attack_ms': 3000, 'pet_health': [500]}}))
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        healths = indices(steps, 'set_health', pet=True)
        triggers = indices(steps, 'cast', spell=TRIGGER)
        self.assertEqual(len(healths), 2)
        self.assertEqual(len(triggers), 2)
        summon = indices(steps, 'cast', spell=SUMMON)[0]
        for health, trigger in zip(healths, triggers):
            self.assertLess(summon, health)
            self.assertLess(health, trigger)
            self.assertEqual(steps[health], {'action': 'set_health', 'actor': CASTER, 'value': 500, 'pet': True})
        self.assertLess(triggers[0], healths[1])
        self.assertEqual(expectation.model[summoned_pet.NAME]['pet_health'], [500])
        self.assertIn("the pet's health is set to 500 (set_health with pet)", scenario['contract'])

    def test_pet_health_with_a_maximum_sets_both(self):
        scenario, [expectation] = behaviour_scenario(knight(), cast_entry(**{summoned_pet.NAME: {
            **OPTION, 'pet_attack_ms': 3000, 'pet_health': [500, 2000]}}))
        steps = scenario['steps']
        for health in indices(steps, 'set_health', pet=True):
            self.assertEqual(steps[health], {'action': 'set_health', 'actor': CASTER, 'value': 500, 'maximum': 2000,
                                             'pet': True})
        self.assertEqual(expectation.model[summoned_pet.NAME]['pet_health'], [500, 2000])
        self.assertIn('set to 500 of a maximum set to 2000', scenario['contract'])

    def test_pet_health_under_attack_swings_precedes_each_pet_attack(self):
        scenario, _ = behaviour_scenario(knight(), slap_entry(**{summoned_pet.NAME: {**OPTION, 'pet_health': [500]}}))
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        healths = indices(steps, 'set_health', pet=True)
        attacks = indices(steps, 'attack', pet=True)
        self.assertEqual(len(healths), 2)
        for health, attack in zip(healths, attacks):
            self.assertLess(health, attack)

    def test_pet_health_only_adds_its_set_health_step(self):
        plain, [plain_expectation] = behaviour_scenario(knight(), cast_entry())
        with_health, _ = behaviour_scenario(knight(), cast_entry(**{summoned_pet.NAME: {
            **OPTION, 'pet_attack_ms': 3000, 'pet_health': [500]}}))
        self.assertEqual([step for step in with_health['steps']
                          if not (step['action'] == 'set_health' and step.get('pet'))], plain['steps'])
        self.assertEqual(indices(plain['steps'], 'set_health', pet=True), [])
        self.assertNotIn('pet_health', plain_expectation.model[summoned_pet.NAME])
        self.assertNotIn("pet's health", plain['contract'])

    def test_without_the_option_the_scenario_is_unchanged(self):
        entry = slap_entry()
        del entry[summoned_pet.NAME]
        scenario, [expectation] = behaviour_scenario(knight(), entry)
        self.assertEqual(indices(scenario['steps'], 'cast', spell=SUMMON), [])
        self.assertEqual(indices(scenario['steps'], 'attack', pet=True), [])
        self.assertNotIn(summoned_pet.NAME, expectation.model)

    def test_the_option_is_refused_outside_its_shape(self):
        refused = (slap_entry(**{summoned_pet.NAME: {'spell': SUMMON, 'entry': IMP_ENTRY}}),
                   slap_entry(**{summoned_pet.NAME: {**OPTION, 'pet_stance': 3}}),
                   slap_entry(**{summoned_pet.NAME: {**OPTION, 'extra': 1}}),
                   slap_entry(**{summoned_pet.NAME: {**OPTION, 'pet_autocast': [[BURNING_SLAP, 1]]}}),
                   slap_entry(**{summoned_pet.NAME: {**OPTION, 'pet_attack_ms': 3000}}),
                   cast_entry(**{summoned_pet.NAME: OPTION}),
                   cast_entry(cast_in_before=False),
                   slap_entry(gate_spell=SUMMON, gate_cast=True),
                   slap_entry(tamed_pet={}),
                   slap_entry(**{summoned_pet.NAME: {**OPTION, 'pet_auras': []}}),
                   slap_entry(**{summoned_pet.NAME: {**OPTION, 'pet_auras': [[HIT_CHANCE, 0]]}}),
                   slap_entry(**{summoned_pet.NAME: {**OPTION, 'pet_auras': [[HIT_CHANCE, 1, 'caster']]}}),
                   slap_entry(**{summoned_pet.NAME: {**OPTION, 'pet_auras': [[HIT_CHANCE, 1], [HIT_CHANCE, 2]]}}),
                   slap_entry(**{summoned_pet.NAME: {**OPTION, 'pet_health': []}}),
                   slap_entry(**{summoned_pet.NAME: {**OPTION, 'pet_health': [0]}}),
                   slap_entry(**{summoned_pet.NAME: {**OPTION, 'pet_health': [500, 400]}}),
                   slap_entry(**{summoned_pet.NAME: {**OPTION, 'pet_health': [500, 600, 700]}}),
                   slap_entry(target='caster', attack_swings=0, **{summoned_pet.NAME: {**OPTION,
                                                                                      'pet_attack_ms': 3000}}))
        for entry in refused:
            with self.subTest(option=entry[summoned_pet.NAME], target=entry['target']), \
                    self.assertRaises(ValueError):
                behaviour_scenario(knight(), entry)
        behaviour_scenario(knight(), cast_entry(cast_in_before=False, **{summoned_pet.NAME: {
            **OPTION, 'pet_attack_ms': 3000, 'pet_attack_in_before': False}}))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SummonedPetJudgeTests(unittest.TestCase):
    def judged(self, after: float, ready: float = IMP_ENTRY, engaged: tuple = (IMP_ENTRY, IMP_ENTRY)):
        _, [expectation] = behaviour_scenario(knight(), slap_entry())
        model = expectation.model
        option = model[summoned_pet.NAME]
        values = {model['before_label']: 0.0, model['after_label']: after, option['ready_label']: float(ready)}
        values.update({label: float(read) for label, read in zip(option['engaged_labels'], engaged)
                       if read is not None})
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_seeded_pet_hits_in_the_treatment_phase_are_ok(self):
        verdict = self.judged(4.0)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)

    def test_mutant_server_where_the_pet_never_engages_alerts(self):
        self.assertEqual(self.judged(0.0).status, 'alert')

    def test_seeded_missed_pet_hit_with_pet_auras_still_alerts(self):
        _, [expectation] = behaviour_scenario(knight(), slap_entry(**{summoned_pet.NAME: {
            **OPTION, 'pet_auras': [[HIT_CHANCE, 1]]}}))
        model = expectation.model
        option = model[summoned_pet.NAME]

        def judged(after: float) -> str:
            values = {model['before_label']: 0.0, model['after_label']: after, option['ready_label']: float(IMP_ENTRY)}
            values.update({label: float(IMP_ENTRY) for label in option['engaged_labels']})
            return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status

        self.assertEqual(judged(4.0), 'ok')
        self.assertEqual(judged(0.0), 'alert')

    def test_a_missing_or_other_pet_in_a_phase_is_unmeasured(self):
        for ready, engaged in ((0, (IMP_ENTRY, IMP_ENTRY)), (IMP_ENTRY, (0, IMP_ENTRY)),
                               (IMP_ENTRY, (IMP_ENTRY, None)), (IMP_ENTRY, (IMP_ENTRY, 50301))):
            with self.subTest(ready=ready, engaged=engaged):
                verdict = self.judged(4.0, ready, engaged)
                self.assertEqual(verdict.status, 'unmeasured')
                self.assertIn('summoned_pet precondition failed', verdict.explanation)


if __name__ == '__main__':
    unittest.main()
