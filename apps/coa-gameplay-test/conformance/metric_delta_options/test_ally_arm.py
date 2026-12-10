from dataclasses import replace
import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from coverage import EVENT, READBACK, STATE, UNPROVEN, metric_evidence
from metric_delta_options.ally_arm import parse
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun, base_verdict
from test_coverage import BUILD, claim, evidence_of

SPELL = 527023
ALLY_SPELL = 572769
ALLY_SPELL_POWER = 3
ALLY_SPELL_COST = 20
ALLY_SPELL_CASTER_AURA = 681170
SLOW_SPELL = 500688
HEALTH_ARM = {'actors': ['ally'], 'metric': 'health', 'before_expected': 5000, 'expected': 5000, 'tolerance': 0,
              'source': 'the ally fixture health, no heal in the scenario'}
AURA_ARM = {'actors': ['ally', 'ally2'], 'metric': 'aura', 'fields': {'spell': SPELL}, 'before_expected': 0,
            'expected': 0, 'tolerance': 0, 'source': 'Divine Charge is a self aura, so no ally holds it'}
TWICE = {'spell': ALLY_SPELL, 'spell_go_per_cast': 2, 'source': 'a seeded script line that recasts it on the caster'}
COPY_ARM = {'actors': ['ally'], 'metric': 'health', 'before_expected': 5000, 'expected': 5750, 'tolerance': 1000,
            'source': 'a seeded copy heal'}
PRIMARY_ARM = {'actors': ['ally2'], 'metric': 'health', 'before_expected': 5000, 'expected': 6000, 'tolerance': 1000,
               'source': 'a seeded primary heal'}
REACH = 'a seeded Allies() filter by IsInRaidWith'
TEN_CAP_ARM = {'metric': 'aura', 'fields': {'spell': SPELL}, 'before_expected': 0, 'expected': 10, 'tolerance': 0,
               'source': 'a seeded raid aura capped at ten recipients', 'reach_source': REACH}
RATIO = {'numerator': 0, 'denominator': 1, 'expected': 0.75, 'tolerance': 0.01, 'source': 'a seeded 75% copy'}
ENERGIZE_ARM = {'actors': ['caster'], 'metric': 'spell_energize_total', 'count_metric': 'spell_energize_count',
                'fields': {'spell': SPELL}, 'source': 'a seeded 5% mana return per strike'}
DAMAGE_ARM = {'actors': ['caster'], 'metric': 'spell_damage_total', 'count_metric': 'spell_damage_count',
              'fields': {'spell': SPELL}, 'source': 'a seeded strike'}
COUNT_ARM = {'actors': ['caster'], 'metric': 'spell_energize_count', 'fields': {'spell': SPELL}, 'before_expected': 0,
             'expected': 4, 'tolerance': 0, 'source': 'a seeded four strikes'}
FLOOR_RATIO = {'numerator': 0, 'denominator': 1, 'expected': 0.05, 'tolerance': 0.001, 'floor_count': 2,
               'source': 'a seeded floor(5% of each strike)'}
REACH_ARM = {'actors': ['ally'], 'metric': 'combat_reach', 'before_expected': 1.5, 'expected': 1.5, 'tolerance': 0.01,
             'source': 'a seeded player combat reach', 'precondition': True}


def templar():
    return load_fixture_class_file(19)


def steed_entry(**changes) -> dict:
    entry = next(entry for entry in templar()['behaviours']
                 if entry.get('spell') == SPELL and entry.get('variant') == 'steed_speed')
    return {**entry, **changes}


def parry_entry() -> dict:
    return next(entry for entry in templar()['behaviours'] if entry.get('spell') == 804912
                and entry.get('attack_swings'))


def ally_entry(**option) -> dict:
    return steed_entry(ally_arm={'allies': 2, 'arms': [HEALTH_ARM, AURA_ARM], **option})


POWER_ARM = {'actors': ['ally'], 'metric': 'power', 'fields': {'power': 1}, 'before_expected': 500,
             'expected': 510, 'tolerance': 0, 'source': 'a seeded 2% of the 500 missing rage of 1000'}


def power_entry(**option) -> dict:
    return steed_entry(ally_arm={'allies': 1, 'ally_power': [[1, 500]], 'arms': [POWER_ARM], **option})


def ratio_entry(**ratio) -> dict:
    return steed_entry(ally_arm={'allies': 2, 'arms': [COPY_ARM, PRIMARY_ARM], 'ratios': [{**RATIO, **ratio}]})


STRIKE_ARM = {'actors': ['caster'], 'metric': 'spell_damage_total', 'count_metric': 'spell_damage_count',
              'fields': {'spell': ALLY_SPELL}, 'source': 'a seeded second strike'}
SUMMED_RATIO = {'numerator': 0, 'denominator': [1, 2], 'expected': 0.05, 'tolerance': 0.001, 'floor_count': 0,
                'source': 'a seeded floor(5% of each of two strikes)'}


def summed_ratio_entry(**ratio) -> dict:
    return steed_entry(ally_arm={'allies': 0, 'arms': [ENERGIZE_ARM, DAMAGE_ARM, STRIKE_ARM],
                                 'ratios': [{**SUMMED_RATIO, **ratio}]})


def caster_ratio_entry(**ratio) -> dict:
    return steed_entry(ally_arm={'allies': 0, 'arms': [ENERGIZE_ARM, DAMAGE_ARM, COUNT_ARM],
                                 'ratios': [{**FLOOR_RATIO, **ratio}]})


def labels_of(scenario: dict) -> list:
    return [step.get('label') for step in scenario['steps']]


def honest(step: dict) -> float:
    return next(step[key] for key in ('equals', 'min', 'max') if key in step)


def ran_report(scenario: dict, actual=honest) -> dict:
    steps = scenario['steps']
    return {'schema': 1, 'run_id': 'r', 'scenario': scenario['name'], 'execution': 'socketless-session-handlers',
            'status': 'passed', 'assertions': sum(step['action'] == 'assert' for step in steps),
            'completed_steps': len(steps),
            'steps': [{'index': index, 'action': step['action'],
                       **({'status': 'passed', 'actual': actual(step)} if step['action'] == 'assert'
                          else {'status': 'completed'})} for index, step in enumerate(steps)]}


