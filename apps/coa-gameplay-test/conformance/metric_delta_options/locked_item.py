NAME = 'locked_item'
ORDER = 34


def parse(raw) -> dict:
    if not isinstance(raw, dict) or set(raw) != {'item'} or type(raw['item']) is not int or raw['item'] <= 0:
        raise ValueError(f'locked_item is {{"item": item id}}, the positive entry of a locked container, not {raw!r}')
    return dict(raw)


def check(spec, option):
    if option is None:
        return
    from profile import CASTER
    if spec.metric != 'loot_count' or not spec.trigger_only_after or spec.target != CASTER \
            or spec.trigger_item is not None or spec.attack_swings:
        raise ValueError(f'{spec.spell} locked_item opens its container before each loot_count read and casts '
                         f'{spec.trigger_spell} at it in the treatment phase only (trigger_only_after, caster '
                         f'target, no trigger_item or attack_swings)')


def phase_steps(spec, option: dict, after: bool) -> list[dict]:
    from profile import CASTER
    if after:
        return []
    return [{'action': 'add_item', 'actor': CASTER, 'item': option['item']}]


def is_trigger_cast(spec, step: dict) -> bool:
    from profile import CASTER
    return step.get('action') == 'cast' and step.get('actor') == CASTER and step.get('spell') == spec.trigger_spell


def fixtures(class_file: dict, spec, option: dict, scenario: dict):
    from behaviours import AFTER, BEFORE, metric_delta_label
    from profile import CASTER
    judged = {metric_delta_label(spec, BEFORE), metric_delta_label(spec, AFTER)}
    item = option['item']
    steps, casts, opens = [], 0, 0
    for step in scenario['steps']:
        if is_trigger_cast(spec, step):
            step = {**{key: value for key, value in step.items() if key != 'target'}, 'target_item': item}
            casts += 1
        if step.get('action') == 'assert' and step.get('label') in judged:
            steps.append({'action': 'open_item', 'label': f'open item {item} before {step["label"]}',
                          'actor': CASTER, 'item': item})
            opens += 1
        steps.append(step)
    if casts != 1 or opens != len(judged):
        raise ValueError(f'{spec.spell} locked_item needs one cast of {spec.trigger_spell} and both judged reads, '
                         f'finds {casts} casts and {opens} reads')
    scenario['steps'] = steps
    scenario['contract'] += (f' The caster is given the locked container {item} (the harness add_item step) at the '
                             f'start of the before phase; the treatment cast of {spec.trigger_spell} targets that item '
                             f'(target_item), and right before each judged loot_count read the caster opens it '
                             f'through the client open handler (open_item), which refuses a still-locked item.')
