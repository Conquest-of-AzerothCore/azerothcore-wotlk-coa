NAME = 'trigger_target_item'
ORDER = 36
METRIC_EVIDENCE = {'item_enchantment': 'state', 'item_enchantment_duration': 'state'}
STATE_PROMISES = {'item_enchantment': r'reinforc\w*|enchant\w*|engrav\w*', 'item_enchantment_duration': r'hours?|hr'}


def parse(raw) -> int:
    if isinstance(raw, bool) or not isinstance(raw, int) or raw < 1:
        raise ValueError(f'trigger_target_item is the entry of an item the caster carries, not {raw!r}')
    return raw


def check(spec, item):
    from values import CASTER
    if item is None:
        return
    if spec.trigger_item is not None or spec.attack_swings or spec.target != CASTER:
        raise ValueError(f'{spec.spell} trigger_target_item casts its trigger at an item of the caster, so it '
                         f'takes no trigger_item, no attack_swings and the caster as its target')


def trigger_cast(spec, item: int, step: dict) -> dict:
    return {**{key: value for key, value in step.items() if key != 'target'}, 'target_item': item}


def fixtures(class_file: dict, spec, item: int, scenario: dict):
    scenario['contract'] += (f' Every cast of {spec.trigger_spell} targets the carried item {item} (target_item) '
                             f'instead of a unit.')
