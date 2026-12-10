import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun, base_verdict

ENTRY = {'spell': 806086, 'name': 'Muck Summoner (Rotling fuse)', 'kind': 'spawn_fuse', 'label_suffix': 'fuse',
         'quote': 'and explode after $807640t2 sec', 'talent': 806086, 'trigger_spell': 500237, 'entry': 50133,
         'fuse_spell': 500585, 'expected_ms': 5000, 'casts': 12, 'control_casts': 3, 'settle_ms': 7000}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SpawnFuseTests(unittest.TestCase):
    def judged(self, control=0.0, spawns=2.0, spawn=11836.0, fuse=16841.0, released=0.0):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), ENTRY)
        reads = expectation.model['reads']
        values = {reads['control spawns']: control, reads['spawns']: spawns, reads['first spawn']: spawn,
                  reads['first fuse']: fuse, reads['released']: released}
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_the_timeline_starts_before_the_control_and_the_talent_follows_it(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), ENTRY)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        start = next(index for index, step in enumerate(steps) if step['action'] == 'encounter_start')
        learn = next(index for index, step in enumerate(steps)
                     if step['action'] == 'learn' and step['spell'] == 806086)
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        self.assertLess(start, casts[0])
        self.assertEqual(len(casts), 15)
        self.assertEqual(sum(index < learn for index in casts), 3)

    def test_a_fuse_inside_the_band_passes_and_outside_alerts(self):
        self.assertEqual(self.judged().status, 'ok')
        self.assertEqual(self.judged(fuse=11836.0 + 5900.0).status, 'alert')

    def test_a_control_spawn_or_a_kept_mutant_alerts(self):
        self.assertEqual(self.judged(control=2.0).status, 'alert')
        self.assertEqual(self.judged(released=1.0).status, 'alert')

    def test_no_spawn_is_unmeasured_and_a_spawn_without_its_fuse_alerts(self):
        self.assertEqual(self.judged(spawns=0.0, spawn=float('nan'), fuse=float('nan')).status, 'unmeasured')
        self.assertEqual(self.judged(fuse=float('nan')).status, 'alert')

    def test_a_settle_shorter_than_the_fuse_is_refused(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), {**ENTRY, 'settle_ms': 5000})


DECAY = {'spell': 800910, 'name': 'Decay (Mushroom fuse)', 'kind': 'spawn_fuse', 'label_suffix': 'mushroom_fuse',
         'quote': 'and drop a Mushroom that will explode after 2 sec,', 'trigger_spell': 800910, 'entry': 506018,
         'fuse_spell': 504543, 'fuse_caster': 'owner', 'expected_ms': 2000, 'casts': 1, 'control_casts': 1,
         'settle_ms': 3500}
SPORE = {'spell': 572869, 'name': 'Spore (Mushroom after 10 sec)', 'kind': 'spawn_fuse', 'label_suffix': 'spore_delay',
         'quote': 'After $807153t1 sec,', 'trigger_spell': 572869, 'entry': 506018,
         'anchor': {'event': 'aura_applied', 'spell': 572869}, 'expected_ms': 10000, 'casts': 1, 'control_casts': 1,
         'settle_ms': 11500}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SpawnFuseFormTests(unittest.TestCase):
    def generated(self, entry: dict):
        return behaviour_scenario(load_fixture_class_file(23), entry)

    def judged(self, entry: dict, **values):
        _, [expectation] = self.generated(entry)
        reads = expectation.model['reads']
        merged = {'control spawns': 0.0, 'spawns': 1.0, 'first spawn': 4000.0, 'first fuse': 6010.0, 'released': 0.0,
                  'control anchors': 0.0, **values}
        return judge_behaviour(base_verdict(expectation), FakeRun({reads[mark]: merged[mark] for mark in reads}),
                               expectation)

    def test_a_talentless_entry_learns_its_trigger_between_the_arms_and_forces_nothing(self):
        scenario, _ = self.generated(DECAY)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        learn = next(index for index, step in enumerate(steps)
                     if step['action'] == 'learn' and step['spell'] == 800910)
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        self.assertEqual([index < learn for index in casts], [True, False])
        self.assertFalse(any(step['action'] == 'spell_mod_mutant' for step in steps))

    def test_an_owner_fuse_reads_the_casts_of_any_source(self):
        _, [expectation] = self.generated(DECAY)
        scenario, _ = self.generated(DECAY)
        fuse = next(step for step in scenario['steps'] if step.get('label') == expectation.model['reads']['first fuse'])
        self.assertEqual((fuse['event'], fuse['spell']), ('cast', 504543))
        self.assertNotIn('source_entry', fuse)
        creature, _ = self.generated(ENTRY)
        self.assertIn('source_entry', next(step for step in creature['steps']
                                           if step.get('label', '').endswith('first fuse')))

    def test_an_owner_fuse_inside_the_band_passes_and_a_doubled_or_instant_fuse_alerts(self):
        self.assertEqual(self.judged(DECAY).status, 'ok')
        self.assertEqual(self.judged(DECAY, **{'first fuse': 4000.0 + 4000.0}).status, 'alert')
        self.assertEqual(self.judged(DECAY, **{'first fuse': 4000.0}).status, 'alert')

    def test_an_anchor_judges_the_spawn_after_the_anchor_event(self):
        scenario, [expectation] = self.generated(SPORE)
        run.validate(scenario, run.SIMULATED_CLOCK)
        anchor = next(step for step in scenario['steps']
                      if step.get('label') == expectation.model['reads']['first fuse'])
        self.assertEqual((anchor['event'], anchor['spell']), ('aura_applied', 572869))
        ok = self.judged(SPORE, **{'first fuse': 1500.0, 'first spawn': 11520.0})
        self.assertEqual((ok.status, ok.measured), ('ok', 10020.0))
        self.assertEqual(self.judged(SPORE, **{'first fuse': 1500.0, 'first spawn': 12500.0}).status, 'alert')
        self.assertEqual(self.judged(SPORE, **{'first fuse': 1500.0, 'first spawn': 1500.0}).status, 'alert')

    def test_an_anchor_event_in_the_control_alerts_and_a_missing_one_alerts(self):
        self.assertEqual(self.judged(SPORE, **{'control anchors': 1.0}).status, 'alert')
        self.assertEqual(self.judged(SPORE, **{'first fuse': float('nan')}).status, 'alert')

    def test_a_fuse_spell_and_an_anchor_together_or_neither_are_refused(self):
        with self.assertRaises(ValueError):
            self.generated({**SPORE, 'fuse_spell': 504543})
        with self.assertRaises(ValueError):
            self.generated({key: value for key, value in DECAY.items() if key != 'fuse_spell'})
        with self.assertRaises(ValueError):
            self.generated({**DECAY, 'fuse_caster': 'pet'})
        with self.assertRaises(ValueError):
            self.generated({**SPORE, 'anchor': {'event': 'spawn', 'spell': 572869}})


