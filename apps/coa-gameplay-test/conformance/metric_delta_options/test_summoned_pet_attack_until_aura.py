import copy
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

STORMBRINGER_CLASS_ID = 16
GALE_SPELL = 712431
HOLD = 500019
ELEMENTAL = 500941
UNTIL = {'spell': HOLD, 'timeout_ms': 90000}


def real_proc(**changes) -> dict:
    found = next(entry for entry in load_class_file(STORMBRINGER_CLASS_ID)['behaviours']
                 if entry['spell'] == GALE_SPELL and entry.get('variant') == 'gale_real_proc')
    return {**copy.deepcopy(found), **changes}


def with_pet(**changes) -> dict:
    return real_proc(**{summoned_pet.NAME: {**real_proc()[summoned_pet.NAME], **changes}})


def indices(steps: list[dict], action: str, **fields) -> list[int]:
    return [index for index, step in enumerate(steps)
            if step['action'] == action and all(step.get(key) == value for key, value in fields.items())]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AttackUntilAuraGenerationTests(unittest.TestCase):
    def test_the_pet_attacks_before_the_trigger_in_the_treatment_phase_until_the_aura_then_stops(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID), real_proc())
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        attacks = indices(steps, 'attack', pet=True)
        triggers = indices(steps, 'cast', spell=570141)
        self.assertEqual((len(attacks), len(triggers)), (1, 1))
        at = attacks[0]
        self.assertEqual(steps[at - 1], {'action': 'pet_stance', 'actor': CASTER, 'stance': 2})
        self.assertEqual(steps[at + 1]['metric'], 'pet_entry')
        waited = steps[at + 2]
        self.assertEqual({key: waited[key] for key in ('action', 'actor', 'metric', 'spell', 'min', 'within_ms')},
                         {'action': 'assert', 'actor': CASTER, 'metric': 'aura', 'spell': HOLD, 'min': 1,
                          'within_ms': 90000})
        self.assertEqual(steps[at + 3], {'action': 'pet_stance', 'actor': CASTER, 'stance': 0})
        self.assertEqual((steps[at + 4]['action'], steps[at + 4]['ms']), ('wait', 500))
        self.assertLess(at + 4, triggers[0])
        self.assertGreater(at, min(indices(steps, 'learn', spell=GALE_SPELL)))
        self.assertGreater(scenario['timeout_ms'], 90000)
        self.assertIn(f'until the caster holds aura {HOLD}', scenario['contract'])
        self.assertNotIn('set passive again after', scenario['contract'])
        option = expectation.model[summoned_pet.NAME]
        self.assertEqual(option['engaged_labels'], [f'{GALE_SPELL} summoned_pet engaged after'])
        self.assertEqual(option['attack_until_aura']['spell'], HOLD)

    def test_the_control_phase_never_sends_the_pet(self):
        scenario, _ = behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID), real_proc())
        steps = scenario['steps']
        before = f'{GALE_SPELL} spell_damage_total before'
        measured = [index for index, step in enumerate(steps) if step.get('label') == before]
        self.assertEqual(len(measured), 1)
        self.assertEqual([index for index in indices(steps, 'attack', pet=True) if index < measured[0]], [])

    def test_the_other_keys_are_refused_with_it(self):
        refused = (with_pet(pet_attack_ms=3000), with_pet(pet_attack_in_before=True),
                   with_pet(attack_until_aura={'spell': HOLD}),
                   with_pet(attack_until_aura={**UNTIL, 'timeout_ms': 90001}),
                   with_pet(attack_until_aura={**UNTIL, 'timeout_ms': 999}),
                   with_pet(attack_until_aura={**UNTIL, 'extra': 1}),
                   with_pet(attack_until_aura={'spell': 0, 'timeout_ms': 5000}),
                   real_proc(attack_swings=5))
        for entry in refused:
            with self.subTest(option=entry[summoned_pet.NAME], swings=entry.get('attack_swings')), \
                    self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID), entry)

    def test_without_the_key_the_scenario_is_unchanged(self):
        entry = real_proc(**{summoned_pet.NAME: {'spell': 804019, 'entry': ELEMENTAL, 'pet_stance': 2,
                                                  'summon_wait_ms': 24000, 'pet_attack_ms': 6000,
                                                  'pet_attack_in_before': False}})
        scenario, [expectation] = behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID), entry)
        self.assertEqual(indices(scenario['steps'], 'assert', metric='aura', spell=HOLD), [])
        self.assertNotIn('attack_until_aura', expectation.model[summoned_pet.NAME])
        self.assertNotIn('until the caster holds', scenario['contract'])
        self.assertEqual(len(indices(scenario['steps'], 'attack', pet=True)), 1)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AttackUntilAuraJudgeTests(unittest.TestCase):
    def judged(self, after: float, held: float = 1.0, ready: float = ELEMENTAL, engaged: float = ELEMENTAL):
        _, [expectation] = behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID), real_proc())
        model = expectation.model
        option = model[summoned_pet.NAME]
        values = {model['before_label']: 0.0, model['after_label']: after, option['ready_label']: ready,
                  option['engaged_labels'][0]: engaged, option['attack_until_aura']['label']: held}
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_a_tripled_gale_after_the_real_proc_is_ok(self):
        self.assertEqual(self.judged(1860.0).status, 'ok')

    def test_a_plain_gale_alerts(self):
        self.assertEqual(self.judged(620.0).status, 'alert')

    def test_an_aura_that_never_arrived_is_unmeasured(self):
        verdict = self.judged(1860.0, held=0.0)
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn(f'aura {HOLD} was not on the caster', verdict.explanation)

    def test_a_missing_pet_is_unmeasured(self):
        self.assertEqual(self.judged(1860.0, ready=0.0).status, 'unmeasured')


if __name__ == '__main__':
    unittest.main()
