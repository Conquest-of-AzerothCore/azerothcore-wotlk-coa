import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import CASTER, DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

SHROOMS, PULSE, FROG_BONES, BOOMS, BREWER = 801660, 802703, 801663, 705859, 92085
SPLASH, BREW, ECHO = 567736, 501205, 899906

BOOMS_ENTRY = {
    'spell': BOOMS, 'kind': 'heal_sum', 'variant': 'booms_targets', 'name': 'Jungle Booms',
    'quote': 'but heals $s2 less targets.', 'gate_spell': BOOMS, 'learn': [BREWER],
    'allies': [{'id': f'a{index}', 'dx': 3 * index, 'dy': 0} for index in range(1, 8)],
    'casts': [{'spell': FROG_BONES, 'target': CASTER, 'watch_ms': 1600, 'poll_ms': 400},
              {'spell': SHROOMS, 'target': CASTER, 'watch_ms': 6500, 'poll_ms': 500}],
    'checks': [{'name': 'booms_targets', 'judge': 'cap', 'spell': PULSE, 'expected': 5, 'control_expected': 8,
                'witness': 'control'}]}

SPLASH_ENTRY = {
    'spell': SPLASH, 'kind': 'heal_sum', 'variant': 'splash_cap', 'name': 'Splash Potion',
    'quote': 'healing up to $i allies', 'learn': [BREWER],
    'creatures': [{'id': f'c{index}', 'entry': 631, 'distance': index + 1} for index in range(1, 9)],
    'casts': [{'spell': FROG_BONES, 'target': CASTER, 'watch_ms': 1600, 'poll_ms': 400}] +
             [{'spell': SPLASH, 'target': CASTER, 'watch_ms': 1600, 'poll_ms': 400}] * 2,
    'checks': [{'name': 'splash_cap', 'judge': 'cap', 'spell': SPLASH, 'expected': 16, 'witness': 'treatment'}]}

ECHO_ENTRY = {
    'spell': BREW, 'kind': 'heal_sum', 'variant': 'echo_half', 'name': "Loa's Brew echo",
    'quote': "Healing a different target with Loa's Brew also heals your previous Loa's Brew target",
    'allies': [{'id': 'first', 'dx': 10, 'dy': 0, 'health': 2000, 'maximum': 20000},
               {'id': 'second', 'dx': 15, 'dy': 0, 'health': 2000, 'maximum': 20000}],
    'casts': [{'spell': BREW, 'target': 'first', 'watch_ms': 4000, 'poll_ms': 500},
              {'spell': BREW, 'target': 'second', 'watch_ms': 4000, 'poll_ms': 500}],
    'checks': [{'name': 'echo_half', 'judge': 'pair', 'spell': ECHO, 'on': 'first', 'source': BREW,
                'source_on': 'second', 'expected': 0.5, 'band': [-0.5, 0.0], 'band_reason': 'uint32 halving'}]}


def scenario_of(entry: dict):
    return behaviour_scenario(load_class_file(13), entry)


def values_of(expectation, heals: dict) -> dict:
    values = {}
    for phase, units in expectation.model['reads'].items():
        for unit, spells in units.items():
            for spell, fields in spells.items():
                read = heals.get(phase, {}).get(unit, {}).get(int(spell), (0, 0, 0))
                for (field, (start, end)), value in zip(fields.items(), read):
                    values[start] = 100.0
                    values[end] = 100.0 + value
    return values


def judged(expectation, heals: dict):
    return judge_behaviour(base_verdict(expectation), FakeRun(values_of(expectation, heals)), expectation)


