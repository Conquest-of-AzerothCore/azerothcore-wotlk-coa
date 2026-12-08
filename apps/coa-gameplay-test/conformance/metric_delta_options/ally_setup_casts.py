from dataclasses import dataclass

NAME = 'ally_setup_casts'
ORDER = 25
DEFAULT_SETTLE_MS = 2000


@dataclass(frozen=True)
class AllySetupCasts:
    spells: tuple[int, ...]
    settle_ms: int
    learn: tuple[int, ...] = ()
    target: str | None = None
    auras: tuple[tuple[int, int], ...] = ()


def aura_stacks(value) -> bool:
    return isinstance(value, list) and all(
        isinstance(aura, list) and len(aura) == 2 and all(type(item) is int and item >= 1 for item in aura)
        for aura in value)


def spell_ids(value) -> bool:
    return isinstance(value, list) and all(type(spell) is int and spell >= 1 for spell in value)


def parse(raw) -> AllySetupCasts:
    from metric_delta_options.bind_owned import ID_PATTERN as OWNED_ID
    target = raw.get('target') if isinstance(raw, dict) else None
    spells = raw.get('spells') if isinstance(raw, dict) else None
    if not isinstance(raw, dict) or not {'spells'} <= set(raw) <= {'spells', 'settle_ms', 'learn', 'target', 'auras'} \
            or not aura_stacks(raw.get('auras', [])) \
            or ('target' in raw and not (isinstance(target, str) and OWNED_ID.match(target))) \
            or not spell_ids(spells) or not spells or not spell_ids(raw.get('learn', [])) \
            or type(raw.get('settle_ms', DEFAULT_SETTLE_MS)) is not int or raw.get('settle_ms', DEFAULT_SETTLE_MS) < 0:
        raise ValueError(f'ally_setup_casts is {{"spells": [spell ids], "learn"?: [spell ids], "settle_ms"?: ms from '
                         f'0, "target"?: the bind_owned id, "auras"?: [[spell, stacks]]}}, not {raw!r}')
    return AllySetupCasts(tuple(spells), raw.get('settle_ms', DEFAULT_SETTLE_MS), tuple(raw.get('learn', [])), target,
                          tuple(tuple(aura) for aura in raw.get('auras', [])))


def check(spec, casts):
    if casts is None:
        return
    from metric_delta_options.ally_arm import NAME as ALLY_ARM
    from metric_delta_options.ally_player import NAME as ALLY_PLAYER
    present = dict(spec.options)
    if spec.attack_swings or ALLY_ARM in present or ALLY_PLAYER in present:
        raise ValueError(f'{spec.spell} ally_setup_casts adds its own ally for a cast trigger, without attack_swings, '
                         f'ally_arm or ally_player')
    bound = present.get('bind_owned')
    if casts.target is not None and (bound is None or bound.unit != casts.target):
        raise ValueError(f'{spec.spell} ally_setup_casts target {casts.target} is the bind_owned creature of the entry')


def cast_label(spec, spell: int, index: int) -> str:
    from behaviours import metric_delta_label
    return f'{metric_delta_label(spec, "after")} ally_setup_cast {index} {spell} go'


def phase_steps(spec, casts: AllySetupCasts, after: bool) -> list[dict]:
    if not after:
        return []
    from profile import CASTER
    from values import ALLY
    at = ({'target': ALLY} if casts.target is None else
          {'target_owner': CASTER, 'target_owned_entry': dict(spec.options)['bind_owned'].entry})
    steps = [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': stacks, 'target': ALLY}
             for aura, stacks in casts.auras]
    for index, spell in enumerate(casts.spells):
        steps += [{'action': 'reset_cooldown', 'actor': ALLY, 'spell': spell},
                  {'action': 'cast', 'actor': ALLY, 'spell': spell, **at},
                  {'action': 'wait', 'label': f'{spell} cast by the ally settles', 'ms': casts.settle_ms},
                  {'action': 'assert', 'label': cast_label(spec, spell, index), 'actor': ALLY,
                   'metric': 'spell_go_count', 'spell': spell, 'equals': casts.spells[:index + 1].count(spell)}]
    return steps


def fixtures(class_file: dict, spec, casts: AllySetupCasts, scenario: dict):
    from pathlib import Path
    from classes import dataset
    from profile import CASTER, DBC_DIR, base_steps, player_fixture
    from tooltip import Records
    from values import ALLY, facts_of, pay_power_steps
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    scenario['players'].append({**player_fixture(class_file), 'id': ALLY})
    steps = scenario['steps']
    settled = len(base_steps(class_file))
    steps[settled:settled] = [{'action': 'group', 'actor': CASTER, 'target': ALLY}] + \
        [{'action': 'learn', 'actor': ALLY, 'spell': spell} for spell in dict.fromkeys((*casts.learn, *casts.spells))]
    prepared = []
    for step in steps:
        if step.get('action') == 'cast' and step.get('actor') == ALLY and step.get('spell') in casts.spells:
            facts = facts_of(records, step['spell'])
            if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
                prepared += pay_power_steps(facts.power_type, facts.mana_cost, ALLY)
        prepared.append(step)
    steps[:] = prepared
    learned = list(dict.fromkeys((*casts.learn, *casts.spells)))
    aimed, outcome = ('at itself', 'so the caster stands in what the ally made') if casts.target is None else (
        f'at the caster\'s creature {casts.target} (the harness target_owner and target_owned_entry)',
        'so another player\'s cast lands on the caster\'s creature')
    scenario['contract'] += (f' A grouped ally player of the caster\'s class stands at the shared spawn and learns '
                             f'{learned}; in the after phase only, before the trigger, it casts '
                             f'{list(casts.spells)} {aimed} for real ({casts.settle_ms} ms settle each, its '
                             f'SPELL_GO asserted), {outcome}; the before phase has no ally cast.')
    if casts.auras:
        scenario['contract'] += (f' Before those casts the ally is given {[list(aura) for aura in casts.auras]} (spell, '
                                 f'stacks) by the harness set_aura step.')


def model(spec, casts: AllySetupCasts) -> dict:
    return {NAME: {'spells': list(casts.spells), 'learn': list(casts.learn), 'settle_ms': casts.settle_ms,
                   **({} if casts.target is None else {'target': casts.target}),
                   **({'auras': [list(aura) for aura in casts.auras]} if casts.auras else {})}}
