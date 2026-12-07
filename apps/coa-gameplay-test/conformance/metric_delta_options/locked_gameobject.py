NAME = 'locked_gameobject'
ORDER = 34
SETTLE_MS = 500
STATE_METRIC = 'nearby_gameobject_state'
METRIC_EVIDENCE = {STATE_METRIC: 'state'}
STATE_PROMISES = {STATE_METRIC: r'doors?|open\w*(?: \w+){0,2} locked'}
METRICS = (STATE_METRIC, 'loot_count')


def parse(raw) -> dict:
    if not isinstance(raw, dict) or set(raw) != {'entry', 'distance'} or type(raw['entry']) is not int \
            or raw['entry'] <= 0 or type(raw['distance']) not in (int, float) or not 0 < raw['distance'] <= 10:
        raise ValueError(f'locked_gameobject is {{"entry": gameobject entry, "distance": yards in (0, 10]}}, the '
                         f'positive entry of a locked door or chest summoned in front of the caster, not {raw!r}')
    return dict(raw)


def check(spec, option):
    if option is None:
        return
    from profile import CASTER
    if spec.metric not in METRICS or not spec.trigger_only_after or spec.target != CASTER \
            or spec.trigger_item is not None or spec.attack_swings or 'locked_item' in dict(spec.options):
        raise ValueError(f'{spec.spell} locked_gameobject reads {" or ".join(METRICS)} around one cast of '
                         f'{spec.trigger_spell} at the summoned object in the treatment phase only '
                         f'(trigger_only_after, caster target, no trigger_item, attack_swings or locked_item)')
    if spec.metric == STATE_METRIC and dict(spec.fields) != {'entry': option['entry']}:
        raise ValueError(f'{spec.spell} locked_gameobject reads the state of the summoned object, so fields is '
                         f'{{"entry": {option["entry"]}}}, not {spec.fields!r}')


def phase_steps(spec, option: dict, after: bool) -> list[dict]:
    from profile import CASTER
    if after:
        return []
    return [{'action': 'summon_gameobject', 'actor': CASTER, 'entry': option['entry'],
             'distance': float(option['distance'])},
            {'action': 'wait', 'label': f'let gameobject {option["entry"]} spawn', 'ms': SETTLE_MS}]


def is_trigger_cast(spec, step: dict) -> bool:
    from profile import CASTER
    return step.get('action') == 'cast' and step.get('actor') == CASTER and step.get('spell') == spec.trigger_spell


def fixtures(class_file: dict, spec, option: dict, scenario: dict):
    entry = option['entry']
    steps, casts = [], 0
    for step in scenario['steps']:
        if is_trigger_cast(spec, step):
            step = {**{key: value for key, value in step.items() if key != 'target'}, 'target_gameobject': entry}
            casts += 1
        steps.append(step)
    if casts != 1:
        raise ValueError(f'{spec.spell} locked_gameobject needs one cast of {spec.trigger_spell}, finds {casts}')
    scenario['steps'] = steps
    scenario['contract'] += (f' The caster summons the locked gameobject {entry} {option["distance"]:g} yards in '
                             f'front of itself (the harness summon_gameobject step) at the start of the before '
                             f'phase and waits {SETTLE_MS} ms; the treatment cast of {spec.trigger_spell} targets '
                             f'that object (target_gameobject), so the uncast control reads it still locked.')
