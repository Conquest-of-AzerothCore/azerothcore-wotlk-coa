from pathlib import Path
import sys
import types
import unittest

from classes import class_spells
from hits import base_energy_steps, hit_parts
from profile import load_class_file
from values import AURA_APPLYING_EFFECTS, value_scenario

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run

DBC_DIR = Path('/srv/coa/server-data/dbc')
HEADER = Path(__file__).resolve().parents[3] / 'src/server/coa/AscensionSpellProgressionData.h'
BARBARIAN_CLASS_ID = 12
MAIMING_SPEAR = 804139
STAGE_ENERGY_SPELL = 520711
ENERGY = 3
BASE_ENERGY = {'power': ENERGY, 'value': 100, 'source': 'seeded'}


def barbarian_spell(class_file, spell_id):
    spells = class_spells(DBC_DIR, BARBARIAN_CLASS_ID, HEADER, class_file['level'],
                          [entry['spell'] for entry in class_file.get('extra_spells', [])])
    return next(spell for spell in spells if spell_id in spell.ranks)


class BaseEnergyStepsTest(unittest.TestCase):
    def facts(self, cost=0, percent=20, power=ENERGY):
        return types.SimpleNamespace(mana_cost=cost, mana_cost_percentage=percent, power_type=power)

    def test_a_percent_of_base_energy_cost_fills_the_recorded_base_energy(self):
        self.assertEqual(base_energy_steps({'base_energy': BASE_ENERGY}, self.facts()),
                         [{'action': 'set_power', 'actor': 'caster', 'power': ENERGY, 'value': 100}])

    def test_without_the_key_a_flat_cost_or_another_power_nothing_is_added(self):
        self.assertEqual(base_energy_steps({}, self.facts()), [])
        self.assertEqual(base_energy_steps({'base_energy': BASE_ENERGY}, self.facts(cost=30, percent=0)), [])
        self.assertEqual(base_energy_steps({'base_energy': BASE_ENERGY}, self.facts(power=0)), [])

    def test_a_cost_above_the_recorded_base_energy_is_refused(self):
        with self.assertRaises(ValueError):
            base_energy_steps({'base_energy': BASE_ENERGY}, self.facts(cost=50, percent=60))

    def test_a_malformed_base_energy_is_refused(self):
        for base in ({'power': 0, 'value': 100}, {'power': ENERGY, 'value': 0}, {'power': ENERGY, 'value': '100'}):
            with self.assertRaises(ValueError):
                base_energy_steps({'base_energy': base}, self.facts())


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class EnergyFillBeforeEveryHitCastTest(unittest.TestCase):
    def scenario(self, class_file):
        scenario, _ = hit_parts(class_file, barbarian_spell(class_file, STAGE_ENERGY_SPELL), 3,
                                rank_id=STAGE_ENERGY_SPELL)[0]
        run.validate(scenario)
        return scenario['steps']

    def test_every_cast_is_preceded_by_the_energy_fill_when_the_class_records_base_energy(self):
        steps = self.scenario({**load_class_file(BARBARIAN_CLASS_ID), 'base_energy': BASE_ENERGY})
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        fills = [index for index, step in enumerate(steps)
                 if step == {'action': 'set_power', 'actor': 'caster', 'power': ENERGY, 'value': 100}]
        self.assertEqual(len(fills), len(casts))
        self.assertTrue(all(fill < cast for fill, cast in zip(fills, casts)))

    def test_mutant_without_base_energy_adds_no_fill(self):
        class_file = {key: value for key, value in load_class_file(BARBARIAN_CLASS_ID).items()
                      if key != 'base_energy'}
        self.assertFalse([step for step in self.scenario(class_file) if step['action'] == 'set_power'
                          and step['power'] == ENERGY and step['value'] == 100])


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class AuraAmountOnlyOnAuraApplyingEffectsTest(unittest.TestCase):
    def labels(self, spell_id, opted_in=True):
        class_file = load_class_file(BARBARIAN_CLASS_ID)
        class_file = {**class_file, 'aura_amount_requires_aura_effect': opted_in}
        _, expectations, _ = value_scenario(class_file, barbarian_spell(class_file, spell_id), spell_id)
        return {expectation.label for expectation in expectations}

    def test_a_stale_aura_name_on_a_non_aura_effect_has_no_aura_amount_read(self):
        labels = self.labels(MAIMING_SPEAR)
        self.assertFalse([label for label in labels if label.startswith(f'{MAIMING_SPEAR} aura_amount e1 ')])

    def test_without_the_opt_in_the_stale_aura_name_keeps_its_aura_amount_read(self):
        labels = self.labels(MAIMING_SPEAR, opted_in=False)
        self.assertTrue([label for label in labels if label.startswith(f'{MAIMING_SPEAR} aura_amount e1 ')])

    def test_a_real_aura_effect_of_the_same_spell_keeps_its_aura_amount_read(self):
        self.assertTrue([label for label in self.labels(MAIMING_SPEAR)
                         if label.startswith(f'{MAIMING_SPEAR} aura_amount e2 ')])

    def test_the_aura_applying_effects_are_those_of_spell_effect_info_is_aura(self):
        self.assertEqual(AURA_APPLYING_EFFECTS, {6, 27, 35, 65, 119, 128, 129, 143, 190})


if __name__ == '__main__':
    unittest.main()
