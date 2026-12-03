NAME = 'probe_auras'
ORDER = 29
UNITS = ('caster', 'dummy')
JUDGED_MOMENTS = ('before', 'after')
MAX_WAIT_MS = 30000


def parse(raw) -> dict:
    if not isinstance(raw, dict) or set(raw) != {'auras', 'wait_ms'} or type(raw['wait_ms']) is not int \
            or not 0 < raw['wait_ms'] <= MAX_WAIT_MS or not isinstance(raw['auras'], list) or not raw['auras'] \
            or any(not isinstance(aura, list) or len(aura) != 4 or type(aura[0]) is not int or aura[0] < 1
                   or type(aura[1]) is not int or aura[1] < 1 or aura[2] not in UNITS or aura[3] not in UNITS
                   for aura in raw['auras']):
        raise ValueError(f'probe_auras is {{"auras": [[spell, stacks from 1, on, by], ...], "wait_ms": 1 to '
                         f'{MAX_WAIT_MS}}} with on and by one of {UNITS}, not {raw!r}')
    if len({(aura[0], aura[2]) for aura in raw['auras']}) != len(raw['auras']):
        raise ValueError(f'probe_auras names a spell twice on one unit: {raw!r}')
    return {'auras': tuple(tuple(aura) for aura in raw['auras']), 'wait_ms': raw['wait_ms']}


def check(spec, probe):
    if probe is None:
        return
    if spec.attack_swings or spec.gate_timing != 'between' or spec.expiry_wait_ms is not None:
        raise ValueError(f'{spec.spell} probe_auras probes each plain phase at its trigger point, so it needs a cast '
                         f'trigger, the default gate timing and no expiry read')
    if 'after_trigger_auras' in dict(spec.options):
        raise ValueError(f'{spec.spell} probe_auras and after_trigger_auras both set auras after the trigger cast')


def uncast_before(spec) -> bool:
    return spec.trigger_only_after or not spec.cast_in_before


def probe_steps(probe: dict) -> list[dict]:
    from behaviours import phase_aura_step
    return [{**phase_aura_step(aura), 'refusable': True} for aura in probe['auras']] + [
        {'action': 'wait', 'label': 'let the probe auras act', 'ms': probe['wait_ms']}]


def phase_steps(spec, probe: dict, after: bool) -> list[dict]:
    return [] if after or not uncast_before(spec) else probe_steps(probe)


def after_trigger_steps(spec, probe: dict, after: bool) -> list[dict]:
    return [] if not after and uncast_before(spec) else probe_steps(probe)


def fixtures(class_file: dict, spec, probe: dict, scenario: dict):
    from behaviours import TARGET, metric_delta_label, phase_aura_step
    from hits import creature_fixture
    creatures = scenario.setdefault('creatures', [])
    if any(TARGET in aura[2:] for aura in probe['auras']) and not any(creature['id'] == TARGET
                                                                       for creature in creatures):
        creatures.insert(0, creature_fixture(class_file))
    judged = {metric_delta_label(spec, moment) for moment in JUDGED_MOMENTS}
    removed = [phase_aura_step((spell, 0, on, by)) for spell, _, on, by in probe['auras']]
    steps = []
    for step in scenario['steps']:
        steps.append(step)
        if step.get('action') == 'assert' and step.get('label') in judged:
            steps += [dict(removal) for removal in removed]
    scenario['steps'] = steps
    scenario['contract'] += (' At the trigger point of each phase (right after the trigger cast, or where the cast '
                             'would be in a phase that does not cast it) a probe fixture sets '
                             + ', '.join(f'aura {spell} on the {on} by the {by} to {stacks} stacks'
                                         for spell, stacks, on, by in probe['auras'])
                             + f' and waits {probe["wait_ms"]} ms; right after each judged reading the probe auras '
                               f'are removed, so no probe acts in the next phase.')


def model(spec, probe: dict) -> dict:
    return {NAME: {'auras': [list(aura) for aura in probe['auras']], 'wait_ms': probe['wait_ms']}}
