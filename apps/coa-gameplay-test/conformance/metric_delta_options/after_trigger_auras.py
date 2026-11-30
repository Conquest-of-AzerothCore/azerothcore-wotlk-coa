NAME = 'after_trigger_auras'
ORDER = 29
UNITS = ('caster', 'dummy')


def parse(raw) -> tuple[tuple[int, int, str, str], ...]:
    if not isinstance(raw, list) or not raw or any(
            not isinstance(aura, list) or len(aura) != 4 or type(aura[0]) is not int or aura[0] < 1
            or type(aura[1]) is not int or aura[1] < 0 or aura[2] not in UNITS or aura[3] not in UNITS
            for aura in raw):
        raise ValueError(f'after_trigger_auras is a non-empty list of [spell, stacks from 0, on, by] with on and by '
                         f'one of {UNITS}, not {raw!r}')
    if len({(aura[0], aura[2]) for aura in raw}) != len(raw):
        raise ValueError(f'after_trigger_auras names a spell twice on one unit: {raw!r}')
    return tuple((aura[0], aura[1], aura[2], aura[3]) for aura in raw)


def check(spec, auras):
    if auras is None:
        return
    if spec.attack_swings:
        raise ValueError(f'{spec.spell} after_trigger_auras follows a cast trigger, not attack_swings')


def after_trigger_steps(spec, auras, after: bool) -> list[dict]:
    from behaviours import phase_aura_step
    return [phase_aura_step(aura) for aura in auras]


def fixtures(class_file: dict, spec, auras, scenario: dict):
    from behaviours import TARGET
    from hits import creature_fixture
    creatures = scenario.setdefault('creatures', [])
    if any(TARGET in aura[2:] for aura in auras) and not any(creature['id'] == TARGET for creature in creatures):
        creatures.insert(0, creature_fixture(class_file))
    scenario['contract'] += (' Right after the trigger cast of each phase that casts it, before the wait, a fixture '
                             'sets '
                             + ', '.join(f'aura {spell} on the {on} by the {by} to {stacks} stacks'
                                         for spell, stacks, on, by in auras)
                             + ': no cast step, so nothing the caster casts is involved.')


def model(spec, auras) -> dict:
    return {NAME: [list(aura) for aura in auras]}