def waited(steps: list) -> int:
    return sum(step['ms'] for step in steps if step['action'] == 'wait')


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AllyArmScenarioTests(unittest.TestCase):
    def scenario(self, entry: dict):
        return behaviour_scenario(templar(), entry)

    def test_the_allies_are_grouped_players_and_the_arm_reads_follow_each_main_read(self):
        scenario, [expectation] = self.scenario(ally_entry())
        run.validate(scenario)
        self.assertEqual([player['id'] for player in scenario['players']], ['caster', 'ally', 'ally2'])
        groups = [step['target'] for step in scenario['steps'] if step['action'] == 'group']
        self.assertEqual(groups, ['ally', 'ally2'])
        labels = labels_of(scenario)
        model = expectation.model['ally_arm']
        for moment in ('before', 'after'):
            read = labels.index(expectation.model[f'{moment}_label'])
            arm_labels = [label for arm in model['arms'] for label in arm[moment]]
            self.assertEqual(labels[read + 1:read + 1 + len(arm_labels)], arm_labels)
        reads = [step for step in scenario['steps'] if step.get('label') in model['arms'][1]['after']]
        self.assertEqual([(step['actor'], step['metric'], step['spell']) for step in reads],
                         [('ally', 'aura', SPELL), ('ally2', 'aura', SPELL)])

    def test_without_the_option_the_scenario_is_unchanged(self):
        scenario, [expectation] = self.scenario(steed_entry())
        plain, [plain_expectation] = self.scenario({**steed_entry(), 'ally_arm': None})
        self.assertEqual(scenario, plain)
        self.assertEqual(expectation, plain_expectation)
        self.assertNotIn('ally_arm', expectation.model)
        self.assertEqual([player['id'] for player in scenario['players']], ['caster'])

    def test_an_ally_class_creates_the_allies_of_that_class_and_defaults_off(self):
        scenario, [expectation] = self.scenario(ally_entry(ally_class=15))
        run.validate(scenario)
        self.assertEqual([(player['id'], player['class']) for player in scenario['players']],
                         [('caster', 19), ('ally', 15), ('ally2', 15)])
        self.assertEqual(expectation.model['ally_arm']['ally_class'], 15)
        scenario, [expectation] = self.scenario(ally_entry())
        self.assertEqual({player['class'] for player in scenario['players']}, {19})
        self.assertNotIn('ally_class', expectation.model['ally_arm'])

    def test_an_ally_class_outside_the_coa_classes_or_without_an_ally_is_refused(self):
        for value in (11, 33, True, '15'):
            with self.subTest(value=value), self.assertRaises(ValueError):
                parse({'allies': 1, 'ally_class': value})
        with self.assertRaises(ValueError):
            parse({'allies': 0, 'ally_class': 15, 'arms': [HEALTH_ARM]})

    def test_an_ally_becomes_a_measured_unit_and_a_cast_target(self):
        scenario, [expectation] = self.scenario(steed_entry(measure_actor='ally', ally_arm={'allies': 1}))
        run.validate(scenario)
        before = scenario['steps'][labels_of(scenario).index(expectation.model['before_label'])]
        self.assertEqual(before['actor'], 'ally')
        self.assertEqual(expectation.model['ally_arm'], {'allies': ['ally'], 'arms': []})

    def test_the_timed_control_waits_the_after_wait_before_the_uncast_read(self):
        entry = ally_entry(control_wait=True)
        scenario, [expectation] = self.scenario(entry)
        run.validate(scenario)
        labels = labels_of(scenario)
        timed = labels.index('timed no-cast control')
        self.assertEqual(labels.count('timed no-cast control'), 1)
        self.assertEqual(scenario['steps'][timed]['ms'], entry['wait_ms'])
        self.assertLess(timed, labels.index(expectation.model['before_label']))
        self.assertFalse(any(step['action'] == 'cast' and step['spell'] == SPELL
                             for step in scenario['steps'][:timed]))

    def test_the_ally_casts_and_health_come_in_both_phases_ahead_of_the_trigger(self):
        scenario, [expectation] = self.scenario({**ally_entry(ally_casts=[ALLY_SPELL], ally_health=[5000, 10000]),
                                                 'learn': [ALLY_SPELL]})
        run.validate(scenario)
        steps = scenario['steps']
        ally_casts = [index for index, step in enumerate(steps)
                      if step['action'] == 'cast' and step.get('target') == 'ally']
        healths = [index for index, step in enumerate(steps) if step['action'] == 'set_health'
                   and step['actor'] in ('ally', 'ally2') and (step['value'], step['maximum']) == (5000, 10000)]
        before = labels_of(scenario).index(expectation.model['before_label'])
        trigger = next(index for index, step in enumerate(steps)
                       if step['action'] == 'cast' and step.get('target') == 'caster' and step['spell'] == SPELL)
        self.assertEqual(len(ally_casts), 2)
        self.assertEqual(len(healths), 4)
        self.assertLess(ally_casts[0], before)
        self.assertLess(before, ally_casts[1])
        self.assertLess(ally_casts[1], trigger)
        self.assertLess(max(healths), trigger)

    def test_an_ally_power_is_set_on_every_ally_in_both_phases_after_its_health_ahead_of_the_trigger(self):
        scenario, [expectation] = self.scenario(power_entry(allies=2, ally_health=[3000, 10000],
                                                            ally_power=[[1, 500], [3, 40]]))
        run.validate(scenario)
        steps = scenario['steps']
        powers = [index for index, step in enumerate(steps) if step['action'] == 'set_power'
                  and step['actor'] in ('ally', 'ally2')]
        self.assertEqual([(steps[index]['actor'], steps[index]['power'], steps[index]['value']) for index in powers],
                         [('ally', 1, 500), ('ally2', 1, 500), ('ally', 3, 40), ('ally2', 3, 40)] * 2)
        healths = [index for index, step in enumerate(steps) if step['action'] == 'set_health'
                   and step['actor'] in ('ally', 'ally2')]
        triggers = [index for index, step in enumerate(steps)
                    if step['action'] == 'cast' and step.get('target') == 'caster' and step['spell'] == SPELL]
        before = labels_of(scenario).index(expectation.model['before_label'])
        self.assertLess(max(healths[:2]), min(powers[:4]))
        self.assertLess(max(powers[:4]), before)
        self.assertLess(before, min(powers[4:]))
        self.assertLess(max(powers[4:]), triggers[-1])
        self.assertEqual(expectation.model['ally_arm']['ally_power'], [[1, 500], [3, 40]])
        self.assertIn("sets the allies' power 1 to 500 ahead of the trigger", scenario['contract'])

    def test_without_an_ally_power_no_ally_power_step_or_model_key_is_written(self):
        scenario, [expectation] = self.scenario(ally_entry())
        self.assertFalse(any(step['action'] == 'set_power' and step['actor'] in ('ally', 'ally2')
                             for step in scenario['steps']))
        self.assertNotIn('ally_power', expectation.model['ally_arm'])
        self.assertNotIn("the allies' power", scenario['contract'])

    def test_a_malformed_ally_power_or_one_without_an_ally_is_refused(self):
        for value in ([], [1, 500], [[7, 1]], [[-1, 1]], [[1, -1]], [[1, 500], [1, 400]], [[True, 1]],
                      [[1, 500.0]], [[1]], 'rage'):
            with self.subTest(value=value), self.assertRaises(ValueError):
                parse({'allies': 1, 'ally_power': value})
        with self.assertRaises(ValueError):
            parse({'allies': 0, 'ally_power': [[1, 500]], 'arms': [{**POWER_ARM, 'actors': ['caster']}]})

    def test_a_malformed_option_or_an_arm_without_its_stated_expectation_is_refused(self):
        readback = next(metric for metric, kind in metric_evidence().items() if kind == READBACK)
        options = [True, {}, {'allies': 0}, {'allies': 22}, {'control_wait': False}, {'ally_health': [0, 10]},
                   {'ally_health': [11, 10]}, {'ally_casts': ['x']}, {'surplus': 1}]
        options += [{'arms': [{key: value for key, value in HEALTH_ARM.items() if key != missing}]}
                    for missing in ('actors', 'metric', 'before_expected', 'expected', 'tolerance', 'source')]
        options += [{'arms': [{**HEALTH_ARM, **change}]} for change in (
            {'source': ' '}, {'tolerance': -1}, {'tolerance': float('inf')}, {'expected': float('nan')},
            {'expected': '5000'}, {'actors': []}, {'actors': ['ally', 'ally']},
            {'actors': ['ally3']}, {'actors': ['dummy']}, {'metric': readback}, {'metric': 'no_such_metric'})]
        for option in options:
            with self.subTest(option=option), self.assertRaises(ValueError):
                self.scenario(steed_entry(ally_arm=option))

    def test_a_precondition_arm_is_read_and_carries_its_key_only_when_set(self):
        scenario, [expectation] = self.scenario(steed_entry(ally_arm={'allies': 2, 'arms': [HEALTH_ARM, REACH_ARM]}))
        run.validate(scenario)
        health, reach = expectation.model['ally_arm']['arms']
        self.assertNotIn('precondition', health)
        self.assertIs(reach['precondition'], True)
        reads = [step for step in scenario['steps'] if step.get('label') in reach['after']]
        self.assertEqual([(step['actor'], step['metric']) for step in reads], [('ally', 'combat_reach')])
        self.assertIn('Arm 1 is a precondition: off or unread, it voids the trial', scenario['contract'])
        self.assertNotIn('Arm 0 is a precondition', scenario['contract'])

    def test_combat_reach_is_a_state_row_of_the_option(self):
        self.assertEqual(metric_evidence()['combat_reach'], STATE)

    def test_a_precondition_arm_outside_its_contract_is_refused(self):
        self.assertEqual(metric_evidence()[HEALTH_ARM['metric']], EVENT)
        reach_judged = {key: value for key, value in REACH_ARM.items() if key != 'precondition'}
        options = [{'allies': 2, 'arms': [reach_judged]},
                   {'allies': 2, 'arms': [{**REACH_ARM, 'precondition': False}]},
                   {'allies': 2, 'arms': [{**REACH_ARM, 'precondition': 'yes'}]},
                   {'allies': 2, 'arms': [{**HEALTH_ARM, 'precondition': True}]},
                   {'allies': 2, 'arms': [COPY_ARM, REACH_ARM], 'ratios': [RATIO]}]
        for option in options:
            with self.subTest(option=option), self.assertRaises(ValueError):
                self.scenario(steed_entry(ally_arm=option))

    def test_a_precondition_arm_is_never_ratio_only_and_never_named_by_a_ratio(self):
        reach = {**REACH_ARM, 'actors': ['caster']}
        ratio_only_reach = {key: value for key, value in reach.items()
                            if key not in ('before_expected', 'expected', 'tolerance')}
        ratio_only_reach['count_metric'] = 'spell_go_count'
        with self.assertRaisesRegex(ValueError, 'never ratio-only'):
            self.scenario(steed_entry(ally_arm={'allies': 0, 'arms': [ENERGIZE_ARM, DAMAGE_ARM, ratio_only_reach],
                                                'ratios': [FLOOR_RATIO]}))
        for arms, ratio in (([ENERGIZE_ARM, DAMAGE_ARM, reach], {**SUMMED_RATIO, 'denominator': [1, 2]}),
                            ([ENERGIZE_ARM, DAMAGE_ARM, reach], FLOOR_RATIO)):
            with self.subTest(ratio=ratio), self.assertRaisesRegex(ValueError, 'never a precondition arm'):
                self.scenario(steed_entry(ally_arm={'allies': 0, 'arms': arms, 'ratios': [ratio]}))

    def test_seven_allies_are_grouped_players(self):
        scenario, [expectation] = self.scenario(steed_entry(
            ally_arm={'allies': 7, 'arms': [{**HEALTH_ARM, 'actors': ['ally6', 'ally7'], 'reach_source': REACH}]}))
        run.validate(scenario)
        allies = ['ally', 'ally2', 'ally3', 'ally4', 'ally5', 'ally6', 'ally7']
        self.assertEqual([player['id'] for player in scenario['players']], ['caster', *allies])
        self.assertEqual([step['target'] for step in scenario['steps'] if step['action'] == 'group'], allies)
        self.assertEqual(expectation.model['ally_arm']['allies'], allies)

    def test_seven_allies_keep_scenario_schema_one(self):
        scenario, _ = self.scenario(steed_entry(ally_arm={'allies': 7}))
        self.assertEqual(scenario['schema'], 1)
        self.assertNotIn('schema 2', scenario['contract'])

    def test_nine_allies_are_grouped_players_on_scenario_schema_two(self):
        aura = {'actors': ['caster', 'ally', 'ally9'], 'metric': 'aura', 'fields': {'spell': SPELL},
                'before_expected': 0, 'expected': 0, 'tolerance': 0, 'source': 'a seeded raid aura',
                'reach_source': REACH}
        scenario, [expectation] = self.scenario(steed_entry(ally_arm={'allies': 9, 'arms': [aura]}))
        run.validate(scenario)
        allies = ['ally', 'ally2', 'ally3', 'ally4', 'ally5', 'ally6', 'ally7', 'ally8', 'ally9']
        self.assertEqual(scenario['schema'], 2)
        self.assertEqual([player['id'] for player in scenario['players']], ['caster', *allies])
        self.assertEqual([step['target'] for step in scenario['steps'] if step['action'] == 'group'], allies)
        self.assertEqual(expectation.model['ally_arm']['allies'], allies)
        self.assertIn('With 10 players the scenario takes schema 2', scenario['contract'])
        reads = [step['actor'] for step in scenario['steps']
                 if step.get('label') in expectation.model['ally_arm']['arms'][0]['after']]
        self.assertEqual(reads, ['caster', 'ally', 'ally9'])

    def test_mutant_nine_allies_left_on_scenario_schema_one_is_refused_at_validation(self):
        scenario, _ = self.scenario(steed_entry(ally_arm={'allies': 9}))
        with self.assertRaisesRegex(Exception, 'Expected 1..8 players'):
            run.validate({**scenario, 'schema': 1})

    def test_eleven_allies_are_grouped_players_on_scenario_schema_two(self):
        allies = ['ally', 'ally2', 'ally3', 'ally4', 'ally5', 'ally6', 'ally7', 'ally8', 'ally9', 'ally10', 'ally11']
        aura = {**TEN_CAP_ARM, 'actors': ['caster', *allies]}
        scenario, [expectation] = self.scenario(steed_entry(ally_arm={'allies': 11, 'arms': [aura]}))
        run.validate(scenario)
        self.assertEqual(scenario['schema'], 2)
        self.assertEqual([player['id'] for player in scenario['players']], ['caster', *allies])
        self.assertEqual([step['target'] for step in scenario['steps'] if step['action'] == 'group'], allies)
        self.assertEqual(expectation.model['ally_arm']['allies'], allies)
        self.assertIn('With 12 players the scenario takes schema 2', scenario['contract'])
        self.assertIn(f'Arm 0 reaches raid subgroups 2 and 3 ({REACH}).', scenario['contract'])
        reads = [step['actor'] for step in scenario['steps']
                 if step.get('label') in expectation.model['ally_arm']['arms'][0]['after']]
        self.assertEqual(reads, ['caster', *allies])

    def test_allies_ten_and_eleven_stand_in_raid_subgroup_three(self):
        for actors, text in ((['ally10'], 'raid subgroup 3, outside'), (['ally11'], 'raid subgroup 3, outside'),
                             (['ally9', 'ally10'], 'raid subgroups 2 and 3, outside')):
            arm = {**HEALTH_ARM, 'actors': actors}
            with self.subTest(actors=actors), self.assertRaisesRegex(ValueError, text):
                self.scenario(steed_entry(ally_arm={'allies': 11, 'arms': [arm]}))
        scenario, _ = self.scenario(steed_entry(measure_actor='ally11', ally_arm={'allies': 11, 'reach_source': REACH}))
        self.assertIn(f'The main reading reaches raid subgroup 3 ({REACH}).', scenario['contract'])

    def test_twenty_one_allies_take_schema_two_and_the_last_two_stand_in_raid_subgroup_five(self):
        scenario, _ = self.scenario(steed_entry(ally_arm={'allies': 21}))
        run.validate(scenario)
        self.assertEqual((scenario['schema'], len(scenario['players'])), (2, 22))
        self.assertEqual(scenario['players'][-1]['id'], 'ally21')
        self.assertIn('With 22 players the scenario takes schema 2', scenario['contract'])
        for unit, text in (('ally19', 'raid subgroup 4, outside'), ('ally20', 'raid subgroup 5, outside'),
                           ('ally21', 'raid subgroup 5, outside')):
            arm = {**HEALTH_ARM, 'actors': [unit]}
            with self.subTest(unit=unit), self.assertRaisesRegex(ValueError, text):
                self.scenario(steed_entry(ally_arm={'allies': 21, 'arms': [arm]}))

    def test_allies_eight_and_nine_stand_in_raid_subgroup_two(self):
        for unit in ('ally8', 'ally9'):
            arm = {**HEALTH_ARM, 'actors': [unit]}
            with self.subTest(unit=unit), self.assertRaisesRegex(ValueError, 'raid subgroup 2, outside'):
                self.scenario(steed_entry(ally_arm={'allies': 9, 'arms': [arm]}))

    def test_a_read_in_raid_subgroup_two_without_its_reach_source_is_refused(self):
        heal = {'actors': ['caster'], 'metric': 'spell_heal_total', 'fields': {'spell': SPELL, 'target': 'ally5'},
                'before_expected': 0, 'expected': 0, 'tolerance': 0, 'source': 'a seeded cap of four allies'}
        refused = [steed_entry(ally_arm={'allies': 5, 'arms': [{**HEALTH_ARM, 'actors': ['ally', 'ally5']}]}),
                   steed_entry(ally_arm={'allies': 7, 'arms': [heal]}),
                   steed_entry(measure_actor='ally7', ally_arm={'allies': 7}),
                   steed_entry(fields={'target': 'ally6'}, ally_arm={'allies': 7}),
                   steed_entry(target='ally5', ally_arm={'allies': 5})]
        for entry in refused:
            with self.subTest(entry=entry), self.assertRaisesRegex(ValueError, 'raid subgroup 2, outside'):
                self.scenario(entry)
        for option in ({'allies': 4, 'reach_source': REACH}, {'arms': [{**HEALTH_ARM, 'reach_source': REACH}]},
                       {'allies': 5, 'reach_source': ' '},
                       {'allies': 5, 'arms': [{**HEALTH_ARM, 'actors': ['ally5'], 'reach_source': ''}]}):
            with self.subTest(option=option), self.assertRaisesRegex(ValueError, 'reach_source'):
                self.scenario(steed_entry(ally_arm=option))

    def test_a_read_in_raid_subgroup_two_with_its_reach_source_is_accepted(self):
        heal = {'actors': ['caster'], 'metric': 'spell_heal_total', 'fields': {'spell': SPELL, 'target': 'ally5'},
                'before_expected': 0, 'expected': 0, 'tolerance': 0, 'source': 'a seeded cap', 'reach_source': REACH}
        scenario, [expectation] = self.scenario(steed_entry(measure_actor='ally7', ally_arm={
            'allies': 7, 'reach_source': 'the main seeded reach', 'arms': [HEALTH_ARM, heal]}))
        run.validate(scenario)
        self.assertIn('The main reading reaches raid subgroup 2 (the main seeded reach).', scenario['contract'])
        self.assertIn(f'Arm 1 reaches raid subgroup 2 ({REACH}).', scenario['contract'])
        self.assertNotIn('Arm 0 reaches', scenario['contract'])
        self.assertNotIn('reach_source', expectation.model['ally_arm']['arms'][1])

    def test_mutant_a_party_scoped_zero_on_an_unstated_subgroup_two_ally_is_refused(self):
        zero = {'actors': ['ally4', 'ally5'], 'metric': 'aura', 'fields': {'spell': SPELL}, 'before_expected': 0,
                'expected': 0, 'tolerance': 0, 'source': 'a seeded "does not affect" clause'}
        scenario, _ = self.scenario(steed_entry(ally_arm={'allies': 5, 'arms': [{**zero, 'actors': ['ally4']}]}))
        run.validate(scenario)
        with self.assertRaisesRegex(ValueError, r"arm 0 reads \['ally5'\] in raid subgroup 2"):
            self.scenario(steed_entry(ally_arm={'allies': 5, 'arms': [zero]}))

    def test_the_timed_control_needs_an_uncast_before_phase(self):
        for changes in ({'cast_in_before': True}, {'gate_timing': 'start'}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.scenario(steed_entry(ally_arm={'control_wait': True}, **changes))

    def test_an_ally_cast_is_prepared_and_asserted_landed_in_each_phase(self):
        entry = {**ally_entry(ally_casts=[ALLY_SPELL, ALLY_SPELL]), 'learn': [ALLY_SPELL]}
        scenario, _ = self.scenario(entry)
        run.validate(scenario)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps)
                 if step['action'] == 'cast' and step.get('target') == 'ally']
        self.assertEqual(len(casts), 4)
        for cast in casts:
            self.assertIn({'action': 'set_power', 'actor': 'caster', 'power': ALLY_SPELL_POWER,
                           'value': ALLY_SPELL_COST},
                          steps[cast - 4:cast])
            self.assertIn({'action': 'set_aura', 'actor': 'caster', 'spell': ALLY_SPELL_CASTER_AURA, 'stacks': 1},
                          steps[cast - 4:cast])
            proof = steps[cast + 2]
            self.assertEqual((proof['action'], proof['actor'], proof['metric'], proof['spell']),
                             ('assert', 'caster', 'spell_go_count', ALLY_SPELL))
        self.assertEqual([steps[cast + 2]['equals'] for cast in casts], [1, 2, 3, 4])
        self.assertIn('asserts the caster\'s spell_go_count', scenario['contract'])
        run.check_report(ran_report(scenario), 'r', scenario, 0)

    def test_mutant_an_ally_cast_that_did_not_go_off_fails_the_scenario(self):
        scenario, _ = self.scenario({**ally_entry(ally_casts=[ALLY_SPELL]), 'learn': [ALLY_SPELL]})
        failed = ran_report(scenario, lambda step: 0 if step['metric'] == 'spell_go_count' else honest(step))
        with self.assertRaisesRegex(ValueError, 'Equality assertion failed'):
            run.check_report(failed, 'r', scenario, 0)

    def test_a_stated_spell_go_count_per_cast_scales_the_landed_proof(self):
        scenario, _ = self.scenario({**ally_entry(ally_casts=[TWICE, TWICE]), 'learn': [ALLY_SPELL]})
        run.validate(scenario)
        steps = scenario['steps']
        proofs = [step['equals'] for step in steps if step['action'] == 'assert'
                  and step.get('metric') == 'spell_go_count' and step.get('spell') == ALLY_SPELL]
        self.assertEqual(proofs, [2, 4, 6, 8])
        self.assertIn(f'Each {ALLY_SPELL} cast at ally counts 2 SPELL_GO ({TWICE["source"]}).', scenario['contract'])
        run.check_report(ran_report(scenario), 'r', scenario, 0)

    def test_a_stated_spell_go_count_stays_with_its_own_spell(self):
        ally = parse({'ally_casts': [TWICE, SLOW_SPELL]})
        self.assertEqual((ally.spell_go_per_cast(ALLY_SPELL), ally.spell_go_per_cast(SLOW_SPELL)), (2, 1))

    def test_mutant_a_wrong_spell_go_count_fails_the_scenario(self):
        stated, _ = self.scenario({**ally_entry(ally_casts=[TWICE]), 'learn': [ALLY_SPELL]})
        plain, _ = self.scenario({**ally_entry(ally_casts=[ALLY_SPELL]), 'learn': [ALLY_SPELL]})
        for scenario, wrong in ((stated, lambda step: step['equals'] // 2), (plain, lambda step: step['equals'] * 2),
                                (stated, lambda step: 0)):
            failed = ran_report(scenario, lambda step: wrong(step) if step.get('metric') == 'spell_go_count'
                                else honest(step))
            with self.subTest(contract=scenario['contract'][-80:]), \
                    self.assertRaisesRegex(ValueError, 'Equality assertion failed'):
                run.check_report(failed, 'r', scenario, 0)

    def test_a_spell_go_count_without_its_stated_source_is_refused(self):
        casts = [[{**TWICE, 'spell_go_per_cast': count}] for count in (1, 0, -2, 2.0, '2', True)]
        casts += [[{**TWICE, 'source': source}] for source in ('', '  ', 7)]
        casts += [[{key: value for key, value in TWICE.items() if key != missing}] for missing in TWICE]
        casts += [[{**TWICE, 'surplus': 1}], [TWICE, ALLY_SPELL], [TWICE, {**TWICE, 'spell_go_per_cast': 3}],
                  [TWICE, {**TWICE, 'source': 'another line'}], [{**TWICE, 'spell': 0}]]
        for cast in casts:
            with self.subTest(cast=cast), self.assertRaisesRegex(ValueError, 'ally_arm'):
                self.scenario({**ally_entry(ally_casts=cast), 'learn': [ALLY_SPELL]})

    def test_a_ratio_names_two_arms_and_states_its_expectation(self):
        scenario, [expectation] = self.scenario(ratio_entry())
        run.validate(scenario)
        self.assertEqual(expectation.model['ally_arm']['ratios'], [{**RATIO, 'expected': 0.75, 'tolerance': 0.01}])
        self.assertIn('Ratio: arm 0 over arm 1', scenario['contract'])
        self.assertNotIn('ratios', self.scenario(ally_entry())[1][0].model['ally_arm'])
        refused = [{'numerator': 1}, {'numerator': 2}, {'denominator': -1}, {'denominator': True}, {'expected': 0},
                   {'expected': -0.75}, {'expected': float('inf')}, {'tolerance': -0.1}, {'tolerance': '0'},
                   {'source': ' '}, {'surplus': 1}]
        for change in refused:
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, 'ally_arm'):
                self.scenario(ratio_entry(**change))
        for option in ({'arms': [COPY_ARM], 'ratios': [RATIO]}, {'arms': [COPY_ARM, PRIMARY_ARM], 'ratios': []},
                       {'arms': [COPY_ARM, PRIMARY_ARM], 'ratios': RATIO},
                       {'arms': [COPY_ARM, PRIMARY_ARM],
                        'ratios': [{key: value for key, value in RATIO.items() if key != 'source'}]}):
            with self.subTest(option=option), self.assertRaisesRegex(ValueError, 'ally_arm'):
                self.scenario(steed_entry(ally_arm={'allies': 2, **option}))

    def test_allies_zero_reads_caster_arms_with_no_ally_player_or_group_step(self):
        scenario, [expectation] = self.scenario(caster_ratio_entry())
        run.validate(scenario)
        self.assertEqual([player['id'] for player in scenario['players']], ['caster'])
        self.assertNotIn('group', [step['action'] for step in scenario['steps']])
        arms = expectation.model['ally_arm']['arms']
        self.assertEqual(arms[0]['count_after'], [f'{arms[0]["after"][0]} count'])
        self.assertNotIn('expected', arms[0])
        self.assertEqual(expectation.model['ally_arm']['ratios'][0]['floor_count'], 2)
        self.assertIn(arms[0]['count_after'][0], labels_of(scenario))
        self.assertIn('judged only through its ratio', scenario['contract'])
        self.assertIn('one unit per counted event', scenario['contract'])

    def test_allies_zero_without_caster_arms_and_a_bad_floor_count_are_refused(self):
        refused = [steed_entry(ally_arm={'allies': 0}),
                   steed_entry(ally_arm={'allies': 0, 'arms': [HEALTH_ARM], 'ally_health': [1, 2]}),
                   steed_entry(ally_arm={'allies': -1, 'arms': [HEALTH_ARM]}),
                   steed_entry(ally_arm={'allies': 0, 'arms': [ENERGIZE_ARM, DAMAGE_ARM]}),
                   steed_entry(ally_arm={'allies': 0, 'arms': [{**ENERGIZE_ARM, 'count_metric': 'no_such_metric'},
                                                               DAMAGE_ARM], 'ratios': [RATIO]}),
                   steed_entry(ally_arm={'allies': 0, 'arms': [{**ENERGIZE_ARM, 'expected': 1}, DAMAGE_ARM],
                                         'ratios': [RATIO]}),
                   caster_ratio_entry(floor_count=3), summed_ratio_entry(denominator=[1]),
                   summed_ratio_entry(denominator=[0, 1]), summed_ratio_entry(denominator=[1, 1]),
                   summed_ratio_entry(denominator=[1, 3]),
                   steed_entry(ally_arm={'allies': 0, 'arms': [ENERGIZE_ARM, DAMAGE_ARM, COUNT_ARM],
                                         'ratios': [{**SUMMED_RATIO, 'denominator': [1, 2]}]}),
                   steed_entry(ally_arm={'allies': 2, 'arms': [COPY_ARM, PRIMARY_ARM],
                                         'ratios': [{**RATIO, 'floor_count': 0, 'tolerance': 0.05}]}),
                   caster_ratio_entry(floor_count=True), caster_ratio_entry(tolerance=0.01)]
        for entry in refused:
            with self.subTest(entry=entry['ally_arm']), self.assertRaisesRegex(ValueError, 'ally_arm'):
                self.scenario(entry)

    def test_an_ally_cast_the_scenario_cannot_prove_is_refused(self):
        entries = [ally_entry(ally_casts=[ALLY_SPELL]),
                   {**ally_entry(ally_casts=[SPELL]), 'learn': [SPELL]},
                   {**ally_entry(ally_casts=[ALLY_SPELL]), 'learn': [ALLY_SPELL], 'setup_casts': [ALLY_SPELL]},
                   {**ally_entry(ally_casts=[SLOW_SPELL]), 'learn': [SLOW_SPELL]},
                   {**parry_entry(), 'ally_arm': {'ally_casts': [ALLY_SPELL]}, 'learn': [ALLY_SPELL]}]
        for entry in entries:
            with self.subTest(entry=entry), self.assertRaisesRegex(ValueError, 'ally_arm'):
                self.scenario(entry)

    def test_a_caster_scoped_total_read_on_an_ally_is_refused(self):
        heal = {'actors': ['ally'], 'metric': 'spell_heal_total', 'fields': {'spell': SPELL}, 'before_expected': 0,
                'expected': 0, 'tolerance': 0, 'source': 'a heal the caster gives the ally'}
        refused = [steed_entry(ally_arm={'arms': [heal]}),
                   steed_entry(ally_arm={'arms': [{**heal, 'metric': 'spell_energize_total',
                                                   'fields': {'spell': SPELL, 'caster_entry': 1}}]}),
                   steed_entry(ally_arm={'allies': 2, 'arms': [
                       {**heal, 'actors': ['caster', 'ally2'], 'metric': 'spell_heal_count'}]}),
                   steed_entry(measure_actor='ally', metric='spell_effective_heal_total', fields={'spell': SPELL},
                               ally_arm={'allies': 1})]
        refused += [steed_entry(ally_arm={'arms': [{**heal, 'metric': metric}]})
                    for metric in ('spell_damage_total', 'spell_log_count', 'spell_go_count', 'spell_proc_count')]
        for entry in refused:
            with self.subTest(entry=entry), self.assertRaisesRegex(ValueError, 'never the caster'):
                self.scenario(entry)
        for arm in ({**heal, 'actors': ['caster'], 'fields': {'spell': SPELL, 'target': 'ally'}},
                    {**heal, 'fields': {'spell': SPELL, 'caster_entry': 1}}):
            with self.subTest(arm=arm):
                scenario, _ = self.scenario(steed_entry(ally_arm={'arms': [arm]}))
                run.validate(scenario)

    def test_the_timed_control_reads_at_the_treatment_interval(self):
        scenario, [expectation] = self.scenario({**ally_entry(control_wait=True, ally_casts=[ALLY_SPELL]),
                                                 'learn': [ALLY_SPELL]})
        steps = scenario['steps']
        labels = labels_of(scenario)
        before = labels.index(expectation.model['before_label'])
        after = labels.index(expectation.model['after_label'])
        trigger = next(index for index in range(before, after)
                       if steps[index]['action'] == 'cast' and steps[index]['spell'] == SPELL)
        ally_end = max(index for index in range(before, trigger) if steps[index]['action'] == 'assert')
        self.assertEqual(waited(steps[labels.index('timed no-cast control'):before]), waited(steps[ally_end:after]))

    def test_the_timed_control_refuses_every_after_phase_only_wait(self):
        refused = [{'setup_casts': [300514], 'setup_wait_ms': 1000},
                   {'target': 'dummy', 'target_casts': [300514]},
                   {'enemy_player_race': 2, 'fields': {'target': 'enemy'}, 'enemy_casts': [300514]},
                   {'enemy_player_race': 2, 'fields': {'target': 'enemy'}, 'helper_casts': [300514]},
                   {'relocate_during_wait': {'every_ms': 200, 'count': 2, 'dy': 1}}]
        for changes in refused:
            with self.subTest(changes=changes), self.assertRaisesRegex(ValueError, 'control_wait reads the uncast'):
                self.scenario(steed_entry(ally_arm={'control_wait': True}, **changes))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AllyArmVerdictTests(unittest.TestCase):
    def judged(self, entry: dict, arm_values: dict, main=(1.0, 2.0)):
        _, [expectation] = behaviour_scenario(templar(), entry)
        values = {expectation.model['before_label']: main[0], expectation.model['after_label']: main[1]}
        for index, arm in enumerate(expectation.model.get('ally_arm', {}).get('arms', [])):
            for moment in ('before', 'after'):
                for label in arm[moment]:
                    if (index, moment) in arm_values:
                        values[label] = arm_values[(index, moment)] / len(arm[moment])
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def held(self) -> dict:
        return {(0, 'before'): 5000, (0, 'after'): 5000, (1, 'before'): 0, (1, 'after'): 0}

    def test_arms_held_keep_the_main_status(self):
        self.assertEqual(self.judged(ally_entry(), self.held()).status, 'ok')
        self.assertEqual(self.judged(ally_entry(), self.held(), main=(1.0, 1.0)).status, 'alert')

    def test_mutant_twelve_recipients_of_an_aura_capped_at_ten_alert(self):
        allies = ['ally', 'ally2', 'ally3', 'ally4', 'ally5', 'ally6', 'ally7', 'ally8', 'ally9', 'ally10', 'ally11']
        entry = steed_entry(ally_arm={'allies': 11, 'arms': [{**TEN_CAP_ARM, 'actors': ['caster', *allies]}]})
        self.assertEqual(self.judged(entry, {(0, 'before'): 0, (0, 'after'): 10}).status, 'ok')
        verdict = self.judged(entry, {(0, 'before'): 0, (0, 'after'): 12})
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('ally arm 0 aura: 0 before (expected 0) and 12 after (expected 10), within 0: off',
                      verdict.explanation)

    def test_mutant_an_ally_read_off_its_expectation_alerts(self):
        mutant = {**self.held(), (1, 'after'): 1}
        verdict = self.judged(ally_entry(), mutant)
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('ally arm 1 aura: 0 before (expected 0) and 1 after (expected 0), within 0: off',
                      verdict.explanation)

    def test_a_missing_arm_read_leaves_the_verdict_unmeasured(self):
        values = {key: value for key, value in self.held().items() if key != (0, 'after')}
        self.assertEqual(self.judged(ally_entry(), values).status, 'unmeasured')
        self.assertEqual(self.judged(ally_entry(), values, main=(1.0, 1.0)).status, 'alert')

    def test_a_partial_pool_restored_by_its_missing_share_holds(self):
        verdict = self.judged(power_entry(), {(0, 'before'): 500, (0, 'after'): 510})
        self.assertEqual(verdict.status, 'ok')

    def test_mutant_a_partial_pool_restored_nothing_or_by_the_maximum_alerts(self):
        for after in (500, 520):
            with self.subTest(after=after):
                verdict = self.judged(power_entry(), {(0, 'before'): 500, (0, 'after'): after})
                self.assertEqual(verdict.status, 'alert')
                self.assertIn(f'ally arm 0 power: 500 before (expected 500) and {after} after (expected 510), '
                              f'within 0: off', verdict.explanation)

    def ratio_values(self, copy_after=5750, primary_after=6000) -> dict:
        return {(0, 'before'): 5000, (0, 'after'): copy_after, (1, 'before'): 5000, (1, 'after'): primary_after}

    def test_a_held_ratio_keeps_the_main_status(self):
        verdict = self.judged(ratio_entry(), self.ratio_values())
        self.assertEqual(verdict.status, 'ok')
        self.assertIn('ally ratio arm 0 / arm 1: 750 / 1000 = 0.75 (expected 0.75 within 0.01): ok',
                      verdict.explanation)

    def test_a_held_ratio_keeps_a_failing_main_verdict(self):
        verdict = self.judged(ratio_entry(), self.ratio_values(), main=(1.0, 1.0))
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('= 0.75 (expected 0.75 within 0.01): ok', verdict.explanation)

    def test_mutant_a_ratio_off_alerts_while_both_arms_hold(self):
        verdict = self.judged(ratio_entry(), self.ratio_values(copy_after=6000))
        self.assertEqual(verdict.status, 'alert')
        self.assertNotIn(': off (a seeded copy heal)', verdict.explanation)
        self.assertIn('= 1 (expected 0.75 within 0.01): off', verdict.explanation)

    def test_a_denominator_arm_that_did_not_move_is_off(self):
        verdict = self.judged(ratio_entry(), self.ratio_values(copy_after=5000, primary_after=5000))
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('none, the denominator arm did not move', verdict.explanation)

    def floor_values(self, energize=200, damage=4000, strikes=4, landed=(4, 4)) -> dict:
        return {'values': {(0, 'before'): 0, (0, 'after'): energize, (1, 'before'): 0, (1, 'after'): damage,
                           (2, 'before'): 0, (2, 'after'): strikes},
                'counts': {0: landed[0], 1: landed[1]}}

    def judged_counted(self, entry: dict, readings: dict, main=(1.0, 2.0)):
        _, [expectation] = behaviour_scenario(templar(), entry)
        values = {expectation.model['before_label']: main[0], expectation.model['after_label']: main[1]}
        for index, arm in enumerate(expectation.model['ally_arm']['arms']):
            for moment in ('before', 'after'):
                for label in arm[moment]:
                    values[label] = readings['values'][(index, moment)]
            if 'count_metric' in arm:
                values[arm['count_before'][0]] = 0
                values[arm['count_after'][0]] = readings['counts'][index]
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_a_floor_count_widens_only_the_low_end_by_one_unit_per_event(self):
        exact = self.judged_counted(caster_ratio_entry(), self.floor_values())
        self.assertEqual(exact.status, 'ok')
        self.assertIn('0.048 to 0.051, the low end widened by 0.001', exact.explanation)
        truncated = self.judged_counted(caster_ratio_entry(), self.floor_values(energize=196))
        self.assertEqual(truncated.status, 'ok')
        self.assertEqual(self.judged_counted(caster_ratio_entry(), self.floor_values(energize=205)).status, 'alert')

    def test_mutant_a_ratio_ten_percent_low_or_high_still_alerts_with_the_widening(self):
        for energize in (180, 220):
            with self.subTest(energize=energize):
                verdict = self.judged_counted(caster_ratio_entry(), self.floor_values(energize=energize))
                self.assertEqual(verdict.status, 'alert')

    def test_a_widening_that_reaches_ten_percent_below_is_unmeasured(self):
        verdict = self.judged_counted(caster_ratio_entry(), self.floor_values(energize=20, damage=400, strikes=4))
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('no longer excluding 10% below 0.05', verdict.explanation)

    def test_a_ratio_only_arm_without_landed_events_is_unmeasured(self):
        for landed in ((0, 4), (4, 0)):
            with self.subTest(landed=landed):
                verdict = self.judged_counted(caster_ratio_entry(), self.floor_values(landed=landed))
                self.assertEqual(verdict.status, 'unmeasured')
                self.assertIn('no event of ratio-only arm(s)', verdict.explanation)
        unmoved = self.judged_counted(caster_ratio_entry(), self.floor_values(energize=0, damage=0))
        self.assertEqual(unmoved.status, 'unmeasured')

    def summed_values(self, energize=200, first=2000, second=2000, landed=(4, 2, 2)) -> dict:
        return {'values': {(0, 'before'): 0, (0, 'after'): energize, (1, 'before'): 0, (1, 'after'): first,
                           (2, 'before'): 0, (2, 'after'): second},
                'counts': dict(enumerate(landed))}

    def test_a_denominator_list_sums_its_arms_and_widens_by_the_numerator_count(self):
        verdict = self.judged_counted(summed_ratio_entry(), self.summed_values())
        self.assertEqual(verdict.status, 'ok')
        self.assertIn('200 / 4000 = 0.05', verdict.explanation)
        self.assertIn('the low end widened by 0.001', verdict.explanation)
        self.assertEqual(self.judged_counted(summed_ratio_entry(), self.summed_values(energize=100)).status, 'alert')
        single = self.judged_counted(caster_ratio_entry(), self.floor_values())
        self.assertIn('200 / 4000 = 0.05', single.explanation)

    def test_a_denominator_list_with_an_arm_whose_events_did_not_land_is_unmeasured(self):
        for landed in ((4, 0, 2), (4, 2, 0)):
            with self.subTest(landed=landed):
                verdict = self.judged_counted(summed_ratio_entry(), self.summed_values(landed=landed))
                self.assertEqual(verdict.status, 'unmeasured')

    def test_an_unmeasured_ratio_never_counts_as_behaviour_in_coverage(self):
        ok = self.judged_counted(caster_ratio_entry(), self.floor_values())
        unmeasured = self.judged_counted(caster_ratio_entry(), self.floor_values(landed=(0, 4)))
        clauses = [claim('regenerate mana equal to 5% of the damage dealt', ok.label, spell=SPELL)]
        self.assertEqual((ok.status, unmeasured.status), ('ok', 'unmeasured'))
        self.assertNotEqual(evidence_of(clauses, [replace(ok, build=BUILD)])[0], [UNPROVEN])
        self.assertEqual(evidence_of(clauses, [replace(unmeasured, build=BUILD)])[0], [UNPROVEN])

    def reach_entry(self) -> dict:
        return steed_entry(ally_arm={'allies': 2, 'arms': [HEALTH_ARM, AURA_ARM, REACH_ARM]})

    def reach_values(self, before=1.5, after=1.5) -> dict:
        return {**self.held(), (2, 'before'): before, (2, 'after'): after}

    def test_held_preconditions_keep_the_judged_status(self):
        verdict = self.judged(self.reach_entry(), self.reach_values())
        self.assertEqual(verdict.status, 'ok')
        self.assertIn('precondition ally arm 2 combat_reach: 1.5 before (expected 1.5) and 1.5 after',
                      verdict.explanation)
        alert = self.judged(self.reach_entry(), {**self.reach_values(), (1, 'after'): 1})
        self.assertEqual(alert.status, 'alert')

    def test_mutant_a_precondition_off_voids_the_trial_instead_of_judging_it(self):
        for values, main in ((self.reach_values(after=1.6), (1.0, 2.0)),
                             (self.reach_values(before=1.4), (1.0, 2.0)),
                             ({**self.reach_values(after=2.0), (1, 'after'): 1}, (1.0, 1.0))):
            with self.subTest(values=values, main=main):
                verdict = self.judged(self.reach_entry(), values, main=main)
                self.assertEqual(verdict.status, 'unmeasured')
                self.assertIn('a precondition failed: the trial is void, not judged', verdict.explanation)
                self.assertNotIn('ally arm 1 aura', verdict.explanation)

    def test_an_unread_precondition_voids_the_trial(self):
        values = {key: value for key, value in self.reach_values().items() if key != (2, 'after')}
        verdict = self.judged(self.reach_entry(), values, main=(1.0, 1.0))
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('precondition arm 2:', verdict.explanation)

    def test_without_arms_the_verdict_is_the_plain_one(self):
        plain = self.judged(steed_entry(), {})
        armless = self.judged(steed_entry(ally_arm={'allies': 1}), {})
        self.assertEqual((armless.status, armless.measured, armless.expected, armless.explanation),
                         (plain.status, plain.measured, plain.expected, plain.explanation))



