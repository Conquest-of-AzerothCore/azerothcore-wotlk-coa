from pathlib import Path
import shutil
import tempfile
import unittest

from behaviours import behaviour_scenario
from conformance import ManifestWriter, add_behaviour
from metric_delta_options.weapon_set import parse
from profile import DBC_DIR, load_fixture_class_file
import run

PRIMALIST_FIXTURE = {
    'class_id': 31, 'name': 'Primalist', 'race': 1, 'level': 60,
    'weapon': {'item': 2533, 'slot': 15, 'subclass': 5, 'min_damage': 84.53, 'max_damage': 119.41,
               'speed_ms': 3300, 'inventory_type': 17, 'normalized_speed': 3.3, 'skill_line': 160},
    'weapon_sets': {
        'Wildwalker': {
            'main_hand': {'item': 2533, 'slot': 15, 'subclass': 5, 'min_damage': 84.53, 'max_damage': 119.41,
                          'speed_ms': 3300, 'inventory_type': 17, 'normalized_speed': 3.3, 'skill_line': 160},
            'off_hand': None, 'ranged': None,
        },
        'Mountain King': {
            'main_hand': {'item': 2028, 'slot': 15, 'subclass': 4, 'min_damage': 19.98, 'max_damage': 33.3,
                          'speed_ms': 2400, 'inventory_type': 13, 'normalized_speed': 2.4, 'skill_line': 54},
            'off_hand': {'item': 2028, 'slot': 16, 'subclass': 4, 'min_damage': 19.98, 'max_damage': 33.3,
                         'speed_ms': 2400, 'inventory_type': 13, 'normalized_speed': 2.4, 'skill_line': 54},
            'ranged': None,
        },
    },
    'default_weapon_set': 'Wildwalker',
    'spell_weapon_sets': {'520566': 'Wildwalker'},
    'skill_lines': [110, 112, 114, 160, 496],
    'ratings': {'spell_hit_rating': 10000, 'melee_hit_rating': 10000, 'expertise_rating': 10000},
    'reference_stats': {'attack_power': 126.0, 'ranged_attack_power': 47.0,
                        'spell_power 1': 0.0, 'spell_power 2': 0.0, 'spell_power 3': 0.0,
                        'spell_power 4': 0.0, 'spell_power 5': 0.0, 'spell_power 6': 0.0,
                        'stat 0': 73.0, 'stat 1': 57.0, 'stat 2': 75.0, 'stat 3': 100.0, 'stat 4': 108.0,
                        'skill 110': 300.0, 'skill 112': 300.0, 'skill 114': 300.0, 'skill 160': 300.0,
                        'skill 496': 300.0},
}

