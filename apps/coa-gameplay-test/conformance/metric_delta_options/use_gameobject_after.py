from dataclasses import dataclass

NAME = 'use_gameobject_after'
ORDER = 33
MAX_USES = 50
KEYS = frozenset({'entry', 'uses', 'gap_ms', 'destroy_item', 'lead_ms', 'user', 'use_item', 'nearest', 'first'})
USERS = ('caster', 'ally')
ALLY_OPTIONS = frozenset({'grouped_ally', 'ally_player'})
FLAGS = ('nearest', 'first')
METRIC_EVIDENCE = {'owned_gameobject_count': 'event', 'gameobject_remaining_ms': 'state'}
STATE_PROMISES = {'gameobject_remaining_ms': r'lasts?|duration'}


@dataclass(frozen=True)
class GameObjectUses:
    entry: int
    uses: int
    gap_ms: int
    destroy_item: int | None
    lead_ms: int
    user: str = 'caster'
    use_item: tuple[int, int] | None = None
    nearest: bool = False
    first: bool = False


def parse_use_item(raw) -> tuple[int, int] | None:
    if raw is None:
        return None
    if not isinstance(raw, dict) or set(raw) != {'item', 'spell'} or any(type(raw[key]) is not int or raw[key] < 1
                                                                          for key in raw):
        raise ValueError(f'use_gameobject_after use_item is {{"item": id, "spell": id}}, not {raw!r}')
    return raw['item'], raw['spell']


def parse(raw) -> GameObjectUses:
    valid = (isinstance(raw, dict) and {'entry', 'uses', 'gap_ms'} <= set(raw) <= KEYS
             and all(type(raw[key]) is int for key in raw if key not in ('user', 'use_item', *FLAGS))
             and all(type(raw.get(key, False)) is bool for key in FLAGS) and raw['entry'] > 0
             and raw.get('user', 'caster') in USERS
             and 1 <= raw['uses'] <= MAX_USES and raw['gap_ms'] >= 0 and raw.get('destroy_item', 1) > 0
             and raw.get('lead_ms', 0) >= 0)
    if not valid:
        raise ValueError(f'use_gameobject_after is {{"entry": id, "uses": 1-{MAX_USES}, "gap_ms": n, optional '
                         f'"destroy_item": id, "lead_ms": n, "user": one of {USERS} and booleans {FLAGS}}}, not '
                         f'{raw!r}')
    use_item = parse_use_item(raw.get('use_item'))
    if use_item is not None and raw.get('destroy_item') == use_item[0]:
        raise ValueError(f'use_gameobject_after use_item {use_item[0]} is the item destroy_item destroys, so nothing '
                         f'would be left to use')
    return GameObjectUses(raw['entry'], raw['uses'], raw['gap_ms'], raw.get('destroy_item'),
                          raw.get('lead_ms', raw['gap_ms']), raw.get('user', 'caster'), use_item,
                          raw.get('nearest', False), raw.get('first', False))


def check(spec, uses):
    if uses is None:
        return
    if not spec.trigger_only_after:
        raise ValueError(f'{spec.spell} use_gameobject_after uses the object the treatment cast creates, so the '
                         f'control phase casts nothing (trigger_only_after)')
    arm = dict(spec.options).get('ally_arm')
    if uses.user != 'caster' and not ALLY_OPTIONS & set(dict(spec.options)) and (arm is None or not arm.allies):
        raise ValueError(f'{spec.spell} use_gameobject_after has the ally use an object of the caster, so it needs '
                         f'one of {sorted(ALLY_OPTIONS)} or an ally_arm ally')


def after_trigger_first(uses: GameObjectUses) -> bool:
    return uses.first


def after_trigger_steps(spec, uses: GameObjectUses, after: bool) -> list[dict]:
    from profile import CASTER
    if not after:
        return []
    steps = []
    owner = {} if uses.user == CASTER else {'owner': CASTER}
    nearest = {'nearest': True} if uses.nearest else {}
    for index in range(uses.uses):
        steps += [{'action': 'wait', 'label': f'before use {index + 1} of {uses.entry}',
                   'ms': uses.lead_ms if index == 0 else uses.gap_ms},
                  {'action': 'use_gameobject', 'label': f'use {index + 1} of {uses.entry}', 'actor': uses.user,
                   'entry': uses.entry, **owner, **nearest}]
        if uses.destroy_item is not None:
            steps += [{'action': 'wait', 'label': f'after use {index + 1} of {uses.entry}', 'ms': uses.gap_ms},
                      {'action': 'destroy_item', 'actor': uses.user, 'item': uses.destroy_item}]
    if uses.use_item is not None:
        item, spell = uses.use_item
        steps += [{'action': 'wait', 'label': f'before using item {item}', 'ms': uses.gap_ms},
                  {'action': 'use_item', 'actor': uses.user, 'item': item, 'spell': spell}]
    return steps


def fixtures(class_file: dict, spec, uses: GameObjectUses, scenario: dict):
    destroyed = (f', each item {uses.destroy_item} it gives destroyed {uses.gap_ms} ms later so the bags never '
                 f'fill' if uses.destroy_item is not None else '')
    user = 'the caster uses its own' if uses.user == 'caster' else 'the ally uses the caster\'s'
    scenario['contract'] += (f' After the treatment cast {user} gameobject {uses.entry} '
                             f'{uses.uses} times through the client use handler (use_gameobject), the first '
                             f'{uses.lead_ms} ms after the cast and the others {uses.gap_ms} ms apart{destroyed}.')
    if uses.nearest:
        scenario['contract'] += (f' Each use picks the object of entry {uses.entry} nearest to the user, so one of '
                                 f'several owned objects can be used (use_gameobject nearest).')
    if uses.first:
        scenario['contract'] += (' The uses come right after the treatment cast, ahead of the other options\' '
                                 'after-trigger steps.')
    if uses.use_item is not None:
        who = 'The caster' if uses.user == 'caster' else 'The ally'
        scenario['contract'] += (f' {who} then uses item {uses.use_item[0]} (use_item, spell {uses.use_item[1]}) '
                                 f'{uses.gap_ms} ms after the last use, so the item comes from the object and its '
                                 f'spell lands on the user.')
