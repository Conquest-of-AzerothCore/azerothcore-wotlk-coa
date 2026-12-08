NAME = 'enemy_power'
ORDER = 27
MAX_POWER_TYPE = 6


def parse(raw) -> tuple[int, int]:
    if not isinstance(raw, list) or len(raw) != 2 or not all(type(value) is int for value in raw) \
            or not 0 <= raw[0] <= MAX_POWER_TYPE or raw[1] <= 0:
        raise ValueError(f'enemy_power is [power type 0..{MAX_POWER_TYPE}, positive value], not {raw!r}')
    return raw[0], raw[1]


def check(spec, value):
    if value is None:
        return
    if not spec.enemy_player_race or not spec.enemy_casts:
        raise ValueError(f'{spec.spell} enemy_power sets the power of the enemy player before its enemy_casts: it '
                         f'needs enemy_player_race and enemy_casts')
    if 'enemy_regeneration_off' not in dict(spec.options):
        raise ValueError(f'{spec.spell} enemy_power needs enemy_regeneration_off, so the set power stays until the '
                         f'enemy casts')


def phase_steps(spec, value: tuple[int, int], after: bool) -> list[dict]:
    from behaviours import ENEMY_PLAYER
    power, amount = value
    return [{'action': 'set_power', 'actor': ENEMY_PLAYER, 'power': power, 'value': amount}]


def fixtures(class_file: dict, spec, value: tuple[int, int], scenario: dict):
    power, amount = value
    scenario['contract'] += (f' At the start of each phase the enemy player\'s power {power} is set to {amount} (the '
                             f'harness set_power fixture), so its reading after enemy_casts is {amount} less what '
                             f'those casts spent.')