WILDCLAW = 520566
ENTRY = {
    'spell': WILDCLAW, 'name': 'Wildclaw (dual-wield strike)', 'kind': 'metric_delta',
    'label_suffix': 'dual_wield', 'quote': 'Strike with both weapons',
    'trigger_spell': WILDCLAW, 'target': 'dummy', 'measure_actor': 'caster',
    'gate_timing': 'start', 'trigger_only_after': True, 'cast_power': 1000,
    'metric': 'spell_damage_count', 'fields': {'spell': WILDCLAW},
    'before_expected': 0, 'expected': 1, 'wait_ms': 500,
    'weapon_set': 'Mountain King',
}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class WeaponSetOptionTests(unittest.TestCase):
    def test_weapon_set_equips_mainhand_and_offhand_and_skill_line(self):
        scenario, [expectation] = behaviour_scenario(PRIMALIST_FIXTURE, ENTRY)
        run.validate(scenario)
        equips = [(step['item'], step['slot']) for step in scenario['steps'] if step['action'] == 'equip']
        self.assertEqual(equips, [(2028, 15), (2028, 16)])
        skills = [step['skill'] for step in scenario['steps'] if step['action'] == 'set_skill']
        self.assertIn(54, skills)
        self.assertEqual(expectation.model['weapon_set'], 'Mountain King')
        self.assertIn('Per-entry weapon_set override equips Mountain King.', scenario['contract'])

    def test_without_weapon_set_scenario_keeps_default_weapon_and_no_model_key(self):
        plain_entry = {key: value for key, value in ENTRY.items() if key != 'weapon_set'}
        scenario, [expectation] = behaviour_scenario(PRIMALIST_FIXTURE, plain_entry)
        run.validate(scenario)
        equips = [(step['item'], step['slot']) for step in scenario['steps'] if step['action'] == 'equip']
        self.assertEqual(equips, [(2533, 15)])
        self.assertNotIn('weapon_set', expectation.model)
        self.assertNotIn('Per-entry weapon_set override', scenario['contract'])

    def test_add_behaviour_overrides_spell_weapon_sets_without_bleeding_skills(self):
        import json
        out = Path(tempfile.mkdtemp(prefix='conformance-weapon-set-'))
        try:
            (out / 'scenarios').mkdir()
            writer = ManifestWriter(PRIMALIST_FIXTURE, out)
            add_behaviour(writer, ENTRY)
            self.assertEqual(len(writer.entries), 1)
            scenario = json.loads((out / writer.entries[0]['file']).read_text(encoding='utf-8'))
            equips = [(step['item'], step['slot']) for step in scenario['steps'] if step['action'] == 'equip']
            self.assertEqual(equips, [(2028, 15), (2028, 16)])
        finally:
            shutil.rmtree(out)

    def test_add_behaviour_handles_effectiveness_delta_and_explicit_none_weapon_set(self):
        import json
        out = Path(tempfile.mkdtemp(prefix='conformance-weapon-set-eff-'))
        try:
            (out / 'scenarios').mkdir()
            eff_entry = {
                'spell': WILDCLAW, 'name': 'Wildclaw (effectiveness weapon_set)', 'kind': 'effectiveness_delta',
                'variant': 'eff_ws', 'label_suffix': 'eff_ws', 'quote': 'Strike with both weapons',
                'trigger_spell': WILDCLAW, 'gate_spell': 680395, 'target': 'dummy', 'measure_actor': 'caster',
                'cast_power': 1000, 'metric': 'attack_time_ms', 'fields': {'hand': 0},
                'before_expected': 2400, 'expected': 2000, 'wait_ms': 200, 'weapon_set': 'Mountain King',
            }
            writer = ManifestWriter(PRIMALIST_FIXTURE, out)
            add_behaviour(writer, eff_entry)
            scenario = json.loads((out / writer.entries[0]['file']).read_text(encoding='utf-8'))
            equips = [(step['item'], step['slot']) for step in scenario['steps'] if step['action'] == 'equip']
            skills = [step['skill'] for step in scenario['steps'] if step['action'] == 'set_skill']
            self.assertEqual(equips, [(2028, 15), (2028, 16)])
            self.assertIn(54, skills)
            self.assertEqual(writer.entries[0]['expectations'][0]['model']['weapon_set'], 'Mountain King')
            fixture_dw = {**PRIMALIST_FIXTURE, 'spell_weapon_sets': {str(WILDCLAW): 'Mountain King'}}
            none_writer = ManifestWriter(fixture_dw, out)
            add_behaviour(none_writer, {**ENTRY, 'variant': 'none_ws', 'weapon_set': None})
            none_scenario = json.loads((out / none_writer.entries[0]['file']).read_text(encoding='utf-8'))
            none_equips = [(step['item'], step['slot']) for step in none_scenario['steps']
                           if step['action'] == 'equip']
            self.assertEqual(none_equips, [(2028, 15), (2028, 16)])
            self.assertNotIn('weapon_set', none_writer.entries[0]['expectations'][0]['model'])
        finally:
            shutil.rmtree(out)

    def test_invalid_or_unknown_weapon_set_is_refused(self):
        for bad in ('', '   ', ' Mountain King', 123, True, ['Mountain King']):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                parse(bad)
        with self.assertRaisesRegex(ValueError, 'not in class_file weapon_sets'):
            behaviour_scenario(PRIMALIST_FIXTURE, {**ENTRY, 'weapon_set': 'NoSuchSet'})
        with self.assertRaisesRegex(ValueError, 'not in class_file weapon_sets'):
            behaviour_scenario(load_fixture_class_file(19), {**ENTRY, 'spell': 527023,
                                                             'quote': 'divine steed', 'trigger_spell': 527023,
                                                             'weapon_set': 'Mountain King'})

    def test_unfit_weapon_set_for_trigger_spell_is_refused(self):
        wand_set = {
            'WandOnly': {
                'main_hand': None, 'off_hand': None,
                'ranged': {'item': 5239, 'slot': 17, 'subclass': 19, 'min_damage': 39.0, 'max_damage': 74.0,
                           'speed_ms': 1600, 'inventory_type': 26, 'normalized_speed': 2.8, 'skill_line': 228},
            },
        }
        fixture = {**PRIMALIST_FIXTURE, 'weapon_sets': {**PRIMALIST_FIXTURE['weapon_sets'], **wand_set}}
        with self.assertRaisesRegex(ValueError, 'does not fit trigger spell'):
            behaviour_scenario(fixture, {**ENTRY, 'weapon_set': 'WandOnly'})


if __name__ == '__main__':
    unittest.main()