def counts(phase_counts: dict, spell: int) -> dict:
    return {phase: {unit: {spell: (count, count * 90, count * 90)} for unit, count in units.items()}
            for phase, units in phase_counts.items()}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class HealSumTests(unittest.TestCase):
    def test_scenarios_are_valid_and_read_every_unit(self):
        for entry in (BOOMS_ENTRY, SPLASH_ENTRY, ECHO_ENTRY):
            with self.subTest(entry=entry['variant']):
                scenario, [expectation] = scenario_of(entry)
                run.validate(scenario)
                self.assertEqual(expectation.label, f'{entry["spell"]} behaviour_metric_delta {entry["variant"]}')
                self.assertEqual(expectation.model['units'][0], CASTER)
        scenario, [expectation] = scenario_of(SPLASH_ENTRY)
        self.assertEqual([creature['entry'] for creature in scenario['creatures']], [631] * 8)
        self.assertEqual(len(expectation.model['units']), 9)

    def test_more_than_seven_allies_raise_the_scenario_to_schema_two(self):
        party, _ = scenario_of(BOOMS_ENTRY)
        self.assertEqual((party['schema'], len(party['players'])), (1, 8))
        raid_entry = {**SPLASH_ENTRY, 'creatures': [],
                      'allies': [{'id': f'a{index}', 'dx': index, 'dy': 0} for index in range(1, 10)]}
        raid, [expectation] = scenario_of(raid_entry)
        run.validate(raid)
        self.assertEqual((raid['schema'], len(raid['players'])), (2, 10))
        self.assertEqual(len(expectation.model['units']), 10)
        self.assertEqual(sum(step.get('action') == 'group' for step in raid['steps']), 9)

    def test_caster_health_sets_caster_fixture_and_disables_regeneration(self):
        wounded_entry = {**BOOMS_ENTRY, 'caster_health': [500, 50000]}
        scenario, _ = scenario_of(wounded_entry)
        run.validate(scenario)
        self.assertIs(scenario['players'][0]['allow_regeneration'], False)
        self.assertIn({'action': 'set_health', 'actor': CASTER, 'value': 500, 'maximum': 50000}, scenario['steps'])
        with self.assertRaises(ValueError):
            scenario_of({**BOOMS_ENTRY, 'caster_health': [50000, 50000]})

    def test_cap_judges_the_sum_and_the_control(self):
        _, [expectation] = scenario_of(BOOMS_ENTRY)
        units = expectation.model['units']
        control = {unit: 1 for unit in units}
        treatment = {unit: (1 if index < 5 else 0) for index, unit in enumerate(units)}
        self.assertEqual(judged(expectation, counts({'control': control, 'treatment': treatment}, PULSE)).status,
                         'ok')
        self.assertEqual(judged(expectation, counts({'control': control, 'treatment': control}, PULSE)).status,
                         'alert')
        four = {unit: (1 if index < 4 else 0) for index, unit in enumerate(units)}
        self.assertEqual(judged(expectation, counts({'control': control, 'treatment': four}, PULSE)).status,
                         'alert')
        short = {**control, units[-1]: 0}
        self.assertEqual(judged(expectation, counts({'control': short, 'treatment': treatment}, PULSE)).status,
                         'unmeasured')

    def test_cap_without_gate_needs_every_unit_in_the_treatment_window(self):
        _, [expectation] = scenario_of(SPLASH_ENTRY)
        units = expectation.model['units']
        right = {unit: (2 if index < 7 else 1) for index, unit in enumerate(units)}
        self.assertEqual(judged(expectation, counts({'treatment': right}, SPLASH)).status, 'ok')
        uncapped = {unit: 2 for unit in units}
        self.assertEqual(judged(expectation, counts({'treatment': uncapped}, SPLASH)).status, 'alert')
        hidden = {**uncapped, units[-1]: 0}
        self.assertEqual(judged(expectation, counts({'treatment': hidden}, SPLASH)).status, 'unmeasured')

    def test_pair_judges_the_share_of_one_heal(self):
        _, [expectation] = scenario_of(ECHO_ENTRY)

        def heals(echo, brew=(1, 1501, 1501)) -> dict:
            return {'treatment': {'first': {ECHO: (1, echo, echo), BREW: (1, 1400, 1400)}, 'second': {BREW: brew}}}

        self.assertEqual(judged(expectation, heals(750)).status, 'ok')
        self.assertEqual(judged(expectation, heals(0)).status, 'alert')
        self.assertEqual(judged(expectation, heals(1450)).status, 'alert')
        self.assertEqual(judged(expectation, heals(750, (1, 1501, 1200))).status, 'unmeasured')
        self.assertEqual(judged(expectation, heals(750, (0, 0, 0))).status, 'unmeasured')

    def test_refused_inputs(self):
        bad = [
            {**BOOMS_ENTRY, 'allies': []},
            {**BOOMS_ENTRY, 'allies': [{'id': CASTER, 'dx': 1, 'dy': 0}]},
            {**BOOMS_ENTRY, 'allies': [{'id': f'a{index}', 'dx': 1, 'dy': 0} for index in range(1, 26)]},
            {**BOOMS_ENTRY, 'checks': [{**BOOMS_ENTRY['checks'][0], 'control_expected': None}]},
            {**SPLASH_ENTRY, 'checks': [{**SPLASH_ENTRY['checks'][0], 'witness': 'control'}]},
            {**SPLASH_ENTRY, 'creatures': [{'id': 'c1', 'entry': 631, 'distance': 40}]},
            {**ECHO_ENTRY, 'checks': [{**ECHO_ENTRY['checks'][0], 'band_reason': ''}]},
            {**ECHO_ENTRY, 'checks': [{**ECHO_ENTRY['checks'][0], 'on': 'nobody'}]},
            {**ECHO_ENTRY, 'casts': [{'spell': BREW, 'target': 'nobody', 'watch_ms': 4000}]},
            {**SPLASH_ENTRY, 'checks': [{**SPLASH_ENTRY['checks'][0], 'at_least': 14}]},
            {**SPLASH_ENTRY, 'checks': [{**SPLASH_ENTRY['checks'][0], 'at_least': 18, 'at_most': 20}]},
            {**ECHO_ENTRY, 'checks': [{**ECHO_ENTRY['checks'][0], 'at_least': 0, 'at_most': 1}]}]
        for entry in bad:
            with self.subTest(entry=entry), self.assertRaises(ValueError):
                scenario_of(entry)

    def test_cap_range_accepts_bounds_and_rejects_outside_range(self):
        ranged = {**SPLASH_ENTRY, 'checks': [{**SPLASH_ENTRY['checks'][0],
                                              'expected': 18, 'at_least': 16, 'at_most': 20}]}
        _, [expectation] = scenario_of(ranged)
        units = expectation.model['units']
        within = {unit: 2 for unit in units}
        low_edge = {unit: (2 if index < 7 else 1) for index, unit in enumerate(units)}
        too_low = {unit: (2 if index < 6 else 1) for index, unit in enumerate(units)}
        too_high = {unit: (3 if index < 3 else 2) for index, unit in enumerate(units)}
        self.assertEqual(judged(expectation, counts({'treatment': within}, SPLASH)).status, 'ok')
        self.assertEqual(judged(expectation, counts({'treatment': low_edge}, SPLASH)).status, 'ok')
        self.assertEqual(judged(expectation, counts({'treatment': too_low}, SPLASH)).status, 'alert')
        self.assertEqual(judged(expectation, counts({'treatment': too_high}, SPLASH)).status, 'alert')


