import unittest

from behaviours import FORCED_CHANCE_OP, FORCED_CHANCE_OWNER_AURA
from proc_suppressed import suppressed_rolls
from procs import proc_scenario
from profile import CASTER, DBC_DIR, base_steps, load_class_file

RUNEMASTER_CLASS_ID = 32
DECODER = 706523
ELEMENTAL_BURST = 802202
FIRE_ENGRAVING = 653211
FIREBRAND = 653210
ICE_ENGRAVING = 653266


def decoder_entry(**changes) -> dict:
    entry = {'aura': DECODER, 'name': 'Decoder', 'tooltip': 'seeded', 'chance_token': '$h', 'band': True,
             'baseline': True, 'trigger': {'action': 'cast', 'spell': ELEMENTAL_BURST}, 'trigger_text': 'seeded',
             'event_metric': 'spell_cast_count', 'proc_spell': FIREBRAND, 'events_per_proc': 1,
             'base_mana_per_attempt': True, 'proc_spell_source': 'seeded', 'handler': 'seeded', 'spell_proc': {},
             'internal_cooldown_ms': 0,
             'attempt_auras': [{'spell': FIRE_ENGRAVING, 'stacks': 1, 'source': 'seeded'}], **changes}
    return {key: value for key, value in entry.items() if value is not None}


def mutants(scenario: dict) -> list[dict]:
    return [step for step in scenario['steps'] if step['action'] == 'spell_mod_mutant']


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SuppressedRollsTest(unittest.TestCase):
    def setUp(self):
        self.runemaster = load_class_file(RUNEMASTER_CLASS_ID)

    def test_each_listed_roll_gets_a_minus_100_percent_chance_modifier_after_the_settle_steps(self):
        base = len(base_steps(self.runemaster))
        for part in (0, 1):
            scenario, [expectation] = proc_scenario(
                self.runemaster, decoder_entry(suppressed_rolls=[FIRE_ENGRAVING, ICE_ENGRAVING]), part)
            with self.subTest(part=part):
                self.assertEqual(scenario['steps'][base:base + 2],
                                 [{'action': 'spell_mod_mutant', 'actor': CASTER, 'spell': spell,
                                   'op': FORCED_CHANCE_OP, 'percent': -100}
                                  for spell in (FIRE_ENGRAVING, ICE_ENGRAVING)])
                self.assertEqual(len(mutants(scenario)), 2)
                self.assertIn('own roll of 653211, 653266 is stopped (suppressed_rolls', expectation.rule)
                self.assertIn('so only the rolled aura 706523 can produce the event', scenario['contract'])

    def test_the_mutants_are_removed_and_read_gone_at_the_end(self):
        scenario, _ = proc_scenario(self.runemaster, decoder_entry(suppressed_rolls=[FIRE_ENGRAVING]))
        self.assertEqual(scenario['steps'][-2:], [
            {'action': 'set_aura', 'actor': CASTER, 'spell': FORCED_CHANCE_OWNER_AURA, 'stacks': 0},
            {'action': 'assert', 'label': f'{DECODER} SETUP: suppressed rolls released', 'actor': CASTER,
             'metric': 'spell_mod_mutants', 'equals': 0}])

    def test_the_fixtures_are_the_only_change_to_the_scenario(self):
        plain, [plain_expectation] = proc_scenario(self.runemaster, decoder_entry())
        suppressed, [expectation] = proc_scenario(self.runemaster, decoder_entry(suppressed_rolls=[FIRE_ENGRAVING]))
        self.assertEqual(mutants(plain), [])
        self.assertEqual(plain['steps'], [step for step in suppressed['steps']
                                          if step not in mutants(suppressed)][:len(plain['steps'])])
        self.assertEqual(len(suppressed['steps']), len(plain['steps']) + 3)
        self.assertEqual(plain_expectation.model, expectation.model)
        self.assertNotIn('suppressed_rolls', plain_expectation.rule)

    def test_the_key_is_refused_unless_it_lists_other_spells_once_around_a_cast_trigger(self):
        for raw in ([], [DECODER], [FIRE_ENGRAVING, FIRE_ENGRAVING], [True], ['653211'], FIRE_ENGRAVING, [0]):
            with self.subTest(raw=raw), self.assertRaisesRegex(ValueError, 'suppressed_rolls'):
                proc_scenario(self.runemaster, decoder_entry(suppressed_rolls=raw))
        with self.assertRaisesRegex(ValueError, 'suppressed_rolls'):
            suppressed_rolls(decoder_entry(suppressed_rolls=[FIRE_ENGRAVING], trigger={'action': 'attack', 'spell': 0}))
        with self.assertRaisesRegex(ValueError, 'suppressed_rolls'):
            suppressed_rolls(decoder_entry(suppressed_rolls=[FIRE_ENGRAVING], volley_icd={'strikes': 1}))


if __name__ == '__main__':
    unittest.main()