KILL = {'spell': 504543, 'name': 'Mushroom (From Life Comes Death kill fuse)', 'kind': 'spawn_fuse',
        'label_suffix': 'kill_fuse', 'quote': 'that explodes after 2 sec', 'talent': 504855, 'trigger_spell': 500237,
        'entry': 506018, 'fuse_spell': 504543, 'fuse_caster': 'owner', 'expected_ms': 2000, 'casts': 1,
        'control_casts': 1, 'settle_ms': 4000, 'kill': True}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SpawnFuseKillTests(unittest.TestCase):
    def judged(self, **values):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), KILL)
        reads = expectation.model['reads']
        merged = {'control spawns': 0.0, 'spawns': 1.0, 'first spawn': 4000.0, 'first fuse': 6010.0, 'released': 0.0,
                  'control alive': 0.0, 'treatment alive': 0.0, **values}
        return judge_behaviour(base_verdict(expectation), FakeRun({reads[mark]: merged[mark] for mark in reads}),
                               expectation)

    def test_each_arm_kills_its_own_creature_and_a_bystander_stands_by_the_dummy(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), KILL)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        casts = [step for step in steps if step['action'] == 'cast']
        self.assertEqual([cast['target'] for cast in casts], ['fuse_control', 'dummy'])
        for cast in casts:
            index = steps.index(cast)
            self.assertIn({'action': 'set_health', 'actor': cast['target'], 'value': 1}, steps[index - 2:index])
        units = {unit['id']: unit for unit in scenario['creatures']}
        self.assertEqual(sorted(units), ['dummy', 'fuse_bystander', 'fuse_control'])
        self.assertEqual((units['fuse_bystander']['dx'], units['fuse_bystander']['dy']),
                         (units['dummy']['distance'] + 0.5, 0.0))
        self.assertIn('Kill arms', scenario['contract'])

    def test_a_fuse_after_two_kills_passes_and_a_surviving_creature_is_unmeasured(self):
        self.assertEqual(self.judged().status, 'ok')
        self.assertEqual(self.judged(**{'control alive': 1.0}).status, 'unmeasured')
        self.assertEqual(self.judged(**{'treatment alive': 1.0}).status, 'unmeasured')
        self.assertEqual(self.judged(**{'control spawns': 1.0}).status, 'alert')
        self.assertEqual(self.judged(**{'first fuse': 4000.0}).status, 'alert')

    def test_kill_arms_need_the_talent_and_one_cast_per_arm(self):
        for changes in ({'talent': None}, {'casts': 2}, {'control_casts': 2}, {'kill': 1}):
            entry = {key: value for key, value in {**KILL, **changes}.items() if value is not None}
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), entry)

    def test_without_kill_the_scenario_is_unchanged(self):
        plain = {key: value for key, value in KILL.items() if key != 'kill'}
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), plain)
        self.assertEqual([unit['id'] for unit in scenario['creatures']], ['dummy'])
        self.assertFalse(any(step['action'] == 'set_health' for step in scenario['steps']))
        self.assertNotIn('control alive', expectation.model['reads'])
