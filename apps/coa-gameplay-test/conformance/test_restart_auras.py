import json
from pathlib import Path
import shutil
import sys
import tempfile
import unittest

from classes import dataset
from conformance import ManifestWriter, add_behaviour, restarted_auras
from profile import DBC_DIR, load_class_file
from tooltip import Records

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run

COSMIC_WRATH = 504631
SCATTERED_STAR = 804378
CRIT_TAKEN_FIXTURE = 33143
RESIST_FIXTURE = 823764
SHORT_ROLL_MS = 1500
WRATH_ENTRY = {'spell': 504628, 'kind': 'hit_ratio', 'name': 'Cosmic Duality (Cosmic Wrath)',
               'variant': 'wrath_damage', 'label_suffix': 'wrath_damage',
               'quote': 'Effective healing grants you Cosmic Wrath, increasing the damage of your next ability within '
                        '$504631d by $504631s1%.',
               'observe_spell': 801132, 'cast_power': 2000, 'weapon_set': 'Sentinel', 'void_on_cast_failure': True,
               'critical': False, 'trials': 20, 'control': {'auras': [[RESIST_FIXTURE, 1]]},
               'treatment': {'learn': [], 'auras': [[RESIST_FIXTURE, 1], [COSMIC_WRATH, 1]]}, 'expected': 1.05,
               'fixture': {'spell_power': 20000, 'attack_power': 20000}, 'target_auras': [[SCATTERED_STAR, 1]],
               'dummy_distance': 20, 'cast_wait_ms': 3500}
ARMAMENTS_ENTRY = {'kind': 'taken_hit', 'spell': 680789, 'name': 'Nightborne Armaments (below 35% health)',
                   'variant': 'below_35', 'label_suffix': 'below_35',
                   'quote': 'your damage taken is reduced by $680790s1%.',
                   'judge': 'damage_ratio', 'expected': 0.9, 'strike_spell': 41394, 'caster_health_pct': 20,
                   'caster_max_health': 100000, 'trials': 10, 'strikes': 1, 'settle_ms': 1200,
                   'striker_spell_hit': True, 'caster_health_from_pct': 60,
                   'arms': [{'name': 'control', 'unlearn': [680789], 'auras': [[CRIT_TAKEN_FIXTURE, 1]],
                             'checks': [{'metric': 'aura', 'spell': 680789, 'equals': 0}]},
                            {'name': 'treatment', 'learn': [680789], 'auras': [[CRIT_TAKEN_FIXTURE, 1]],
                             'checks': [{'metric': 'aura', 'spell': 680789, 'equals': 1}]}]}
VIGILANCE_ENTRY = {'kind': 'pushback_reduction', 'spell': 680801, 'name': "Tyrande's Vigilance (Starfire Shot)",
                   'variant': 'pushback_starfire', 'label_suffix': 'pushback_starfire',
                   'quote': 'Reduces the pushback suffered from damaging attacks while casting '
                            'ranged abilities by $s2%.', 'cast_spell': 804469, 'cast_power': 0,
                   'reducer_spell': 680801, 'reducer_learn': True, 'reducer_wait_ms': 500, 'strike_spell': 41394,
                   'strike_at_ms': 1000, 'windows': [[3440, 3480], [3930, 3970], [2940, 2980], [3040, 3100]],
                   'expected_pct': 75, 'repeats': 10, 'dummy_distance': 20, 'target_auras': [[SCATTERED_STAR, 1]]}
CASES = ((WRATH_ENTRY, COSMIC_WRATH), (ARMAMENTS_ENTRY, CRIT_TAKEN_FIXTURE), (VIGILANCE_ENTRY, SCATTERED_STAR))


def aura_timeline(steps: list[dict], aura: int, duration_ms: float) -> tuple[int, int]:
    now, expires, lapses, exposed = 0, None, 0, 0
    for step in steps:
        if step['action'] == 'wait':
            now += step['ms']
        if step['action'] != 'set_aura' or step['spell'] != aura:
            continue
        if step['stacks'] == 0:
            expires = None
            continue
        if expires is not None and now >= expires:
            lapses += 1
        if expires is None or now >= expires:
            expires = now + duration_ms
        if expires - now < SHORT_ROLL_MS:
            exposed += 1
    return lapses, exposed


