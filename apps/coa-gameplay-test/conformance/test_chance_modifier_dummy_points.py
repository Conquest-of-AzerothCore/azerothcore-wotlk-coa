import unittest

from compare import DbcTooltips, Verdict, stated_chance
from procs import proc_plan, proc_scenario
from profile import DBC_DIR, base_steps
from test_chance_modifier_points import FIRE_ENGRAVING, class_file_with, plain_entry

EXPANSIVE_ENGRAVER = 807496
AIR_ENGRAVING = 653223
ZENITH = 712389


def dummy_item(**changes) -> dict:
    return {'spell': EXPANSIVE_ENGRAVER, 'points_spell': EXPANSIVE_ENGRAVER, 'effect': 0,
            'while_held': AIR_ENGRAVING, **changes}


def air_entry(held: bool = True, **item) -> dict:
    entry = {key: value for key, value in plain_entry(FIRE_ENGRAVING).items()
             if key not in ('band', 'residual_target', 'min_detectable')}
    air = [{'spell': AIR_ENGRAVING, 'stacks': 1, 'source': 'held Air Engraving'}] if held else []
    return {**entry, 'attempt_auras': [*entry.get('attempt_auras', []), *air],
            'chance_modifiers': [dummy_item(**item)]}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ChanceModifierDummyPointsTests(unittest.TestCase):
    def test_the_dummy_points_add_to_the_chance_while_the_condition_aura_is_held(self):
        entry = air_entry()
        class_file = class_file_with(entry)
        self.assertEqual(proc_plan(class_file, entry).chance_pct, 60.0)
        scenario, [expectation, *_] = proc_scenario(class_file, entry)
        learned = [step['spell'] for step in scenario['steps'] if step['action'] == 'learn']
        self.assertIn(EXPANSIVE_ENGRAVER, learned)
        self.assertIn(AIR_ENGRAVING, [step['spell'] for step in scenario['steps'] if step['action'] == 'set_aura'])
        self.assertEqual(expectation.model['chance_modifier_points'],
                         [{'spell': EXPANSIVE_ENGRAVER, 'points_spell': EXPANSIVE_ENGRAVER, 'effect': 0, 'stacks': 1,
                           'held': False, 'points': 30, 'while_held': AIR_ENGRAVING}])
        self.assertEqual(expectation.label, f'{FIRE_ENGRAVING} proc_rate with {EXPANSIVE_ENGRAVER}')

    def test_the_form_is_refused_without_the_held_condition_aura_or_on_a_non_dummy_effect(self):
        for entry in (air_entry(held=False), air_entry(points_spell=ZENITH)):
            with self.subTest(entry=entry['chance_modifiers']), self.assertRaises(ValueError):
                proc_plan(class_file_with(entry), entry)

    def test_a_malformed_item_is_refused(self):
        for item in ({'effect': 3}, {'while_held': True}, {'spell': '807496'}):
            entry = air_entry(**item)
            with self.subTest(item=item), self.assertRaises(ValueError):
                proc_plan(class_file_with(entry), entry)
        entry = {**air_entry(), 'chance_modifiers': [{k: v for k, v in dummy_item().items() if k != 'while_held'}]}
        with self.assertRaises(ValueError):
            proc_plan(class_file_with(entry), entry)

    def test_compare_alerts_when_the_effect_is_no_longer_a_dummy(self):
        from test_behaviours import FakeRun
        entry = air_entry()
        class_file = class_file_with(entry)
        _, [expectation, *_] = proc_scenario(class_file, entry)
        values = {step['label']: 0.0 for step in base_steps(class_file) if step.get('action') == 'assert'}
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'key', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        manifest = {'class_file': class_file}

        class Changed(DbcTooltips):
            def spell_field(self, spell_id, field):
                return 107 if field == 'EffectApplyAuraName[0]' else super().spell_field(spell_id, field)

        tooltips = DbcTooltips(DBC_DIR, class_file)
        self.assertEqual(stated_chance(manifest, FakeRun(values), expectation, tooltips, base, 0.6), 60.0)
        changed = stated_chance(manifest, FakeRun(values), expectation, Changed(DBC_DIR, class_file), base, 0.6)
        self.assertEqual(changed.status, 'alert')


if __name__ == '__main__':
    unittest.main()
