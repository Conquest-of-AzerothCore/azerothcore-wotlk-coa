import unittest

from procs import proc_plan, proc_scenario
from profile import DBC_DIR, load_class_file

RUNEMASTER = 32
FIRE_ENGRAVING = 653211
EARTH_ENGRAVING = 653219
BURNED_ETCHING = 500476
BURNED_ETCHING_MODIFIER = 500475
EARTHEN_FISTS = 806982


def plain_entry(aura: int) -> dict:
    return next(entry for entry in load_class_file(RUNEMASTER)['procs']
                if entry['aura'] == aura and 'chance_modifiers' not in entry)


def class_file_with(entry: dict) -> dict:
    class_file = load_class_file(RUNEMASTER)
    others = [proc for proc in class_file['procs']
              if proc['aura'] != entry['aura'] or proc.get('chance_modifiers') != entry.get('chance_modifiers')]
    return {**class_file, 'procs': [*others, entry]}


def learned_entry(**changes) -> dict:
    return {**plain_entry(FIRE_ENGRAVING), 'chance_modifiers': [[BURNED_ETCHING, BURNED_ETCHING_MODIFIER, 1]],
            **changes}


def held_entry(stacks: int = 1, **changes) -> dict:
    entry = plain_entry(EARTH_ENGRAVING)
    return {**entry, 'attempt_auras': [*entry['attempt_auras'],
                                       {'spell': EARTHEN_FISTS, 'stacks': stacks, 'source': 'held stacks'}],
            'chance_modifiers': [[EARTHEN_FISTS, EARTHEN_FISTS, 1]], **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ChanceModifierPointsTests(unittest.TestCase):
    def test_a_learned_modifier_adds_the_dbc_points_of_another_spell_and_is_learned(self):
        entry = learned_entry()
        self.assertEqual(proc_plan(class_file_with(entry), entry).chance_pct, 35.0)
        scenario, [expectation, *_] = proc_scenario(class_file_with(entry), entry)
        learned = [step['spell'] for step in scenario['steps'] if step['action'] == 'learn']
        self.assertIn(BURNED_ETCHING, learned)
        self.assertNotIn(BURNED_ETCHING_MODIFIER, learned)
        self.assertEqual(expectation.model['chance_modifier_points'],
                         [{'spell': BURNED_ETCHING, 'points_spell': BURNED_ETCHING_MODIFIER, 'effect': 1, 'stacks': 1,
                           'held': False, 'points': 5}])
        self.assertNotIn('chance_modifiers', expectation.model)
        self.assertEqual(expectation.label, f'{FIRE_ENGRAVING} proc_rate with {BURNED_ETCHING}')

    def test_a_held_modifier_is_not_learned_and_adds_its_points_per_held_stack(self):
        for stacks, chance in ((1, 25.0), (2, 35.0)):
            entry = held_entry(stacks)
            with self.subTest(stacks=stacks):
                self.assertEqual(proc_plan(class_file_with(entry), entry).chance_pct, chance)
        scenario, [expectation, *_] = proc_scenario(class_file_with(held_entry()), held_entry())
        self.assertNotIn(EARTHEN_FISTS, [step['spell'] for step in scenario['steps'] if step['action'] == 'learn'])
        self.assertIn(EARTHEN_FISTS, [step['spell'] for step in scenario['steps'] if step['action'] == 'set_aura'])
        self.assertTrue(expectation.model['chance_modifier_points'][0]['held'])

    def test_a_malformed_triple_or_an_effect_that_is_not_a_chance_modifier_is_refused(self):
        for modifiers in ([[BURNED_ETCHING, BURNED_ETCHING_MODIFIER, 3]], [[BURNED_ETCHING, '500475', 1]],
                          [[BURNED_ETCHING, BURNED_ETCHING_MODIFIER, True]], [[BURNED_ETCHING, BURNED_ETCHING_MODIFIER,
                                                                               0]]):
            entry = learned_entry(chance_modifiers=modifiers)
            with self.subTest(modifiers=modifiers), self.assertRaises(ValueError):
                proc_plan(class_file_with(entry), entry)
        entry = held_entry(6)
        with self.assertRaisesRegex(ValueError, 'StackAmount'):
            proc_plan(class_file_with(entry), entry)

    def test_compare_reads_the_dbc_points_again_and_a_changed_value_alerts(self):
        from compare import DbcTooltips, Verdict, stated_chance
        from profile import base_steps
        from test_behaviours import FakeRun
        entry = learned_entry()
        class_file = class_file_with(entry)
        _, [expectation, *_] = proc_scenario(class_file, entry)
        values = {step['label']: 0.0 for step in base_steps(class_file) if step.get('action') == 'assert'}
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'key', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        manifest = {'class_file': class_file}

        class Changed(DbcTooltips):
            def effect_points(self, spell_id, effect):
                return 9, 1

        tooltips = DbcTooltips(DBC_DIR, class_file)
        self.assertEqual(stated_chance(manifest, FakeRun(values), expectation, tooltips, base, 0.35), 35.0)
        changed = stated_chance(manifest, FakeRun(values), expectation, Changed(DBC_DIR, class_file), base, 0.35)
        self.assertEqual(changed.status, 'alert')


if __name__ == '__main__':
    unittest.main()
