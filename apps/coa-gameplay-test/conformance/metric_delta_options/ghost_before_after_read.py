NAME = 'ghost_before_after_read'
ORDER = 50
RELEASE_SETTLE_MS = 1000


def parse(raw) -> bool:
    if raw is not True:
        raise ValueError(f'ghost_before_after_read is true or absent, not {raw!r}')
    return True


def check(spec, ghost):
    if not ghost:
        return
    from profile import CASTER
    if spec.measure_actor != CASTER or spec.fields.get('target') not in (None, CASTER):
        raise ValueError(f'{spec.spell} ghost_before_after_read reads the released caster itself: the repop moves it '
                         f'away from every fixture')
    late = [name for name, value in (('attack_swings', spec.attack_swings), ('expiry_wait_ms', spec.expiry_wait_ms),
                                     ('forced_chance', spec.forced_chance), ('game_time', spec.game_time),
                                     ('enemy_casts', spec.enemy_casts), ('helper_casts', spec.helper_casts),
                                     ('target_casts', spec.target_casts),
                                     ('target_health_after', spec.target_health_after))
            if value]
    if late:
        raise ValueError(f'{spec.spell} ghost_before_after_read ends the scenario on the released caster, so it takes '
                         f'no step after the after phase\'s trigger that needs the caster alive or in place: {late}')


def after_trigger_steps(spec, ghost: bool, after: bool) -> list[dict]:
    from profile import CASTER
    if not after:
        return []
    return [{'action': 'die', 'label': 'the caster dies before the after reading', 'actor': CASTER},
            {'action': 'release_spirit', 'label': 'the caster releases its spirit', 'actor': CASTER},
            {'action': 'wait', 'label': 'let the released spirit settle', 'ms': RELEASE_SETTLE_MS}]


def fixtures(class_file: dict, spec, ghost: bool, scenario: dict):
    scenario['contract'] += (f' After the after phase\'s trigger cast the caster dies (self damage) and releases its '
                             f'spirit (native CMSG_REPOP_REQUEST, a ghost afterwards), {RELEASE_SETTLE_MS} ms before '
                             f'the after wait; the before reading is of the living caster. The repop moves the ghost '
                             f'to a graveyard, so the after reading is the last step and reads the caster only.')