def written(entry: dict) -> dict:
    out = Path(tempfile.mkdtemp(prefix='conformance-restart-auras-'))
    try:
        (out / 'scenarios').mkdir()
        writer = ManifestWriter(load_class_file(26), out)
        add_behaviour(writer, entry)
        return json.loads((out / writer.entries[0]['file']).read_text(encoding='utf-8'))
    finally:
        shutil.rmtree(out)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class RestartAurasTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.records = Records(dataset(DBC_DIR))

    def test_without_the_field_a_short_fixture_aura_lapses_and_with_it_none_does(self):
        for entry, aura in CASES:
            with self.subTest(kind=entry['kind'], aura=aura):
                duration = self.records.duration_ms(aura)
                plain = written(entry)
                restarted = written({**entry, 'restart_auras': [aura]})
                run.validate(restarted, run.SIMULATED_CLOCK)
                self.assertGreater(aura_timeline(plain['steps'], aura, duration)[1], 0)
                self.assertEqual(aura_timeline(restarted['steps'], aura, duration), (0, 0))

    def test_every_set_of_the_named_aura_follows_its_removal_on_the_same_recipient(self):
        for entry, aura in CASES:
            with self.subTest(kind=entry['kind'], aura=aura):
                plain = written(entry)['steps']
                steps = written({**entry, 'restart_auras': [aura]})['steps']
                sets = [index for index, step in enumerate(steps)
                        if step['action'] == 'set_aura' and step['spell'] == aura and step['stacks'] > 0]
                self.assertTrue(sets)
                for index in sets:
                    removal, setting = steps[index - 1], steps[index]
                    self.assertEqual(removal['stacks'], 0)
                    self.assertEqual({key: value for key, value in removal.items() if key != 'stacks'},
                                     {key: value for key, value in setting.items()
                                      if key in ('action', 'actor', 'spell', 'pet', 'owned_entry', 'target',
                                                 'caster')})
                self.assertEqual([step for step in steps if not (step['action'] == 'set_aura'
                                                                 and step['spell'] == aura)],
                                 [step for step in plain if not (step['action'] == 'set_aura'
                                                                 and step['spell'] == aura)])

    def test_the_contract_names_the_restarted_auras_and_no_field_leaves_the_scenario_unchanged(self):
        restarted = written({**WRATH_ENTRY, 'restart_auras': [COSMIC_WRATH]})
        self.assertIn(f'aura {COSMIC_WRATH} removes that aura first (restart_auras)', restarted['contract'])
        plain = written(WRATH_ENTRY)
        self.assertNotIn('restart_auras', plain['contract'])
        self.assertIs(restarted_auras(plain, WRATH_ENTRY), plain)

    def test_an_existing_removal_right_before_the_set_is_not_doubled(self):
        arms = [{**arm, 'refresh': True} for arm in ARMAMENTS_ENTRY['arms']]
        refreshed = written({**ARMAMENTS_ENTRY, 'arms': arms})['steps']
        steps = written({**ARMAMENTS_ENTRY, 'arms': arms, 'restart_auras': [CRIT_TAKEN_FIXTURE]})['steps']
        removal = {'action': 'set_aura', 'actor': 'caster', 'spell': CRIT_TAKEN_FIXTURE, 'stacks': 0}
        self.assertFalse([index for index in range(1, len(steps)) if steps[index - 1] == steps[index] == removal])
        self.assertEqual(len(steps) - len(refreshed), len(ARMAMENTS_ENTRY['arms']))
        self.assertEqual([step for step in steps if step != removal], [step for step in refreshed if step != removal])

    def test_a_wrong_value_or_an_aura_without_a_fixture_step_is_refused(self):
        for value in (True, [], [COSMIC_WRATH, COSMIC_WRATH], ['504631'], [0], [COSMIC_WRATH, 12345]):
            with self.subTest(value=value), self.assertRaises(ValueError):
                written({**WRATH_ENTRY, 'restart_auras': value})


if __name__ == '__main__':
    unittest.main()
