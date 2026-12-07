NAME = 'enemy_kill'
ORDER = 28
MAX_SETTLE_MS = 10000
KILL_WITHIN_MS = 10000
HONORLESS_TARGET = 2479


def parse(raw) -> int:
    if type(raw) is not int or not 0 < raw <= MAX_SETTLE_MS:
        raise ValueError(f'enemy_kill is the settle wait in ms after the trigger, 1..{MAX_SETTLE_MS}, not {raw!r}')
    return raw


def check(spec, settle_ms):
    if settle_ms is None:
        return
    if not spec.enemy_player_race or spec.enemy_casts or spec.helper_casts or spec.attack_swings \
            or spec.trigger_item is not None or spec.setup_only_after or spec.gate_timing != 'between' \
            or spec.cast_in_before:
        raise ValueError(f'{spec.spell} enemy_kill kills a second enemy player in the uncast before phase and the '
                         f'enemy player after the trigger cast: it needs enemy_player_race, cast_in_before false and '
                         f'a plain cast trigger, without enemy_casts, helper_casts, attack_swings, a trigger item, '
                         f'setup_only_after or gate_timing "start"')


def kill_steps(victim: str) -> list[dict]:
    from profile import CASTER
    return [{'action': 'set_aura', 'actor': victim, 'spell': HONORLESS_TARGET, 'stacks': 0},
            {'action': 'set_combat_avoidance', 'actor': CASTER, 'target': victim, 'dodge': 0, 'parry': 0},
            {'action': 'set_health', 'actor': victim, 'value': 1},
            {'action': 'attack', 'actor': CASTER, 'target': victim},
            {'action': 'assert', 'label': f'the caster kills {victim}', 'actor': victim, 'metric': 'alive',
             'equals': 0, 'within_ms': KILL_WITHIN_MS},
            {'action': 'stop_attack', 'actor': CASTER}]


def phase_steps(spec, settle_ms: int, after: bool) -> list[dict]:
    from behaviours import ENEMY_HELPER
    return [] if after else kill_steps(ENEMY_HELPER)


def after_trigger_steps(spec, settle_ms: int, after: bool) -> list[dict]:
    from behaviours import ENEMY_PLAYER
    if not after:
        return []
    return [{'action': 'wait', 'label': 'let the trigger reach the caster', 'ms': settle_ms}, *kill_steps(ENEMY_PLAYER)]


def fixtures(class_file: dict, spec, settle_ms: int, scenario: dict):
    from behaviours import ENEMY_HELPER, ENEMY_PLAYER
    from profile import player_fixture
    scenario['players'].append({**player_fixture(class_file), 'id': ENEMY_HELPER, 'race': spec.enemy_player_race})
    steps = scenario['steps']
    enemy_pvp = next(index for index, step in enumerate(steps)
                     if step['action'] == 'pvp' and step['actor'] == ENEMY_PLAYER)
    steps.insert(enemy_pvp + 1, {'action': 'pvp', 'actor': ENEMY_HELPER, 'enabled': True})
    scenario['contract'] += (f' The caster kills a second enemy player of the same race in the before phase and the '
                             f'enemy player {settle_ms} ms after the trigger cast: each victim loses Honorless '
                             f'Target {HONORLESS_TARGET}, has no dodge or parry, is set to 1 health and is meleed '
                             f'until it is dead (within {KILL_WITHIN_MS} ms), then the caster stops attacking.')
