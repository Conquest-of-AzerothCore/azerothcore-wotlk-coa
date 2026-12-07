import copy
import sys
from pathlib import Path
import unittest

from behaviours import behaviour_scenario
from compare import Run, Verdict, judge_hit
from hits import (CREATURE_WEAPON, CreatureWeapon, Unmodelled, creature_weapon_range, measured_hit_model,
                  reference_script_hit_model)
from profile import DBC_DIR, known_aura_label, load_class_file
from test_hits import measured_reference

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run  # noqa: E402

TINKER = 28
LASER_BEAM = 807291
ZIGGI = 500481
BUILD_ZIGGI = 524840
LEVEL = 60
PET_AP = 121.0
PET_ATTACK_MS = 2000
PET_WEAPON_MIN = 137.28572082519531
MODEL_MEAN = (137 + 197) / 2 + 24
HITS = 25


def pet_charge(**changes) -> dict:
    entry = next(entry for entry in load_class_file(TINKER)['behaviours']
                 if entry['spell'] == LASER_BEAM and entry.get('variant') == 'pet_charge')
    return {**copy.deepcopy(entry), **changes}


def without(entry: dict, *keys: str) -> dict:
    return {key: value for key, value in entry.items() if key not in keys}


def weapon(**changes) -> dict:
    return {**pet_charge()[CREATURE_WEAPON], **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CreatureWeaponModelTests(unittest.TestCase):
    def setUp(self):
        self.tinker = load_class_file(TINKER)

    def generated(self, entry: dict):
        scenario, [hit] = behaviour_scenario(self.tinker, entry)
        return scenario, hit

    def measured(self, hit, attack_power=PET_AP, weapon_min=PET_WEAPON_MIN) -> dict:
        reads = hit.model[CREATURE_WEAPON]['reads']
        return {**measured_reference(self.tinker, hit),
                **{known_aura_label(aura): 0 for aura in self.tinker.get('known_auras', [])},
                reads['attack_power']: attack_power, reads['attack_time_ms']: PET_ATTACK_MS,
                reads['weapon_min']: weapon_min}

    def test_the_creature_range_follows_the_server_formula(self):
        creature = CreatureWeapon(ZIGGI, 1.0, 1.5, 0.4, 0.4, PET_ATTACK_MS)
        low, high = creature_weapon_range(creature, LEVEL, PET_AP)
        self.assertAlmostEqual(low, PET_WEAPON_MIN, places=4)
        self.assertAlmostEqual(high, (90 + PET_AP / 14) * 2, places=4)

    def test_the_reference_model_takes_the_device_attack_power_from_rap_and_intellect(self):
        _, hit = self.generated(pet_charge())
        self.assertEqual(hit.model['reference']['mean'], MODEL_MEAN)
        self.assertIn('creature 500481 weapon', hit.displayed)

    def test_the_measured_model_uses_the_creature_reads(self):
        _, hit = self.generated(pet_charge())
        self.assertEqual(measured_hit_model(self.tinker, hit, self.measured(hit)).mean, MODEL_MEAN)

    def test_mutant_creature_weapon_minimum_is_unmodelled(self):
        _, hit = self.generated(pet_charge())
        with self.assertRaises(Unmodelled):
            measured_hit_model(self.tinker, hit, self.measured(hit, weapon_min=PET_WEAPON_MIN / 2))

    def test_mutant_player_weapon_model_misses_the_creature_mean(self):
        _, hit = self.generated(without(pet_charge(), CREATURE_WEAPON))
        self.assertNotAlmostEqual(hit.model['reference']['mean'], MODEL_MEAN, places=0)

    def judged(self, mean: float) -> Verdict:
        scenario, hit = self.generated(pet_charge())
        labels = hit.model['measurements']
        values = {**self.measured(hit), labels['total']: mean * HITS, labels['count']: HITS,
                  hit.model['control_label']: 0}
        base = Verdict(label=hit.label, status='unmeasured', measured=None, expected=None, low=None, high=None,
                       explanation='')
        found = Run(key='seeded', status='ok', message='', values=values, steps=[], max_step_ms=None)
        return judge_hit(base, self.tinker, [(scenario, found, hit)], measured_hit_model)

    def test_seeded_creature_weapon_hits_are_ok(self):
        verdict = self.judged(MODEL_MEAN)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)

    def test_mutant_server_dealing_only_the_tooltip_points_alerts(self):
        self.assertEqual(self.judged(24.0).status, 'alert')

    def test_mutant_witness_mismatch_is_judged_unmodelled(self):
        scenario, hit = self.generated(pet_charge())
        labels = hit.model['measurements']
        values = {**self.measured(hit, weapon_min=120.0), labels['total']: MODEL_MEAN * HITS, labels['count']: HITS,
                  hit.model['control_label']: 0}
        base = Verdict(label=hit.label, status='unmeasured', measured=None, expected=None, low=None, high=None,
                       explanation='')
        found = Run(key='seeded', status='ok', message='', values=values, steps=[], max_step_ms=None)
        self.assertEqual(judge_hit(base, self.tinker, [(scenario, found, hit)], measured_hit_model).status,
                         'unmodelled')


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CreatureWeaponScenarioTests(unittest.TestCase):
    def setUp(self):
        self.tinker = load_class_file(TINKER)

    def test_the_setup_cast_precedes_the_arms_and_the_creature_reads_follow_the_hits(self):
        scenario, [hit] = behaviour_scenario(self.tinker, pet_charge())
        run.validate(scenario)
        steps = scenario['steps']
        labels = [step.get('label', '') for step in steps]
        summon = next(index for index, step in enumerate(steps)
                      if step['action'] == 'cast' and step['spell'] == BUILD_ZIGGI)
        control = next(index for index, label in enumerate(labels) if label.startswith('control settle'))
        total = labels.index(hit.model['measurements']['total'])
        reads = [labels.index(label) for label in hit.model[CREATURE_WEAPON]['reads'].values()]
        self.assertLess(summon, control)
        self.assertTrue(all(read > total for read in reads))
        self.assertEqual(sum(step['action'] == 'cast' and step['spell'] == BUILD_ZIGGI for step in steps), 1)
        self.assertIn(f'casts [{BUILD_ZIGGI}] once', scenario['contract'])

    def test_without_the_key_nothing_is_read_or_recorded(self):
        scenario, [hit] = behaviour_scenario(self.tinker, without(pet_charge(), CREATURE_WEAPON, 'setup_casts'))
        self.assertNotIn(CREATURE_WEAPON, hit.model)
        self.assertFalse(any(step.get('metric') == 'owned_creature_weapon_damage_min' for step in scenario['steps']))
        self.assertFalse(any(step['action'] == 'cast' and step['spell'] == BUILD_ZIGGI for step in scenario['steps']))

    def test_malformed_entries_are_refused(self):
        for entry in (pet_charge(creature_weapon=without(weapon(), 'source')),
                      pet_charge(creature_weapon=weapon(min_per_level=2.0)),
                      pet_charge(creature_weapon=weapon(attack_time_ms=0)),
                      pet_charge(creature_weapon=weapon(rap='0.4')),
                      pet_charge(creature_cast=False),
                      without(pet_charge(), 'normalized_value'),
                      without(pet_charge(), 'caster_entry'),
                      pet_charge(setup_casts=[[BUILD_ZIGGI]]),
                      pet_charge(setup_casts=[['524840', 'caster']])):
            with self.subTest(entry={key: entry.get(key) for key in (CREATURE_WEAPON, 'setup_casts')}), \
                    self.assertRaises(ValueError):
                behaviour_scenario(self.tinker, entry)

    def test_a_creature_weapon_outside_a_normalized_value_hit_is_unmodelled(self):
        creature = CreatureWeapon(ZIGGI, 1.0, 1.5, 0.4, 0.4, PET_ATTACK_MS)
        with self.assertRaises(Unmodelled):
            reference_script_hit_model(self.tinker, LASER_BEAM, 805459, 805459, 1, creature=creature,
                                       known_auras=False)
