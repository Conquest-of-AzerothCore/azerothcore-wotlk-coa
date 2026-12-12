import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

SITE = {'map': 0, 'x': -9458.0, 'y': 42.0, 'z': 55.5, 'o': 0.0,
        'source': 'Elwynn Forest location of apps/coa-gameplay-test/scenarios/innkeeper-hearthstone-5671.json'}
BINDER = {'entry': 295, 'source': 'Innkeeper Farley'}


def inn_entry(**changes) -> dict:
    return {'spell': 583403, 'name': 'Temporal Return to an inn made home', 'kind': 'metric_delta',
            'variant': 'inn_return', 'label_suffix': 'inn_return',
            'quote': 'You may speak to an Innkeeper in a different place to change your home location.',
            'trigger_spell': 583403, 'target': 'caster', 'cast_power': 1376, 'metric': 'position_x', 'fields': {},
            'before_expected': -8949.95, 'expected': -9458.0, 'tolerance': 10, 'wait_ms': 3500, 'expire_ms': 500,
            'cast_in_before': True, 'teleport_site': SITE, 'binder_activate': BINDER, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class BinderActivateTests(unittest.TestCase):
    def judged(self, start_before: float, start_after: float, before: float = -8949.95, after: float = -9458.0):
        _, [expectation] = behaviour_scenario(load_class_file(22), inn_entry())
        values = {'583403 binder_activate start x before': start_before, '583403 position_x before': before,
                  '583403 binder_activate start x after': start_after, '583403 position_x after': after}
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_the_innkeeper_is_summoned_at_the_site_and_bound_in_the_after_phase_only(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(22), inn_entry())
        run.validate(scenario)
        steps = scenario['steps']
        summon = next(index for index, step in enumerate(steps) if step['action'] == 'summon')
        self.assertEqual(steps[summon - 1]['label'], 'teleport site settle')
        self.assertEqual(steps[summon], {'action': 'summon', 'actor': 'caster', 'as': 'innkeeper', 'entry': 295})
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        binds = [index for index, step in enumerate(steps) if step['action'] == 'binder_activate']
        self.assertEqual(len(casts), 2)
        self.assertEqual(len(binds), 1)
        self.assertLess(casts[0], binds[0])
        self.assertLess(binds[0], casts[1])
        self.assertEqual(sum(step['action'] == 'relocate' for step in steps), 4)
        self.assertEqual(expectation.model['binder_activate']['away_yd'], 40)

    def test_a_cast_that_moved_the_caster_keeps_the_status_and_one_that_did_not_alerts(self):
        self.assertEqual(self.judged(-9498.0, -9498.0).status, 'ok')
        self.assertEqual(self.judged(-9498.0, -9458.0).status, 'alert')

    def test_the_option_needs_a_site_a_self_cast_in_both_phases_and_a_home_teleport(self):
        bad = [inn_entry(teleport_site=None), inn_entry(cast_in_before=False), inn_entry(metric='position_y'),
               inn_entry(binder_activate={'entry': 295}), inn_entry(binder_activate={**BINDER, 'entry': 0}),
               inn_entry(trigger_spell=807949)]
        for entry in bad:
            with self.subTest(entry=entry), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(22), entry)

    def test_without_the_option_no_innkeeper_or_bind_is_added(self):
        plain = {key: value for key, value in inn_entry().items() if key != 'binder_activate'}
        scenario, [expectation] = behaviour_scenario(load_class_file(22), plain)
        self.assertFalse(any(step['action'] in ('summon', 'binder_activate', 'relocate')
                             for step in scenario['steps']))
        self.assertNotIn('binder_activate', expectation.model)


if __name__ == '__main__':
    unittest.main()