GODDESS, GODDESS_HEAL, MOONFLOW, STARS, LUNAR_PHASE, LUNAR_ECLIPSE, NAARU = (802203, 801401, 575038, 804378, 802985,
                                                                         800386, 41394)
GODDESS_ENTRY = {
    'spell': GODDESS, 'kind': 'heal_sum', 'variant': 'goddess_cap', 'name': 'Aspect of the Goddess',
    'quote': 'consuming Scattered Stars now heals up to', 'dummy': 10,
    'allies': [{'id': f'a{index}', 'dx': 10, 'dy': offset, **({'joins': 'treatment'} if index < 5 else {})}
               for index, offset in zip(range(1, 7), (2, -2, 4, -4, 6, -6))],
    'phase_auras': [[STARS, 1, 'dummy'], [LUNAR_PHASE, 4, CASTER]],
    'setup_casts': [{'spell': NAARU, 'target': 'dummy', 'watch_ms': 1500, 'poll_ms': 500},
                    {'spell': GODDESS, 'target': CASTER, 'watch_ms': 1500, 'poll_ms': 500},
                    {'spell': LUNAR_ECLIPSE, 'target': CASTER, 'watch_ms': 1500, 'poll_ms': 500}],
    'casts': [{'spell': MOONFLOW, 'target': CASTER, 'watch_ms': 5000, 'poll_ms': 500}],
    'checks': [{'name': 'goddess_cap', 'judge': 'cap', 'spell': GODDESS_HEAL, 'expected': 5, 'control_expected': 3,
                'witness': 'either'}]}


