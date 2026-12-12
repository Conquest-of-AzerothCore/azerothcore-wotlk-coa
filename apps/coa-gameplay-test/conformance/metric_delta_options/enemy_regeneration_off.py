NAME = 'enemy_regeneration_off'
ORDER = 52


def parse(raw) -> bool:
    if raw is not True:
        raise ValueError(f'enemy_regeneration_off is true, not {raw!r}')
    return True


def check(spec, value: bool | None):
    if value and not spec.enemy_player_race:
        raise ValueError(f'{spec.spell} enemy_regeneration_off needs an enemy player (enemy_player_race)')


def fixtures(class_file: dict, spec, value: bool, scenario: dict):
    from behaviours import ENEMY_PLAYER
    enemy = next(player for player in scenario['players'] if player.get('id') == ENEMY_PLAYER)
    enemy['allow_regeneration'] = False
    scenario['contract'] += (' The enemy player does not regenerate (allow_regeneration false), so a power or health '
                             'it loses stays lost until the reading.')
