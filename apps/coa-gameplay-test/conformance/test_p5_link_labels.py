import unittest

from behaviours import behaviour_scenario
from passives import BEHAVIOUR_LABELS, behaviour_label
from profile import DBC_DIR, load_fixture_class_file
from test_crit_rate_refresh import ENTRY as CRIT_RATE_ENTRY

NECROMANCER = 23
FOUL_INVOCATION = 804371
TEMPLAR = 19
ARGENT_BLADE_CAST = 804929
ARGENT_BLADE_HEAL = 807414


def necromancer_stat_gain() -> dict:
    return next(entry for entry in load_fixture_class_file(NECROMANCER)['behaviours']
                if entry['kind'] == 'stat_gain' and entry['spell'] == FOUL_INVOCATION)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class P5LinkLabelTests(unittest.TestCase):
    def labels(self, entry: dict, class_id: int = NECROMANCER) -> list[str]:
        _, expectations = behaviour_scenario(load_fixture_class_file(class_id), entry)
        return [expectation.label for expectation in expectations]

    def test_a_crit_rate_link_names_the_label_its_scenario_writes(self):
        unsuffixed = {key: value for key, value in CRIT_RATE_ENTRY.items() if key != 'label_suffix'}
        for entry in (CRIT_RATE_ENTRY, unsuffixed):
            with self.subTest(suffix=entry.get('label_suffix')):
                self.assertEqual(behaviour_label(entry), self.labels(entry))
        self.assertEqual(BEHAVIOUR_LABELS['crit_rate'](CRIT_RATE_ENTRY),
                         [f'{CRIT_RATE_ENTRY["spell"]} behaviour_crit_rate skirmish_crit'])

    def test_a_stat_gain_link_names_the_label_its_scenario_writes(self):
        entry = necromancer_stat_gain()
        self.assertEqual(entry['label_suffix'], 'stamina')
        for seeded in (entry, {key: value for key, value in entry.items() if key != 'label_suffix'}):
            with self.subTest(suffix=seeded.get('label_suffix')):
                self.assertEqual(behaviour_label(seeded), self.labels(seeded))
        self.assertEqual(BEHAVIOUR_LABELS['stat_gain'](entry), [f'{FOUL_INVOCATION} behaviour_metric_delta stamina'])

    def test_a_cast_leech_ratio_link_names_the_label_its_scenario_writes(self):
        entries = [entry for entry in load_fixture_class_file(TEMPLAR)['behaviours']
                   if entry['kind'] == 'cast_leech_ratio']
        self.assertTrue(any(entry.get('label_suffix') for entry in entries))
        self.assertTrue(any(not entry.get('label_suffix') for entry in entries))
        for entry in entries:
            with self.subTest(spell=entry['spell'], suffix=entry.get('label_suffix')):
                self.assertEqual(behaviour_label(entry), self.labels(entry, TEMPLAR))
        argent_blade = next(entry for entry in entries if entry['spell'] == ARGENT_BLADE_CAST)
        self.assertEqual(BEHAVIOUR_LABELS['cast_leech_ratio'](argent_blade),
                         [f'{ARGENT_BLADE_CAST} {ARGENT_BLADE_HEAL} behaviour_ratio'])

    def test_a_group_stack_cap_link_names_the_label_its_scenario_writes(self):
        entries = [entry for entry in load_fixture_class_file(TEMPLAR)['behaviours']
                   if entry['kind'] == 'group_stack_cap']
        self.assertTrue(entries)
        for entry in entries:
            with self.subTest(spell=entry['spell']):
                self.assertEqual(behaviour_label(entry), self.labels(entry, TEMPLAR))
        self.assertEqual(BEHAVIOUR_LABELS['group_stack_cap']({'spell': 560539, 'kind': 'group_stack_cap'}),
                         ['560539 behaviour_group_stack_cap'])

    def test_a_kind_without_a_format_is_still_refused(self):
        with self.assertRaisesRegex(ValueError, "behaviour kind 'seeded_kind' has no known label format"):
            behaviour_label({'spell': 1, 'kind': 'seeded_kind'})


if __name__ == '__main__':
    unittest.main()
