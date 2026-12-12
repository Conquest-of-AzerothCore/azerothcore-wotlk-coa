from dataclasses import dataclass

NAME = 'enemy_cast_before_trigger'
ORDER = 31
KEYS = frozenset({'spell', 'lead_ms'})
PUSH_BACK = 0x02
ABORT_ON_DMG = 0x10
METRIC_EVIDENCE = {'cast_pushback_ms': 'event'}


@dataclass(frozen=True)
class EnemyCast:
    spell: int
    lead_ms: int


def parse(raw) -> EnemyCast:
    if not isinstance(raw, dict) or set(raw) != KEYS or any(
            isinstance(raw[key], bool) or not isinstance(raw[key], int) for key in KEYS) \
            or raw['spell'] < 1 or raw['lead_ms'] < 0:
        raise ValueError(f'{NAME} is {{"spell": id, "lead_ms": whole ms of at least 0}}, not {raw!r}')
    return EnemyCast(raw['spell'], raw['lead_ms'])


def check(spec, value):
    if value is None:
        return
    from behaviours import ENEMY_PLAYER
    if not spec.enemy_player_race or spec.target != ENEMY_PLAYER or spec.attack_swings \
            or spec.trigger_item is not None:
        raise ValueError(f'{spec.spell} {NAME} has the enemy player start a cast at the caster before the trigger, '
                         f'so it needs the enemy player as the target of a cast trigger')


def checked_spell(class_file: dict, value: EnemyCast) -> None:
    from pathlib import Path
    from profile import DBC_DIR
    from tooltip import Records
    from values import dataset, facts_of
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    flags = int(records.field('Spell', value.spell, 'InterruptFlags') or 0)
    cast_time = facts_of(records, value.spell).cast_time_ms
    if not flags & PUSH_BACK or flags & ABORT_ON_DMG or value.lead_ms >= cast_time:
        raise ValueError(f'{NAME} spell {value.spell} needs SPELL_INTERRUPT_FLAG_PUSH_BACK without ABORT_ON_DMG '
                         f'(InterruptFlags {flags}) and a cast time ({cast_time} ms) longer than lead_ms '
                         f'{value.lead_ms}')


def fixtures(class_file: dict, spec, value: EnemyCast, scenario: dict):
    from behaviours import ENEMY_PLAYER
    from profile import CASTER
    checked_spell(class_file, value)
    steps, learned = [], False
    for step in scenario['steps']:
        if step.get('action') == 'cast' and step.get('actor') == CASTER and step.get('spell') == spec.trigger_spell:
            if not learned:
                steps.append({'action': 'learn', 'actor': ENEMY_PLAYER, 'spell': value.spell})
                learned = True
            steps += [{'action': 'reset_cooldown', 'actor': ENEMY_PLAYER, 'spell': value.spell},
                      {'action': 'cast', 'actor': ENEMY_PLAYER, 'spell': value.spell, 'target': CASTER},
                      {'action': 'wait', 'label': f'{value.spell} cast lead', 'ms': value.lead_ms}]
        steps.append(step)
    if not learned:
        raise ValueError(f'{spec.spell} {NAME} finds no cast of {spec.trigger_spell}')
    scenario['steps'] = steps
    scenario['contract'] += (f' Right before each cast of {spec.trigger_spell} the enemy player starts casting '
                             f'{value.spell} at the caster and the trigger follows {value.lead_ms} ms into that cast, '
                             f'so the strike lands while the enemy casts.')


def model(spec, value: EnemyCast) -> dict:
    return {NAME: {'spell': value.spell, 'lead_ms': value.lead_ms}}
