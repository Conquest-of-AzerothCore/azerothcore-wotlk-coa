import unittest

from procs import RESTORE_CHARGES, proc_scenario, restores_charges
from profile import DBC_DIR, load_class_file

RUNEMASTER_CLASS_ID = 32
SPELLFIRE_RUNES = 801511
SPELLFIRE_READY = 801512
RUNEBLADE = 573447


def spellfire_entry(**changes) -> dict:
    entry = {'aura': SPELLFIRE_RUNES, 'name': 'Spellfire Runes', 'tooltip': 'seeded', 'chance_token': '$802661h',
             'band': True, 'baseline': True, 'trial_casts': True, 'trigger': {'action': 'cast', 'spell': RUNEBLADE},
             'trigger_text': 'Your Runeblade', 'event_metric': 'aura_stacks', 'stack_aura': SPELLFIRE_READY,
             'stack_set': 0, 'stack_per_cast': 0, 'events_per_proc': 1, 'proc_spell': SPELLFIRE_READY,
             'attempt_auras': [{'spell': SPELLFIRE_READY, 'stacks': 0, 'source': 'seeded'}],
             'base_mana_per_attempt': True, 'proc_spell_source': 'seeded', 'handler': 'seeded', 'spell_proc': {},
             'internal_cooldown_ms': 0, **changes}
    return {key: value for key, value in entry.items() if value is not None}


def restore_before_every_cast(steps: list[dict]) -> bool:
    casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == RUNEBLADE]
    restores = [index for index, step in enumerate(steps)
                if step['action'] == 'restore_charges' and step['spell'] == RUNEBLADE]
    return len(casts) == len(restores) and all(
        restore < cast and not any(steps[between]['action'] == 'cast' for between in range(restore + 1, cast))
        for restore, cast in zip(restores, casts))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ProcRestoreChargesTest(unittest.TestCase):
    def setUp(self):
        self.runemaster = load_class_file(RUNEMASTER_CLASS_ID)

    def test_the_charges_are_restored_before_every_baseline_and_trial_cast(self):
        for part in (0, 1):
            scenario, [expectation] = proc_scenario(self.runemaster, spellfire_entry(restore_charges=True), part)
            with self.subTest(part=part):
                self.assertTrue(restore_before_every_cast(scenario['steps']))
                self.assertIn('its native charges are restored (restore_charges)', expectation.rule)

    def test_the_restore_is_the_only_change_to_the_scenario(self):
        plain, [plain_expectation] = proc_scenario(self.runemaster, spellfire_entry())
        restored, [expectation] = proc_scenario(self.runemaster, spellfire_entry(restore_charges=False))
        self.assertEqual(plain, restored)
        self.assertEqual(plain_expectation, expectation)
        restored, _ = proc_scenario(self.runemaster, spellfire_entry(restore_charges=True))
        self.assertFalse(any(step['action'] == 'restore_charges' for step in plain['steps']))
        self.assertEqual([step for step in restored['steps'] if step['action'] != 'restore_charges'], plain['steps'])

    def test_the_key_is_refused_unless_a_boolean_on_a_cast_trigger_without_counted_charges(self):
        for changes in ({RESTORE_CHARGES: 1}, {RESTORE_CHARGES: 'true'},
                        {RESTORE_CHARGES: True, 'trigger': {'action': 'attack', 'spell': 0}},
                        {RESTORE_CHARGES: True, 'event_metric': 'spell_charges', 'proc_spell': RUNEBLADE,
                         'stack_aura': None, 'stack_set': None, 'stack_per_cast': None, 'trial_casts': None}):
            with self.subTest(changes=changes), self.assertRaisesRegex(ValueError, RESTORE_CHARGES):
                restores_charges(spellfire_entry(**changes))
        with self.assertRaisesRegex(ValueError, RESTORE_CHARGES):
            proc_scenario(self.runemaster, spellfire_entry(restore_charges=1))


if __name__ == '__main__':
    unittest.main()
