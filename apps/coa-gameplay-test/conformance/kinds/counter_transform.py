import re
from dataclasses import dataclass, replace
from pathlib import Path

from behaviours import (BEHAVIOUR_METRIC_DELTA, behaviour_entry, dummy_placement, dummy_placement_text, prose_rule,
                        waited_ms)
from hits import creature_fixture, timed
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records
from values import (FORCE_CRIT_RATINGS, FORCED_CRIT_RATING, GCD_WAIT_MS, TARGET, Expectation, dataset, facts_of,
                    required_aura_steps, required_target_health_steps)

KIND = 'counter_transform'
ORDER = 66

METRIC = 'counter_transform_casts'
TRANSFORMS = ('itself', 'next')
EVERY_NTH = re.compile(r'\bEvery (?P<count>\d+)(?:st|nd|rd|th)\b')
NEXT_WORDS = re.compile(r'\btransforms your next\b')
METRIC_READ = 'temporary_spell_replacement'
CONSUME_SETTLE_MS = 500
FORCE_HIT_RATINGS = {'melee': 'melee_hit_rating', 'spell': 'spell_hit_rating', 'ranged': 'ranged_hit_rating'}


@dataclass(frozen=True)
class CounterTransformSpec:
    spell: int
    name: str
    quote: str
    counted_spell: int
    replaced_spell: int
    replacement: int
    transforms: str
    force_crit: str | None
    dummy_distance: float | None
    label_suffix: str


def counter_transform_spec(entry: dict) -> CounterTransformSpec:
    spec = CounterTransformSpec(int(entry['spell']), entry['name'], entry['quote'], int(entry['counted_spell']),
                                int(entry['replaced_spell']), int(entry['replacement']), entry['transforms'],
                                entry.get('force_crit'),
                                None if entry.get('dummy_distance') is None else float(entry['dummy_distance']),
                                entry.get('label_suffix', KIND))
    if spec.transforms not in TRANSFORMS:
        raise ValueError(f'{spec.spell} counter_transform transforms is one of {TRANSFORMS}, not {spec.transforms!r}')
    if spec.force_crit is not None and spec.force_crit not in FORCE_CRIT_RATINGS:
        raise ValueError(f'{spec.spell} counter_transform force_crit is one of {sorted(FORCE_CRIT_RATINGS)}')
    return spec


def stated_count(spec: CounterTransformSpec) -> int:
    found = EVERY_NTH.findall(spec.quote)
    if len(found) != 1:
        raise ValueError(f'{spec.spell} counter_transform reads its count from one "Every Nth" token in the quote, '
                         f'found {len(found)}')
    if bool(NEXT_WORDS.search(spec.quote)) != (spec.transforms == 'next'):
        raise ValueError(f'{spec.spell} counter_transform transforms "next" exactly when the quote says "transforms '
                         f'your next"')
    count = int(found[0])
    if count < 2:
        raise ValueError(f'{spec.spell} counter_transform needs a count of at least 2, not {count}')
    return count


def read_label(spec: CounterTransformSpec, arm: str, index: int | str) -> str:
    return f'{spec.spell} {spec.label_suffix} {arm} {index}'


