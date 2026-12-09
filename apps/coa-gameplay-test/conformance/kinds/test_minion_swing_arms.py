import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from coverage import BEHAVIOUR, verdict_evidence
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun, base_verdict

ENTRY = {'spell': 706948, 'name': 'Fetid Mark (Skeletal Warrior swings with and without the mark)',
         'kind': 'minion_swing_arms', 'label_suffix': 'swing_arms',
         'quote': 'increases the damage the target takes from your Skeletal Warriors by $706949s1%',
         'raise_spell': 500970, 'command_spell': 504868, 'minion_entry': 50065, 'aura': 706949, 'stacks': 10,
         'holder': 'dummy', 'expected': 10, 'windows': 6, 'window_ms': 6000, 'player_spell_power': 3000}
OWNER_ENTRY = {**ENTRY, 'spell': 574138, 'name': 'Rotting Flesh (minion swings with and without the stacks)',
               'quote': 'increasing their damage dealt by $573131s1% per stack', 'aura': 573131, 'holder': 'owner',
               'expected': 20}
PET_ENTRY = {'spell': 705715, 'name': 'Gift of Air (the Air Elemental swings with and without the aura)',
             'kind': 'minion_swing_arms', 'label_suffix': 'pet_swing_arms',
             'quote': 'now empowers your Air Elemental with Gift of Air for $804033d.', 'summon': 804019, 'minion_entry': 500941,
             'aura': 804033, 'aura_effect': 1, 'stacks': 1, 'holder': 'pet', 'expected': 20, 'windows': 6,
             'window_ms': 15000}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class MinionSwingArmsTests(unittest.TestCase):
    def built(self, entry=None):
        return behaviour_scenario(load_fixture_class_file(23), entry or ENTRY)

    def values(self, expectation, control_swing: float, treatment_swing: float, swings: int = 3,
               held: float | None = None) -> dict:
        values, total, count = {}, 0.0, 0
        model = expectation.model
        stacks = model['stacks'] if model['holder'] != 'owner' or 'summon' in model else 1
        for window in range(len(expectation.model['windows']['control'])):
            for arm, swing in (('control', control_swing), ('treatment', treatment_swing)):
                labels = expectation.model['windows'][arm][window]
                values[labels['start total']], values[labels['start count']] = total, count
                total, count = total + swing * swings + (window % 2) * 0.5, count + swings
                values[labels['end total']], values[labels['end count']] = total, count
                values[labels['aura']] = (stacks if held is None else held) if arm == 'treatment' else 0
        return values

    def judged(self, control_swing: float, treatment_swing: float, **options):
        _, [expectation] = self.built(options.pop('entry', None))
        values = self.values(expectation, control_swing, treatment_swing, **options)
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_the_arms_alternate_and_set_the_aura_only_in_treatment(self):
        scenario, [expectation] = self.built()
        run.validate(scenario)
        auras = [step for step in scenario['steps'] if step['action'] == 'set_aura']
        self.assertEqual([step['stacks'] for step in auras[:4]], [0, 0, 10, 0])
        self.assertTrue(all(step['target'] == 'dummy' and step['caster'] == 'caster' for step in auras))
        self.assertEqual(scenario['players'][0]['spell_power'], 3000)
        self.assertEqual(expectation.model['expected'], 10.0)

    def test_the_owner_holds_a_summon_aura_read_on_the_minion(self):
        scenario, [expectation] = self.built(OWNER_ENTRY)
        run.validate(scenario)
        auras = [step for step in scenario['steps'] if step['action'] == 'set_aura']
        self.assertTrue(all('target' not in step for step in auras))
        reads = [step for step in scenario['steps']
                 if 'swing_arms' in step.get('label', '') and step['label'].endswith(' aura')]
        self.assertEqual(len(reads), 2 * len(expectation.model['windows']['control']))
        self.assertTrue(all(step['metric'] == 'owned_creature_count' and step['spell'] == 573131 for step in reads))
        self.assertEqual(expectation.model['expected'], 20.0)

    def test_the_stated_bonus_passes_and_its_mutants_alert(self):
        self.assertEqual(self.judged(1000.0, 1100.0).status, 'ok')
        self.assertEqual(self.judged(1000.0, 1010.0).status, 'alert')
        self.assertEqual(self.judged(1000.0, 1200.0).status, 'alert')

    def test_an_unheld_aura_or_a_missing_arm_is_not_judged(self):
        self.assertEqual(self.judged(1000.0, 1100.0, held=3).status, 'unmeasured')
        self.assertEqual(self.judged(1000.0, 1100.0, swings=0).status, 'unmeasured')

    def test_an_entry_without_a_treatment_aura_has_no_contrast_and_is_refused(self):
        with self.assertRaises(ValueError):
            self.built({**ENTRY, 'stacks': 0})
        with self.assertRaises(ValueError):
            self.built({**ENTRY, 'expected': 1})

    def test_an_ok_verdict_is_behaviour_evidence_through_its_event_metric(self):
        verdict = self.judged(1000.0, 1100.0)
        self.assertEqual(verdict_evidence(verdict, ENTRY['quote'], {}), BEHAVIOUR)

    def test_pooled_parts_judge_every_window_of_every_part_and_name_a_failing_part(self):
        from kinds.minion_swing_arms import POOLED_JUDGE
        _, [expectation] = self.built()
        good = FakeRun(self.values(expectation, 1000.0, 1100.0))
        pooled = POOLED_JUDGE(base_verdict(expectation), [good, good], expectation.model)
        self.assertEqual(pooled.status, 'ok')
        self.assertEqual(pooled.detail['bonus']['trials'], 2 * len(expectation.model['windows']['control']))
        self.assertIn('2 parts pooled', pooled.explanation)
        unheld = FakeRun(self.values(expectation, 1000.0, 1100.0, held=3))
        unheld.key = 'part-2'
        failed = POOLED_JUDGE(base_verdict(expectation), [good, unheld], expectation.model)
        self.assertEqual(failed.status, 'unmeasured')
        self.assertTrue(failed.explanation.startswith('part-2: '))

    def test_a_summoned_pet_is_read_by_its_guid_with_the_aura_set_on_it(self):
        scenario, [expectation] = self.built(PET_ENTRY)
        run.validate(scenario)
        steps = scenario['steps']
        summon = next(index for index, step in enumerate(steps) if step.get('spell') == 804019
                      and step['action'] == 'cast')
        ready = steps[summon + 1]
        self.assertEqual((ready['metric'], ready['equals'], ready['within_ms']), ('pet_entry', 500941, 24000))
        self.assertIn({'action': 'attack', 'actor': 'caster', 'target': 'dummy', 'pet': True}, steps)
        auras = [step for step in steps if step['action'] == 'set_aura']
        self.assertEqual([step['stacks'] for step in auras[:4]], [0, 0, 1, 0])
        self.assertTrue(all(step['pet'] is True and 'target' not in step for step in auras))
        swings = [step for step in steps if step.get('metric', '').startswith('pet_melee_plain')]
        self.assertTrue(swings and all('entry' not in step for step in swings))
        held = [step for step in steps if step.get('label', '').endswith(' aura')]
        self.assertTrue(all(step['metric'] == 'pet_aura_stacks' and step['spell'] == 804033 for step in held))
        self.assertEqual(expectation.model['summon'], 804019)
        self.assertEqual(expectation.model['expected'], 20.0)
        self.assertGreater(scenario['timeout_ms'], 24000 + 2 * 6 * 16000)

    def test_the_owner_can_hold_the_aura_while_the_pet_is_read(self):
        scenario, [expectation] = self.built({**PET_ENTRY, 'holder': 'owner', 'aura': 804033})
        reads = [step for step in scenario['steps'] if step.get('label', '').endswith(' aura')]
        self.assertTrue(all(step['metric'] == 'aura_stacks' and step['actor'] == 'caster' for step in reads))
        self.assertTrue(all('pet' not in step for step in scenario['steps'] if step['action'] == 'set_aura'))
        values = self.values(expectation, 1000.0, 1200.0)
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status, 'ok')

    def test_the_pet_arms_judge_the_stated_bonus_and_an_unheld_aura_is_not_judged(self):
        self.assertEqual(self.judged(1000.0, 1200.0, entry=PET_ENTRY).status, 'ok')
        self.assertEqual(self.judged(1000.0, 1000.0, entry=PET_ENTRY).status, 'alert')
        self.assertEqual(self.judged(1000.0, 1200.0, entry=PET_ENTRY, held=3).status, 'unmeasured')

    def test_the_two_ways_to_raise_a_minion_do_not_mix(self):
        for extra in ({'raise_spell': 500970}, {'command_spell': 504868}):
            with self.assertRaises(ValueError):
                self.built({**PET_ENTRY, **extra})
        with self.assertRaises(ValueError):
            self.built({**PET_ENTRY, 'holder': 'bogus'})
        with self.assertRaises(ValueError):
            self.built({**ENTRY, 'pet_stance': 1})
        with self.assertRaises(ValueError):
            self.built({**ENTRY, 'holder': 'pet'})
        with self.assertRaises(ValueError):
            self.built({key: value for key, value in ENTRY.items() if key != 'command_spell'})

    def test_an_entry_without_summon_keeps_its_scenario(self):
        scenario, _ = self.built()
        self.assertFalse(any(step.get('metric') == 'pet_entry' for step in scenario['steps']))
        self.assertTrue(all(step.get('entry') == 50065 for step in scenario['steps']
                            if step.get('metric', '').startswith('pet_melee_plain')))