def starcaller_scenario(entry: dict):
    return behaviour_scenario(load_class_file(26), entry)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class HealSumPreparedTests(unittest.TestCase):
    def test_joiners_group_before_the_treatment_and_each_phase_is_prepared_before_its_reads(self):
        scenario, [expectation] = starcaller_scenario(GODDESS_ENTRY)
        steps = run.validate(scenario, run.SIMULATED_CLOCK)['steps']
        groups = [index for index, step in enumerate(steps) if step['action'] == 'group']
        self.assertEqual([steps[index]['target'] for index in groups], ['a5', 'a6', 'a1', 'a2', 'a3', 'a4'])
        starts = [index for index, step in enumerate(steps)
                  if step.get('label', '').endswith(' start caster 801401 count')]
        ends = [index for index, step in enumerate(steps)
                if step.get('label', '').endswith(' end caster 801401 count')]
        self.assertEqual(len(starts), 2)
        self.assertTrue(ends[0] < groups[2] and groups[-1] < starts[1])
        for start, previous in zip(starts, (0, ends[0])):
            window = steps[previous:start]
            casts = [step['spell'] for step in window if step['action'] == 'cast']
            self.assertEqual(casts, [NAARU, GODDESS, LUNAR_ECLIPSE])
            self.assertIn({'action': 'set_aura', 'actor': CASTER, 'spell': STARS, 'stacks': 1, 'target': 'dummy',
                           'caster': CASTER}, window)
        self.assertEqual([creature['id'] for creature in scenario['creatures']], ['dummy'])
        self.assertIn({'action': 'select', 'actor': CASTER, 'target': 'dummy'}, steps)
        self.assertEqual(expectation.model['phases'], ['control', 'treatment'])
        self.assertNotIn('dummy', expectation.model['units'])
        self.assertIn("['a1', 'a2', 'a3', 'a4'] stay out of the group in the control phase", scenario['contract'])

    def test_seeded_the_witness_spans_both_windows_and_a_sixth_heal_alerts(self):
        _, [expectation] = starcaller_scenario(GODDESS_ENTRY)
        control = {CASTER: 1, 'a5': 1, 'a6': 1}
        treatment = {'a1': 1, 'a2': 1, 'a3': 1, 'a4': 1, 'a5': 1}
        self.assertEqual(judged(expectation, counts({'control': control, 'treatment': treatment},
                                                    GODDESS_HEAL)).status, 'ok')
        uncapped = {**treatment, 'a6': 1}
        self.assertEqual(judged(expectation, counts({'control': control, 'treatment': uncapped},
                                                    GODDESS_HEAL)).status, 'alert')
        unreached = {CASTER: 1, 'a5': 1}
        self.assertEqual(judged(expectation, counts({'control': unreached, 'treatment': treatment},
                                                    GODDESS_HEAL)).status, 'unmeasured')

    def test_mutant_without_the_new_keys_the_entry_is_one_ungated_phase(self):
        plain = {key: value for key, value in GODDESS_ENTRY.items()
                 if key not in ('dummy', 'phase_auras', 'setup_casts')}
        plain = {**plain, 'allies': [{key: value for key, value in ally.items() if key != 'joins'}
                                     for ally in GODDESS_ENTRY['allies']],
                 'checks': [{**GODDESS_ENTRY['checks'][0], 'control_expected': None, 'witness': 'treatment'}]}
        scenario, [expectation] = starcaller_scenario(plain)
        self.assertEqual(expectation.model['phases'], ['treatment'])
        self.assertNotIn('creatures', scenario)
        self.assertIn('One treatment phase, no gate.', scenario['contract'])

    def test_refused_prepared_inputs(self):
        check = GODDESS_ENTRY['checks'][0]
        bad = {
            'joins another phase': {'allies': [{'id': 'a1', 'dx': 10, 'dy': 2, 'joins': 'control'}]},
            'joins ungrouped': {'allies': [{'id': 'a1', 'dx': 10, 'dy': 2, 'joins': 'treatment', 'grouped': False}]},
            'dummy too far': {'dummy': 50},
            'aura on nobody': {'phase_auras': [[STARS, 1, 'nobody']]},
            'aura of no stack': {'phase_auras': [[STARS, 0, 'dummy']]},
            'malformed aura': {'phase_auras': [[STARS, 1]]},
            'setup probes': {'setup_casts': [{'spell': NAARU, 'target': 'dummy', 'watch_ms': 1500, 'probes': [500]}]},
            'cast at an absent dummy': {'dummy': None},
            'either without a control': {'allies': [{'id': 'a1', 'dx': 10, 'dy': 2}],
                                         'checks': [{**check, 'control_expected': None}]},
            'control total missing': {'checks': [{**check, 'control_expected': None}]},
        }
        for why, changes in bad.items():
            entry = {key: value for key, value in {**GODDESS_ENTRY, **changes}.items() if value is not None}
            with self.subTest(why), self.assertRaises(ValueError):
                starcaller_scenario(entry)


if __name__ == '__main__':
    unittest.main()