ATTACK = {'spell': ALLY_SPELL, 'power': 500, 'source': 'a seeded ally attack'}
ATTACK_ARM = {'actors': ['ally'], 'metric': 'spell_damage_total', 'count_metric': 'spell_damage_count',
              'fields': {'spell': ALLY_SPELL}, 'source': 'the ally\'s own seeded attack'}
STRIKE = {'spell': 47632, 'health': 3800, 'max_health': 10000, 'count': 2, 'wait_ms': 300, 'after_trigger_ms': 1600}


def attack_entry(**changes) -> dict:
    option = {'allies': 1, 'ally_attacks': [ATTACK], 'arms': [COPY_ARM, ATTACK_ARM],
              'ratios': [{**RATIO, 'denominator': 1}], **changes}
    return steed_entry(select_dummy=True, ally_arm=option)


def strike_entry(**changes) -> dict:
    return steed_entry(strike=STRIKE, cast_in_before=False,
                       ally_arm={'allies': 2, 'ally_strikes': True, 'arms': [HEALTH_ARM], **changes})


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AllyAttackAndStrikeTests(unittest.TestCase):
    def steps(self, entry: dict):
        scenario, [expectation] = behaviour_scenario(templar(), entry)
        run.validate(scenario)
        return scenario, expectation

    def test_the_ally_learns_and_attacks_the_dummy_after_the_trigger_with_its_cast_asserted(self):
        scenario, expectation = self.steps(attack_entry())
        steps = scenario['steps']
        attacks = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['actor'] == 'ally']
        self.assertEqual(len(attacks), 2)
        self.assertTrue(all(steps[index]['target'] == 'dummy' for index in attacks))
        self.assertLess(next(index for index, step in enumerate(steps) if step['action'] == 'learn'
                             and step['actor'] == 'ally' and step['spell'] == ALLY_SPELL), attacks[0])
        trigger = max(index for index, step in enumerate(steps) if step['action'] == 'cast'
                      and step['actor'] == 'caster' and step['spell'] == SPELL)
        labels = labels_of(scenario)
        self.assertLess(trigger, attacks[1])
        self.assertLess(attacks[1], labels.index(expectation.model['after_label']))
        proofs = [step for step in steps if str(step.get('label', '')).endswith('went off')
                  and 'ally attack' in step['label']]
        self.assertEqual([(step['actor'], step['equals']) for step in proofs], [('ally', 1), ('ally', 2)])
        self.assertEqual(steps[attacks[0] - 2], {'action': 'set_power', 'actor': 'ally', 'power': 0, 'value': 500})

    def test_without_attacks_the_ally_reads_of_its_own_totals_stay_refused(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(templar(), steed_entry(select_dummy=True, ally_arm={
                'allies': 1, 'arms': [COPY_ARM, ATTACK_ARM], 'ratios': [{**RATIO, 'denominator': 1}]}))
        other = {**ATTACK_ARM, 'fields': {'spell': SPELL}}
        with self.assertRaises(ValueError):
            behaviour_scenario(templar(), attack_entry(arms=[COPY_ARM, other]))

    def test_malformed_attacks_and_strikes_are_refused(self):
        bad = [attack_entry(ally_attacks=[]), attack_entry(ally_attacks=[{**ATTACK, 'power': -1}]),
               attack_entry(ally_attacks=[{'spell': ALLY_SPELL, 'source': 'x'}]),
               attack_entry(control_wait=True), steed_entry(ally_arm={'allies': 1, 'ally_attacks': [ATTACK]}),
               strike_entry(ally_strikes=False), steed_entry(ally_arm={'allies': 2, 'ally_strikes': True}),
               steed_entry(strike={**STRIKE, 'dx': 2.0}, cast_in_before=False,
                           ally_arm={'allies': 1, 'ally_strikes': True})]
        for entry in bad:
            with self.subTest(option=entry['ally_arm']):
                with self.assertRaises(ValueError):
                    behaviour_scenario(templar(), entry)

    def test_each_ally_is_set_and_struck_after_the_caster_with_its_count_read_around(self):
        scenario, expectation = self.steps(strike_entry())
        steps = scenario['steps']
        struck = [step['target'] for step in steps if step['action'] == 'cast' and step['actor'] == 'striker']
        self.assertEqual(struck, ['ally'] * 2 + ['ally2'] * 2 + ['caster'] * 2 + ['caster'] * 2 + ['ally'] * 2
                         + ['ally2'] * 2)
        reads = expectation.model['ally_arm']['strike_reads']
        self.assertEqual(len(reads), 4)
        labels = labels_of(scenario)
        for start, end, count in reads:
            self.assertEqual(count, 2)
            read = steps[labels.index(start)]
            self.assertEqual((read['actor'], read['metric'], read['caster'], read['spell']),
                             ('caster', 'spell_go_count', 'striker', 47632))
            self.assertLess(labels.index(start), labels.index(end))

    def test_ally_strike_health_sets_the_allies_only(self):
        scenario, _ = self.steps(strike_entry(ally_strikes={'health': 9000}))
        steps = scenario['steps']
        values = {unit: [step['value'] for step in steps if step['action'] == 'set_health' and step['actor'] == unit]
                  for unit in ('caster', 'ally', 'ally2')}
        self.assertEqual(values['ally'], [9000, 9000])
        self.assertEqual(values['ally2'], [9000, 9000])
        self.assertEqual(set(values['caster']), {3800})
        default, _ = self.steps(strike_entry())
        self.assertEqual({step['value'] for step in default['steps'] if step['action'] == 'set_health'
                          and step['actor'] == 'ally'} & {3800}, {3800})

    def test_malformed_ally_strike_health_is_refused(self):
        for bad in ({'health': 0}, {'health': 9.5}, {'health': 20000}, {'hp': 5}, {}):
            with self.subTest(option=bad):
                with self.assertRaises(ValueError):
                    behaviour_scenario(templar(), strike_entry(ally_strikes=bad))

    def judged(self, entry: dict, grow=2):
        _, [expectation] = behaviour_scenario(templar(), entry)
        values = {expectation.model['before_label']: 1.0, expectation.model['after_label']: 2.0}
        for arm in expectation.model['ally_arm']['arms']:
            for moment in ('before', 'after'):
                for label in arm[moment]:
                    values[label] = 5000
        for index, (start, end, _) in enumerate(expectation.model['ally_arm']['strike_reads']):
            values[start] = 10 * index
            values[end] = 10 * index + grow
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_landed_strikes_keep_the_verdict(self):
        self.assertEqual(self.judged(strike_entry()).status, 'ok')

    def test_mutant_a_strike_that_did_not_land_voids_the_trial(self):
        verdict = self.judged(strike_entry(), grow=1)
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('an ally strike did not land', verdict.explanation)

    def test_mutant_an_attack_ratio_off_the_stated_share_alerts(self):
        _, [expectation] = behaviour_scenario(templar(), attack_entry())
        model = expectation.model['ally_arm']['arms']
        values = {expectation.model['before_label']: 1.0, expectation.model['after_label']: 2.0}
        for moment, copy, damage in (('before', 5000, 0), ('after', 5750, 1000)):
            values[model[0][moment][0]] = copy
            values[model[1][moment][0]] = damage
            values[model[1][f'count_{moment}'][0]] = 0 if moment == 'before' else 1
        ok = judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)
        self.assertEqual(ok.status, 'ok')
        values[model[0]['after'][0]] = 5500
        off = judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)
        self.assertEqual(off.status, 'alert')


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AllyArmAttackSwingsAndPerAllyHealthTests(unittest.TestCase):
    PER_HEALTH = {'ally': [3000, 10000], 'ally2': [7000, 10000], 'ally3': [1000, 10000]}
    AURAS = [[527023, 1, 'ally', 'caster'], [527023, 1, 'ally2', 'caster']]
    AURA_PRESENT = {'actors': ['ally'], 'metric': 'aura', 'fields': {'spell': 527023}, 'before_expected': 1,
                    'expected': 1, 'tolerance': 0, 'source': 'seeded aura on ally'}
    MAX_HP_PRECOND = {'actors': ['ally'], 'metric': 'max_health', 'before_expected': 10000, 'expected': 10000,
                      'tolerance': 0, 'source': 'seeded max health on ally', 'precondition': True}
    OTHER_ZERO = {'actors': ['caster'], 'metric': 'spell_heal_count', 'fields': {'spell': 527023, 'target': 'ally2'},
                  'before_expected': 0, 'expected': 0, 'tolerance': 0, 'source': 'higher-health ally gets 0 heals'}

    def swing_entry(self, **ally_opts) -> dict:
        base = {**parry_entry(), 'disable_regeneration': True, 'wait_ms': 200,
                'ally_arm': {'allies': 3, 'ally_health': self.PER_HEALTH, 'ally_auras': self.AURAS,
                             'arms': [self.AURA_PRESENT, self.MAX_HP_PRECOND, self.OTHER_ZERO], **ally_opts}}
        return base

    def test_per_ally_health_and_ally_auras_run_before_both_attack_swing_phases(self):
        scenario, [expectation] = behaviour_scenario(templar(), self.swing_entry())
        run.validate(scenario)
        steps = scenario['steps']
        attacks = [index for index, step in enumerate(steps) if step['action'] == 'attack']
        self.assertEqual(len(attacks), 2)
        healths = [(index, step['actor'], step['value'], step['maximum'])
                   for index, step in enumerate(steps) if step['action'] == 'set_health']
        self.assertEqual([(actor, val, mx) for _, actor, val, mx in healths],
                         [('ally', 3000, 10000), ('ally2', 7000, 10000), ('ally3', 1000, 10000)] * 2)
        auras = [(index, step['spell'], step['stacks'], step.get('target'), step.get('caster'))
                 for index, step in enumerate(steps) if step['action'] == 'set_aura' and step['spell'] == 527023]
        self.assertEqual([(sp, st, tgt, cst) for _, sp, st, tgt, cst in auras],
                         [(527023, 1, 'ally', 'caster'), (527023, 1, 'ally2', 'caster')] * 2)
        self.assertLess(max(idx for idx, *_ in healths[:3]), attacks[0])
        self.assertLess(max(idx for idx, *_ in auras[:2]), attacks[0])
        self.assertLess(attacks[0], min(idx for idx, *_ in healths[3:]))
        self.assertLess(max(idx for idx, *_ in auras[2:]), attacks[1])
        self.assertIn('per-ally health: ally to 3000 of 10000, ally2 to 7000 of 10000, ally3 to 1000 of 10000',
                      scenario['contract'])
        self.assertIn('sets ally auras [[527023, 1, \'ally\', \'caster\'], [527023, 1, \'ally2\', \'caster\']]',
                      scenario['contract'])
        self.assertEqual(expectation.model['ally_arm']['allies'], ['ally', 'ally2', 'ally3'])

    def test_per_ally_health_and_ally_auras_also_work_in_cast_phases(self):
        entry = ally_entry(ally_health={'ally': [3000, 10000], 'ally2': [7000, 10000]},
                           ally_auras=[[527023, 1, 'ally', 'caster']])
        scenario, _ = behaviour_scenario(templar(), entry)
        run.validate(scenario)
        healths = [(step['actor'], step['value']) for step in scenario['steps'] if step['action'] == 'set_health']
        self.assertEqual(healths, [('ally', 3000), ('ally2', 7000)] * 2)
        auras = [(step.get('target'), step.get('caster')) for step in scenario['steps']
                 if step['action'] == 'set_aura' and step['spell'] == 527023]
        self.assertEqual(auras, [('ally', 'caster')] * 2)

    def test_judges_ok_mutant_wrong_ally_alert_and_missing_precondition_unmeasured(self):
        _, [expectation] = behaviour_scenario(templar(), self.swing_entry())
        model = expectation.model
        arms = model['ally_arm']['arms']
        ok_values = {model['before_label']: float(model['before_expected']),
                     model['after_label']: float(model['expected']),
                     arms[0]['before'][0]: 1.0, arms[0]['after'][0]: 1.0,
                     arms[1]['before'][0]: 10000.0, arms[1]['after'][0]: 10000.0,
                     arms[2]['before'][0]: 0.0, arms[2]['after'][0]: 0.0}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(ok_values), expectation).status, 'ok')
        mutant_wrong_ally = {**ok_values, arms[2]['after'][0]: 2.0}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(mutant_wrong_ally), expectation).status,
                         'alert')
        mutant_missing_aura = {**ok_values, arms[0]['after'][0]: 0.0}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(mutant_missing_aura), expectation).status,
                         'alert')
        off_precond = {**ok_values, arms[1]['after'][0]: 9000.0}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(off_precond), expectation).status,
                         'unmeasured')

    def test_plain_attack_swings_without_new_keys_stays_unchanged(self):
        plain, [plain_exp] = behaviour_scenario(templar(), parry_entry())
        self.assertFalse(any(step['action'] == 'set_health' for step in plain['steps']))
        self.assertNotIn('per-ally health', plain['contract'])
        self.assertNotIn('ally auras', plain['contract'])
        self.assertNotIn('ally_arm', plain_exp.model)

    def test_malformed_per_ally_health_and_ally_auras_are_refused(self):
        bad = [
            {'allies': 2, 'ally_health': {}},
            {'allies': 2, 'ally_health': {'ally3': [3000, 10000]}},
            {'allies': 2, 'ally_health': {'ally': [0, 10000]}},
            {'allies': 2, 'ally_health': {'ally': [11000, 10000]}},
            {'allies': 2, 'ally_health': {'ally': [True, 10000]}},
            {'allies': 0, 'ally_health': {'ally': [3000, 10000]}, 'arms': [HEALTH_ARM]},
            {'allies': 2, 'ally_auras': []},
            {'allies': 2, 'ally_auras': [[527023, 1, 'ally']]},
            {'allies': 2, 'ally_auras': [[0, 1, 'ally', 'caster']]},
            {'allies': 2, 'ally_auras': [[527023, -1, 'ally', 'caster']]},
            {'allies': 2, 'ally_auras': [[527023, 1, 'caster', 'caster']]},
            {'allies': 0, 'ally_auras': [[527023, 1, 'ally', 'caster']], 'arms': [HEALTH_ARM]},
        ]
        for option in bad:
            with self.subTest(option=option), self.assertRaises(ValueError):
                parse(option)
        for bad_unit in ('ally4', 'dummy'):
            with self.subTest(unit=bad_unit), self.assertRaises(ValueError):
                behaviour_scenario(templar(), steed_entry(ally_arm={
                    'allies': 2, 'ally_auras': [[527023, 1, 'ally', bad_unit]]}))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class RaidCapAndAllyActionTests(unittest.TestCase):
    def test_sixteen_raid_allies_and_sum_all_players_validate_and_judge(self):
        entry = steed_entry(
            metric='aura', fields={'spell': SPELL}, before_expected=0, expected=12, tolerance=0,
            ally_arm={'allies': 13, 'reach_source': REACH, 'sum_all_players': True},
        )
        scenario, [expectation] = behaviour_scenario(templar(), entry)
        run.validate(scenario)
        self.assertEqual(scenario['schema'], 2)
        self.assertEqual(len(scenario['players']), 14)
        self.assertEqual(scenario['players'][-1]['id'], 'ally13')
        model = expectation.model
        ally_model = model['ally_arm']
        self.assertIn('sum_parts', ally_model)
        before_parts = ally_model['sum_parts'][model['before_label']]
        after_parts = ally_model['sum_parts'][model['after_label']]
        self.assertEqual(len(before_parts), 13)
        self.assertEqual(len(after_parts), 13)
        ok_values = {model['before_label']: 0.0, model['after_label']: 1.0,
                     **{label: 0.0 for label in before_parts},
                     **{label: 1.0 if idx < 11 else 0.0 for idx, label in enumerate(after_parts)}}
        verdict = judge_behaviour(base_verdict(expectation), FakeRun(ok_values), expectation)
        self.assertEqual((verdict.status, verdict.measured), ('ok', 12.0))
        mutant_all_14 = {**ok_values, **{label: 1.0 for label in after_parts}}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(mutant_all_14), expectation).status,
                         'alert')
        missing_one = {key: value for key, value in ok_values.items() if key != after_parts[-1]}
        self.assertEqual(judge_behaviour(replace(base_verdict(expectation), status='unmeasured'),
                                         FakeRun(missing_one), expectation).status,
                         'unmeasured')
        s16, _ = behaviour_scenario(templar(), steed_entry(ally_arm={'allies': 16}))
        run.validate(s16)
        self.assertEqual(len(s16['players']), 17)
        self.assertEqual(s16['players'][-1]['id'], 'ally16')

    def test_sum_all_players_refusals(self):
        with self.assertRaisesRegex(ValueError, 'reach_source'):
            behaviour_scenario(templar(), steed_entry(
                metric='aura', fields={'spell': SPELL}, before_expected=0, expected=12,
                ally_arm={'allies': 13, 'sum_all_players': True}))
        for bad in ({'allies': 0, 'sum_all_players': True, 'arms': [HEALTH_ARM]},
                    {'allies': 1, 'sum_all_players': False}):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                parse(bad)
        with self.assertRaisesRegex(ValueError, "measure_actor 'caster'"):
            behaviour_scenario(templar(), steed_entry(
                measure_actor='ally', ally_arm={'allies': 1, 'sum_all_players': True}))

    def test_ally_swings_runs_attack_in_both_phases_and_validates(self):
        entry = steed_entry(
            target='dummy', measure_actor='ally', metric='melee_attack_count', fields={},
            before_expected=1, expected=1, expected_gain=0, tolerance=0, wait_ms=200,
            ally_arm={'allies': 1, 'ally_swings': {'ms': 2500, 'delay_ms': 100, 'source': 'pacify swing check'}},
        )
        scenario, [expectation] = behaviour_scenario(templar(), entry)
        run.validate(scenario)
        steps = scenario['steps']
        attacks = [i for i, step in enumerate(steps) if step['action'] == 'attack' and step['actor'] == 'ally']
        stops = [i for i, step in enumerate(steps) if step['action'] == 'stop_attack' and step['actor'] == 'ally']
        self.assertEqual((len(attacks), len(stops)), (2, 2))
        self.assertEqual(steps[attacks[0]]['target'], 'dummy')
        start_label, end_label = expectation.model['ally_arm']['swing_witness']
        start_idx = next(i for i, step in enumerate(steps) if step.get('label') == start_label)
        end_idx = next(i for i, step in enumerate(steps) if step.get('label') == end_label)
        self.assertTrue(start_idx < attacks[0] < stops[0] < end_idx < attacks[1])
        self.assertIn('attacks the dummy for 2500 ms', scenario['contract'])
        self.assertIn('control melee_attack_count must grow by at least 1', scenario['contract'])
        ok_values = {expectation.model['before_label']: 3.0, expectation.model['after_label']: 3.0,
                     start_label: 0.0, end_label: 3.0}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(ok_values), expectation).status, 'ok')
        mutant_swung = {**ok_values, expectation.model['after_label']: 6.0}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(mutant_swung), expectation).status,
                         'alert')
        for bad in (
            {expectation.model['before_label']: 0.0, expectation.model['after_label']: 0.0,
             start_label: 0.0, end_label: 0.0},
            {**ok_values, start_label: 3.0, end_label: 3.0},
            {key: value for key, value in ok_values.items() if key != start_label},
            {key: value for key, value in ok_values.items() if key != end_label},
        ):
            with self.subTest(bad=bad):
                self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(bad), expectation).status,
                                 'unmeasured')

    def test_ally_refusable_casts_learns_witnesses_and_voids_on_control_failure(self):
        entry = steed_entry(
            measure_actor='ally', metric='cast_failure', fields={'spell': SPELL},
            before_expected=0, expected=1, after_at_least=1, wait_ms=200,
            ally_arm={
                'allies': 1,
                'ally_refusable_casts': {'spells': [SPELL], 'power': 500, 'delay_ms': 100,
                                         'settle_ms': 200, 'target': 'ally', 'source': 'silence refusal check'},
            },
        )
        scenario, [expectation] = behaviour_scenario(templar(), entry)
        run.validate(scenario)
        learns = [step for step in scenario['steps'] if step['action'] == 'learn' and step['actor'] == 'ally']
        casts = [step for step in scenario['steps'] if step['action'] == 'cast' and step['actor'] == 'ally']
        self.assertEqual([step['spell'] for step in learns], [SPELL])
        self.assertEqual(len(casts), 2)
        witness = expectation.model['ally_arm']['refusable_casts'][0]
        ok_values = {expectation.model['before_label']: 0.0, expectation.model['after_label']: 53.0,
                     witness['before_failure']: 0.0, witness['after_failure']: 53.0,
                     witness['before_go']: 1.0, witness['after_go']: 1.0}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(ok_values), expectation).status, 'ok')
        bad_ctrl_fail = {**ok_values, witness['before_failure']: 17.0}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(bad_ctrl_fail), expectation).status,
                         'unmeasured')
        bad_ctrl_go = {**ok_values, witness['before_go']: 0.0}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(bad_ctrl_go), expectation).status,
                         'unmeasured')
        mutant_allowed = {**ok_values, expectation.model['after_label']: 0.0}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(mutant_allowed), expectation).status,
                         'alert')

    def test_ally_swings_and_ally_refusable_casts_refusals(self):
        for bad in (
            {'allies': 0, 'ally_swings': {'ms': 1000, 'source': 'x'}, 'arms': [HEALTH_ARM]},
            {'allies': 1, 'ally_swings': {'ms': 50, 'source': 'x'}},
            {'allies': 1, 'ally_swings': {'ms': 1000, 'source': ' '}},
            {'allies': 0, 'ally_refusable_casts': {'spells': [SPELL], 'power': 0, 'delay_ms': 0, 'source': 'x'},
             'arms': [HEALTH_ARM]},
            {'allies': 1, 'ally_refusable_casts': {'spells': [], 'power': 0, 'delay_ms': 0, 'source': 'x'}},
            {'allies': 1, 'ally_refusable_casts': {'spells': [SPELL, SPELL], 'power': 0, 'delay_ms': 0, 'source': 'x'}},
            {'allies': 1, 'ally_refusable_casts': {'spells': [SPELL], 'power': -1, 'delay_ms': 0, 'source': 'x'}},
            {'allies': 1, 'ally_refusable_casts': {'spells': [SPELL], 'power': 0, 'delay_ms': 0,
                                                   'target': 'enemy', 'source': 'x'}},
        ):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                parse(bad)
        with self.assertRaisesRegex(ValueError, 'dummy'):
            behaviour_scenario(templar(), steed_entry(
                ally_arm={'allies': 1, 'ally_swings': {'ms': 1000, 'source': 'no dummy'}}))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AllyArmSortedRatiosTests(unittest.TestCase):
    PRIMARY = {'actors': ['caster'], 'metric': 'spell_heal_total', 'count_metric': 'spell_heal_count',
               'fields': {'spell': 572035, 'target': 'ally'}, 'source': 'primary heal'}
    BOUNCE_A = {'actors': ['caster'], 'metric': 'spell_heal_total', 'count_metric': 'spell_heal_count',
                'fields': {'spell': 803816, 'target': 'caster'}, 'source': 'bounce A'}
    BOUNCE_B = {'actors': ['caster'], 'metric': 'spell_heal_total', 'count_metric': 'spell_heal_count',
                'fields': {'spell': 803816, 'target': 'ally2'}, 'source': 'bounce B'}
    SORTED = {'numerators': [1, 2], 'denominator': 0, 'expected': [0.90, 0.81], 'tolerance': 0.03,
              'source': '90% decay per bounce'}

    def entry(self) -> dict:
        return steed_entry(ally_arm={'allies': 2, 'arms': [self.PRIMARY, self.BOUNCE_A, self.BOUNCE_B],
                                     'sorted_ratios': [self.SORTED]})

    def test_descending_ratios_accept_either_order_and_reject_equal_bounces(self):
        scenario, [expectation] = behaviour_scenario(templar(), self.entry())
        run.validate(scenario)
        model = expectation.model
        arms = model['ally_arm']['arms']

        def values_for(bounce_a: float, bounce_b: float) -> dict:
            return {model['before_label']: float(model['before_expected']),
                    model['after_label']: float(model['expected']),
                    arms[0]['before'][0]: 0.0, arms[0]['after'][0]: 1000.0,
                    arms[0]['count_before'][0]: 0.0, arms[0]['count_after'][0]: 1.0,
                    arms[1]['before'][0]: 0.0, arms[1]['after'][0]: bounce_a,
                    arms[1]['count_before'][0]: 0.0, arms[1]['count_after'][0]: 1.0,
                    arms[2]['before'][0]: 0.0, arms[2]['after'][0]: bounce_b,
                    arms[2]['count_before'][0]: 0.0, arms[2]['count_after'][0]: 1.0}

        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(values_for(900.0, 810.0)),
                                         expectation).status, 'ok')
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(values_for(810.0, 900.0)),
                                         expectation).status, 'ok')
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(values_for(855.0, 855.0)),
                                         expectation).status, 'alert')
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(values_for(1000.0, 1000.0)),
                                         expectation).status, 'alert')

    def test_malformed_sorted_ratios_are_refused(self):
        base = {'allies': 2, 'arms': [self.PRIMARY, self.BOUNCE_A, self.BOUNCE_B]}
        for bad in ([], [{**self.SORTED, 'numerators': [1]}], [{**self.SORTED, 'numerators': [1, 1]}],
                    [{**self.SORTED, 'numerators': [0, 1]}], [{**self.SORTED, 'expected': [0.81, 0.90]}],
                    [{**self.SORTED, 'expected': [0.90]}], [{**self.SORTED, 'tolerance': -0.01}]):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                parse({**base, 'sorted_ratios': bad})


if __name__ == '__main__':
    unittest.main()