def cast_steps(records: Records, spell: int) -> list[dict]:
    facts = facts_of(records, spell)
    return ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spell}]
            + ([{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': facts.mana_cost}]
               if facts.mana_cost > 0 else [])
            + required_aura_steps(facts)
            + [{'action': 'cast', 'actor': CASTER, 'spell': spell, 'target': TARGET},
               {'action': 'wait', 'label': f'{KIND} global cooldown', 'ms': GCD_WAIT_MS}])


def fixture_text(records: Records, spec: CounterTransformSpec) -> str:
    auras = {}
    for spell in (spec.counted_spell, spec.replacement):
        facts = facts_of(records, spell)
        if facts.caster_aura_spell:
            auras.setdefault(spell, facts.caster_aura_spell)
    text = ''
    if auras:
        named = ', '.join(f'{aura} before each {spell}' for spell, aura in auras.items())
        text = (f' Precondition fixtures: the CasterAuraSpell of a cast is set on the caster with set_aura before '
                f'that cast ({named}), so the cast is not refused for its caster aura; that aura is not the subject '
                f'of any check.')
    health = target_health_steps(records, spec)
    if health:
        text += (f' The dummy is brought to {health[0]["pct"]}% of its health before the first counted cast '
                 f'({spec.counted_spell} TargetAuraState {facts_of(records, spec.counted_spell).target_aura_state}), '
                 f'so the counted casts are not refused for the target\'s health; that health is not the subject '
                 f'of any check.')
    return text


def target_health_steps(records: Records, spec: CounterTransformSpec) -> list[dict]:
    return required_target_health_steps(facts_of(records, spec.counted_spell))


def counter_transform_scenario(class_file: dict, spec: CounterTransformSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    count = stated_count(spec)
    transform_at = count - 1 if spec.transforms == 'itself' else count
    entry = behaviour_entry(records, spec.spell, spec.name, KIND, spec.quote, float(count))
    distance = dummy_placement(records, spec.spell, spec.dummy_distance, None)
    read = {'spell': spec.replaced_spell}
    learned = dict.fromkeys((spec.counted_spell, spec.replaced_spell))
    steps = (base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in learned]
             + target_health_steps(records, spec))
    reads, crits = {'control': [], 'treatment': []}, []
    for arm, casts in (('control', count), ('treatment', transform_at)):
        if arm == 'treatment':
            steps.append({'action': 'learn', 'actor': CASTER, 'spell': spec.spell})
        for index in range(1, casts + 1):
            reads[arm].append(read_label(spec, arm, index))
            steps += cast_steps(records, spec.counted_spell) + [measurement(reads[arm][-1], CASTER, METRIC_READ,
                                                                            **read)]
            if spec.force_crit:
                crits.append(read_label(spec, arm, f'{index} crits'))
                steps.append(measurement(crits[-1], CASTER, 'spell_damage_count', spell=spec.counted_spell,
                                         target=TARGET, critical=True))
    consumed = read_label(spec, 'consumed', 'after')
    steps += (cast_steps(records, spec.replacement)
              + [{'action': 'wait', 'label': f'{KIND} consume settle', 'ms': CONSUME_SETTLE_MS},
                 measurement(consumed, CASTER, METRIC_READ, **read)])
    player = player_fixture(class_file)
    if spec.force_crit:
        player = {**player, FORCE_CRIT_RATINGS[spec.force_crit]: FORCED_CRIT_RATING,
                  FORCE_HIT_RATINGS[spec.force_crit]: FORCED_CRIT_RATING}
    when = (f'after {transform_at} casts of {spec.counted_spell} the next one is itself {spec.replacement}: the '
            f'replacement of {spec.replaced_spell} reads {spec.replacement} after {transform_at} casts'
            if spec.transforms == 'itself' else
            f'the {count}th counted {spec.counted_spell} cast turns the next {spec.replaced_spell} into '
            f'{spec.replacement}, so its replacement reads {spec.replacement} after {count} casts')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour counter transform',
        'contract': (f'The count {count} is read from the quote ("Every {count}..."). Control: without {spec.spell}, '
                     f'{spec.counted_spell} is cast at the dummy {count} times; the temporary replacement of '
                     f'{spec.replaced_spell} must read {spec.replaced_spell} itself (none) after each. Treatment: '
                     f'{spec.spell} is learned; {when}, and none before. {spec.replacement} is then cast and the '
                     f'replacement must read none again (consumed).'
                     + (f' Every counted cast is a forced critical hit ({FORCE_CRIT_RATINGS[spec.force_crit]} and '
                        f'{FORCE_HIT_RATINGS[spec.force_crit]} {FORCED_CRIT_RATING}); the critical damage events '
                        f'of {spec.counted_spell} on the dummy are counted after each cast and must rise by one, '
                        f'or the run is unmeasured.' if spec.force_crit else '')
                     + fixture_text(records, spec) + dummy_placement_text(distance)),
        'players': [player],
        'creatures': [creature_fixture(class_file, distance)],
        'steps': steps}
    model = {'kind': KIND, 'metric': METRIC, 'quote': entry.quote, 'count': count, 'transform_at': transform_at,
             'replacement': spec.replacement, 'unreplaced': spec.replaced_spell, 'reads': reads, 'consumed': consumed,
             'crits': crits}
    expectation = Expectation(f'{spec.spell} {BEHAVIOUR_METRIC_DELTA} {spec.label_suffix}', BEHAVIOUR_METRIC_DELTA,
                              spec.spell, spec.counted_spell, None, str(count), prose_rule(entry.quote, spec.spell),
                              model)
    return timed(scenario, waited_ms(steps)), [expectation]


def counter_transform_verdict(base, run, model: dict):
    from compare import missing_measurement
    labels = [*model['reads']['control'], *model['reads']['treatment'], model['consumed'], *model.get('crits', [])]
    missing = next((label for label in labels if run.values.get(label) is None), None)
    if missing is not None:
        return replace(base, explanation=missing_measurement(run, missing))
    crits = [run.values[label] for label in model.get('crits', [])]
    if crits != [float(index) for index in range(1, len(crits) + 1)]:
        return replace(base, status='unmeasured', explanation=f'the forced critical hits did not land once per '
                                                              f'counted cast: cumulative {crits}')
    replacement, unreplaced = float(model['replacement']), float(model['unreplaced'])
    control = [run.values[label] for label in model['reads']['control']]
    treatment = [run.values[label] for label in model['reads']['treatment']]
    consumed = run.values[model['consumed']]
    first = next((index + 1 for index, value in enumerate(treatment) if value == replacement), None)
    expected = [unreplaced] * (len(treatment) - 1) + [replacement]
    text = (f'control replacements {control}; treatment replacements after each counted cast {treatment} (expected '
            f'{expected}, the transform after {model["transform_at"]} casts for "Every {model["count"]}"); after '
            f'casting {model["replacement"]} the replacement reads {consumed:g}')
    status = 'ok' if set(control) == {unreplaced} and treatment == expected and consumed == unreplaced else 'alert'
    return replace(base, status=status, measured=first, expected=float(model['transform_at']),
                   low=float(model['transform_at']), high=float(model['transform_at']), explanation=text)


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return counter_transform_scenario(class_file, counter_transform_spec(entry))


def label(entry: dict) -> list[str]:
    return [f"{entry['spell']} {BEHAVIOUR_METRIC_DELTA} {entry.get('label_suffix', KIND)}"]


JUDGES = {BEHAVIOUR_METRIC_DELTA: counter_transform_verdict}


METRIC_EVIDENCE = {METRIC: 'event'}
