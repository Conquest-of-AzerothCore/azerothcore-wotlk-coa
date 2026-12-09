from dataclasses import dataclass, replace
from pathlib import Path
import struct

from behaviours import (BEHAVIOUR_CAST_COMBAT, CAST_COMBAT_RESURRECT_RESPONSE_OPCODE, CAST_COMBAT_RESURRECT_SETTLE_MS,
                        CAST_COMBAT_SETTLE_MS, CAST_GATE_WAIT_MS, RESURRECT_EFFECTS, behaviour_entry, prose_rule,
                        required_aura_steps, waited_ms)
from hits import base_mana_steps, creature_fixture, timed
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records, Unreadable
from values import ALLY, CAST_MARGIN_MS, TARGET, Expectation, dataset, facts_of

KIND = 'peaceful_resurrect'
ORDER = 47

EFFECT_RESURRECT = 18
EFFECT_RESURRECT_NEW = 113
MIN_COA_CLASS = 12
MAX_COA_CLASS = 32
NOT_IN_COMBAT_ONLY_PEACEFUL = 0x10000000
ALLOW_CAST_WHILE_DEAD = 0x00800000
DEAD_CLAIM = 'dead'
DEAD_READINGS = ('alive_fighting', 'caster_alive_dead', 'combat_dead', 'cast_failure_dead', 'alive_dead')
SPELL_FAILED_AFFECTING_COMBAT = 1
NO_CAST_FAILURE = 0
READINGS = ('alive_unoffered', 'combat_peaceful', 'cast_failure_peaceful', 'alive_peaceful', 'health_peaceful',
            'mana_peaceful', 'combat_fighting', 'cast_failure_fighting', 'alive_fighting')
PERCENT_READINGS = ('max_health_peaceful', 'max_power_peaceful')
AURA_CLAIM = 'aura'
AURA_READINGS = ('aura_peaceful', 'aura_amount_peaceful')
AURA_DURATION_READING = 'aura_duration_peaceful'
EFFECT_APPLY_AURA = 6
FRIENDLY_TARGETS = frozenset({21, 57})
CLAIM_READINGS = {'health': ('alive_unoffered', 'cast_failure_peaceful', 'alive_peaceful', 'health_peaceful'),
                  'mana': ('alive_unoffered', 'cast_failure_peaceful', 'alive_peaceful', 'mana_peaceful'),
                  AURA_CLAIM: ('alive_unoffered', 'cast_failure_peaceful', 'alive_peaceful', *AURA_READINGS),
                  'refusal': ('combat_peaceful', 'cast_failure_peaceful', 'alive_peaceful', 'combat_fighting',
                              'alive_fighting', 'cast_failure_fighting'),
                  DEAD_CLAIM: DEAD_READINGS}
PERCENT_MAX_READING = {'health': ('health_peaceful', 'max_health_peaceful'),
                       'mana': ('mana_peaceful', 'max_power_peaceful')}
PRECONDITIONS = {'combat_peaceful': 0, 'combat_fighting': 1, 'caster_alive_dead': 0, 'combat_dead': 0}
COUNT_CLAIM = 'count'
MAX_DEAD_ALLIES = 6
OUTSIDE_MARGIN_YD = 3.0
MAX_OUTSIDE_YD = 20.0


@dataclass(frozen=True)
class PeacefulResurrectSpec:
    spell: int
    name: str
    quote: str
    claims: tuple[tuple[str, str], ...]
    label_suffix: str
    combat_cast: int | None = None
    ally_class: int | None = None
    clamp_percent: bool = False
    aura_effect: int | None = None
    dead_allies: int | None = None
    outside_yd: float | None = None


def peaceful_resurrect_spec(entry: dict) -> PeacefulResurrectSpec:
    claims = tuple((raw['claim'], raw.get('quote', entry['quote'])) for raw in entry['claims'])
    ally_class = entry.get('ally_class')
    if ally_class is not None and (type(ally_class) is not int or not MIN_COA_CLASS <= ally_class <= MAX_COA_CLASS):
        raise ValueError(f'{entry["spell"]} {KIND} ally_class must be a CoA class ({MIN_COA_CLASS}..{MAX_COA_CLASS}), '
                         f'not {ally_class!r}')
    clamp_percent = entry.get('clamp_percent', False)
    if type(clamp_percent) is not bool:
        raise ValueError(f'{entry["spell"]} {KIND} clamp_percent must be bool, not {clamp_percent!r}')
    aura_effect = entry.get('aura_effect')
    dead_allies, outside_yd = entry.get('dead_allies'), entry.get('outside_yd')
    spec = PeacefulResurrectSpec(entry['spell'], entry['name'], entry['quote'], claims,
                                 entry.get('label_suffix', 'peaceful'), entry.get('combat_cast'), ally_class,
                                 clamp_percent, aura_effect, dead_allies, outside_yd)
    names = [claim for claim, _ in spec.claims]
    if not names or len(set(names)) != len(names) or not set(names) <= {*CLAIM_READINGS, COUNT_CLAIM}:
        raise ValueError(f'{spec.spell} {KIND} needs distinct claims from {sorted({*CLAIM_READINGS, COUNT_CLAIM})}')
    if (COUNT_CLAIM in names) != (dead_allies is not None):
        raise ValueError(f'{spec.spell} {KIND} names dead_allies exactly when it lists the {COUNT_CLAIM!r} claim')
    if dead_allies is not None and (type(dead_allies) is not int or not 2 <= dead_allies <= MAX_DEAD_ALLIES):
        raise ValueError(f'{spec.spell} {KIND} dead_allies is 2..{MAX_DEAD_ALLIES} dead allies at the caster, '
                         f'not {dead_allies!r}')
    if outside_yd is not None and (dead_allies is None or isinstance(outside_yd, bool)
                                   or not isinstance(outside_yd, (int, float))
                                   or not 0 < outside_yd <= MAX_OUTSIDE_YD):
        raise ValueError(f'{spec.spell} {KIND} outside_yd goes with dead_allies and is over 0 and at most '
                         f'{MAX_OUTSIDE_YD:g} yd, not {outside_yd!r}')
    if (AURA_CLAIM in names) != ('aura_effect' in entry):
        raise ValueError(f'{spec.spell} {KIND} names aura_effect exactly when it lists the {AURA_CLAIM!r} claim')
    if aura_effect is not None and (type(aura_effect) is not int or not 0 <= aura_effect <= 2):
        raise ValueError(f'{spec.spell} {KIND} aura_effect must be an effect index 0..2, not {aura_effect!r}')
    return spec


def claim_label(spell: int, label_suffix: str, claim: str) -> str:
    return f'{spell} {BEHAVIOUR_CAST_COMBAT} {label_suffix} {claim}'


def resurrect_effect(records: Records, spell: int) -> tuple[int, int, int]:
    effect = next((index for index in range(3)
                   if records.field('Spell', spell, f'Effect[{index}]') in RESURRECT_EFFECTS), None)
    if effect is None:
        raise ValueError(f'{spell} {KIND} needs a SPELL_EFFECT_RESURRECT effect')
    effect_id = int(records.field('Spell', spell, f'Effect[{effect}]'))
    points = (int(records.field('Spell', spell, f'EffectBasePoints[{effect}]'))
              + int(records.field('Spell', spell, f'EffectDieSides[{effect}]') or 0))
    return effect_id, points, int(records.field('Spell', spell, f'EffectMiscValue[{effect}]'))


def resurrect_amounts(records: Records, spell: int) -> tuple[int, int]:
    _, health, mana = resurrect_effect(records, spell)
    return health, mana


def float32(value: float) -> float:
    return struct.unpack('<f', struct.pack('<f', value))[0]


def pct_expected(maximum: float, percent: int) -> int:
    return int(float32(float32(float32(maximum) * float32(float(percent))) / float32(100.0)))


def aura_amount(records: Records, spell: int, effect: int, level: int) -> float:
    if (records.field('Spell', spell, f'Effect[{effect}]') != EFFECT_APPLY_AURA
            or not records.field('Spell', spell, f'EffectApplyAuraName[{effect}]')
            or records.field('Spell', spell, f'EffectImplicitTargetA[{effect}]') not in FRIENDLY_TARGETS):
        raise ValueError(f'{spell} {KIND} aura_effect {effect} is no SPELL_EFFECT_APPLY_AURA on the friendly target')
    try:
        points = records.single_value(spell, effect, level)
    except Unreadable:
        raise ValueError(f'{spell} {KIND} aura_effect {effect} rolls its points; the aura claim reads a fixed amount')
    return int(points) if float(points).is_integer() else points


def aura_duration(records: Records, spell: int) -> int:
    try:
        return int(records.duration_ms(spell))
    except Unreadable:
        raise ValueError(f'{spell} {KIND} has no fixed SpellDuration.dbc duration; the aura claim reads its remaining '
                         f'duration against it')


def reading_label(spec: PeacefulResurrectSpec, reading: str) -> str:
    return f'{spec.spell} {KIND} {spec.label_suffix} {reading}'


def accept(label: str) -> list[dict]:
    return [{'action': 'client_packet', 'label': label, 'actor': ALLY, 'opcode': CAST_COMBAT_RESURRECT_RESPONSE_OPCODE,
             'fields': [{'actor_guid': CASTER}, {'u8': 1}], 'consumed': False},
            {'action': 'wait', 'ms': CAST_COMBAT_RESURRECT_SETTLE_MS}]


def count_allies(spec: PeacefulResurrectSpec) -> list[str]:
    return [ALLY] + [f'{ALLY}_{index}' for index in range(2, (spec.dead_allies or 1) + 1)]


def outside_ally(spec: PeacefulResurrectSpec) -> str | None:
    return f'{ALLY}_outside' if spec.outside_yd is not None else None


def count_limits(records: Records, spec: PeacefulResurrectSpec) -> tuple[int, int, float]:
    effect = next(index for index in range(3)
                  if records.field('Spell', spec.spell, f'Effect[{index}]') in RESURRECT_EFFECTS)
    cap = int(records.field('Spell', spec.spell, 'MaxAffectedTargets') or 0)
    if not cap or cap >= spec.dead_allies:
        raise ValueError(f'{spec.spell} {KIND} dead_allies {spec.dead_allies} must exceed its MaxAffectedTargets '
                         f'{cap} so the cap is read')
    radius = records.radius(spec.spell, effect)
    if spec.outside_yd is not None and spec.outside_yd < radius + OUTSIDE_MARGIN_YD:
        raise ValueError(f'{spec.spell} {KIND} outside_yd {spec.outside_yd:g} must be at least its {radius:g} yd '
                         f'radius plus {OUTSIDE_MARGIN_YD:g} yd')
    return effect, cap, radius


def count_steps(spec: PeacefulResurrectSpec, label: dict, attempt, cast_time_ms: int) -> list[dict]:
    allies = count_allies(spec)
    outside = outside_ally(spec)
    dying = allies + ([outside] if outside else [])
    steps = [{'action': 'die', 'actor': ally} for ally in dying]
    steps += attempt()
    steps += [{'action': 'wait', 'ms': cast_time_ms + CAST_GATE_WAIT_MS}]
    for ally in dying:
        steps += [{**step, 'actor': ally} if step['action'] == 'client_packet' else step
                  for step in accept(f'{ally} accepts the area resurrection')]
        steps.append(measurement(label[f'count_alive {ally}'], ally, 'alive'))
    return steps


def peaceful_resurrect_scenario(class_file: dict, spec: PeacefulResurrectSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    for _, quote in spec.claims:
        behaviour_entry(records, spec.spell, spec.name, KIND, quote, float(SPELL_FAILED_AFFECTING_COMBAT))
    count = count_limits(records, spec) if spec.dead_allies is not None else None
    if not int(records.field('Spell', spec.spell, 'Attributes')) & NOT_IN_COMBAT_ONLY_PEACEFUL:
        raise ValueError(f'{spec.spell} {KIND} needs SPELL_ATTR0_NOT_IN_COMBAT_ONLY_PEACEFUL')
    dead_arm = any(claim == DEAD_CLAIM for claim, _ in spec.claims)
    if dead_arm and not int(records.field('Spell', spec.spell, 'Attributes')) & ALLOW_CAST_WHILE_DEAD:
        raise ValueError(f'{spec.spell} {KIND} claims a cast while dead without SPELL_ATTR0_ALLOW_CAST_WHILE_DEAD')
    facts = facts_of(records, spec.spell)
    effect_id, health, mana = resurrect_effect(records, spec.spell)
    is_percent = effect_id == EFFECT_RESURRECT
    aura_points = (aura_amount(records, spec.spell, spec.aura_effect, class_file['level'])
                   if spec.aura_effect is not None else None)
    aura_ms = aura_duration(records, spec.spell) if aura_points is not None else None
    all_readings = (READINGS + (PERCENT_READINGS if is_percent else ())
                    + (AURA_READINGS + (AURA_DURATION_READING,) if aura_points is not None else ())
                    + (DEAD_READINGS if dead_arm else ()))
    label = {reading: reading_label(spec, reading) for reading in all_readings}
    if count is not None:
        label.update({f'count_alive {ally}': reading_label(spec, f'count_alive {ally}')
                      for ally in count_allies(spec) + ([outside_ally(spec)] if spec.outside_yd is not None else [])})

    def attempt() -> list[dict]:
        power = base_mana_steps(class_file, facts)
        if not power and facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
            power = [{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': facts.mana_cost}]
        return (power + [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell}]
                + [{**step, 'actor': CASTER} for step in required_aura_steps(facts)]
                + [{'action': 'cast', 'actor': CASTER, 'spell': spec.spell, 'target': ALLY}])

    def engage() -> list[dict]:
        if spec.combat_cast is None:
            return [{'action': 'attack', 'actor': CASTER, 'target': TARGET},
                    {'action': 'wait', 'ms': CAST_COMBAT_SETTLE_MS}]
        engage_facts = facts_of(records, spec.combat_cast)
        recovery = int(records.field('Spell', spec.combat_cast, 'StartRecoveryTime') or 0)
        return (base_mana_steps(class_file, engage_facts)
                + [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.combat_cast}]
                + [{**step, 'actor': CASTER} for step in required_aura_steps(engage_facts)]
                + [{'action': 'cast', 'actor': CASTER, 'spell': spec.combat_cast, 'target': TARGET},
                   {'action': 'wait', 'ms': max(CAST_COMBAT_SETTLE_MS,
                                                engage_facts.cast_time_ms + recovery + CAST_MARGIN_MS)}])

    learned = [spec.spell] + ([spec.combat_cast] if spec.combat_cast is not None else [])
    max_reads = ([measurement(label['max_health_peaceful'], ALLY, 'max_health'),
                  measurement(label['max_power_peaceful'], ALLY, 'max_power', power=0)]
                 if is_percent else [])
    aura_reads = ([measurement(label['aura_peaceful'], ALLY, 'aura', spell=spec.spell, caster=CASTER),
                   measurement(label['aura_amount_peaceful'], ALLY, 'aura_amount', spell=spec.spell,
                               effect=spec.aura_effect, caster=CASTER),
                   measurement(label[AURA_DURATION_READING], ALLY, 'aura_duration_ms', spell=spec.spell,
                               caster=CASTER)]
                  if aura_points is not None else [])
    steps = (base_steps(class_file)
             + [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in learned]
             + [{'action': 'die', 'actor': ALLY}]
             + accept('accept with no resurrection offered')
             + [measurement(label['alive_unoffered'], ALLY, 'alive'),
                measurement(label['combat_peaceful'], CASTER, 'combat')]
             + attempt()
             + [{'action': 'wait', 'ms': facts.cast_time_ms + CAST_GATE_WAIT_MS},
                measurement(label['cast_failure_peaceful'], CASTER, 'cast_failure', spell=spec.spell)]
             + accept('accept the resurrection out of combat')
             + [measurement(label['alive_peaceful'], ALLY, 'alive'),
                measurement(label['health_peaceful'], ALLY, 'health'),
                measurement(label['mana_peaceful'], ALLY, 'power', power=0)]
             + max_reads
             + aura_reads
             + (count_steps(spec, label, attempt, facts.cast_time_ms) if count is not None else [])
             + [{'action': 'die', 'actor': ALLY}]
             + engage()
             + [measurement(label['combat_fighting'], CASTER, 'combat')]
             + attempt()
             + [{'action': 'wait', 'ms': CAST_GATE_WAIT_MS},
                measurement(label['cast_failure_fighting'], CASTER, 'cast_failure', spell=spec.spell),
                {'action': 'stop_attack', 'actor': CASTER}]
             + accept('accept after the refused cast in combat')
             + [measurement(label['alive_fighting'], ALLY, 'alive')]
             + (dead_steps(spec.spell, label, attempt, facts.cast_time_ms) if dead_arm else []))
    clamp_note = 'clamped to 100%' if spec.clamp_percent else 'unclamped'
    amount_text = (f'{health}% of max_health and {health}% of max_power ({clamp_note})' if is_percent
                   else f'{health} health and {mana} mana')
    ally = {**player_fixture(class_file), 'id': ALLY, 'allow_regeneration': False}
    if spec.ally_class is not None:
        ally['class'] = spec.ally_class
    extra_allies = ([{**ally, 'id': extra} for extra in count_allies(spec)[1:]]
                    + ([{**ally, 'id': outside_ally(spec)}] if spec.outside_yd is not None else []))
    if spec.outside_yd is not None:
        steps[len(base_steps(class_file)):len(base_steps(class_file))] = [
            {'action': 'relocate', 'actor': outside_ally(spec), 'dx': spec.outside_yd}]
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour peaceful resurrect',
        'contract': (f'Out-of-combat and in-combat arms of {spec.spell} at a dead ally (SPELL_EFFECT_RESURRECT, '
                     f'SPELL_ATTR0_NOT_IN_COMBAT_ONLY_PEACEFUL). The dead ally first sends the resurrection response '
                     f'with no offer (it stays dead). Out of combat (combat 0) the cast completes (cast_failure '
                     f'{NO_CAST_FAILURE} after its {facts.cast_time_ms} ms cast), the ally accepts and is alive with '
                     f'{amount_text} (regeneration off). The ally dies again, the caster '
                     + (f'casts {spec.combat_cast} at the dummy and waits past its global cooldown'
                        if spec.combat_cast is not None else 'attacks the dummy')
                     + f' (combat 1), and the same cast is refused with '
                     f'{SPELL_FAILED_AFFECTING_COMBAT} (SPELL_FAILED_AFFECTING_COMBAT); the ally\'s response finds no '
                     f'offer and it stays dead.'
                     + (f' After the accepted out-of-combat resurrection the ally carries the aura of {spec.spell} '
                        f'from the caster with effect {spec.aura_effect} at {aura_points:g}, its Spell.dbc points, and '
                        f'a remaining duration of at most {aura_ms} ms (SpellDuration.dbc) and at least that less the '
                        f'time elapsed since its {facts.cast_time_ms} ms cast ended.'
                        if aura_points is not None else '')
                     + (count_contract(spec, count) if count is not None else '')
                     + (f' Then, the ally still dead, the caster dies too (self damage, body unreleased: alive 0, '
                        f'combat 0) and casts the same spell while dead: the cast completes (cast_failure '
                        f'{NO_CAST_FAILURE}), the ally accepts and is alive.' if dead_arm else '')),
        'players': [player_fixture(class_file), ally] + extra_allies,
        'creatures': [creature_fixture(class_file)],
        'steps': steps}
    expected = {'alive_unoffered': 0, 'combat_peaceful': 0, 'cast_failure_peaceful': NO_CAST_FAILURE,
                'alive_peaceful': 1, 'health_peaceful': health, 'mana_peaceful': mana, 'combat_fighting': 1,
                'cast_failure_fighting': SPELL_FAILED_AFFECTING_COMBAT, 'alive_fighting': 0,
                'caster_alive_dead': 0, 'combat_dead': 0, 'cast_failure_dead': NO_CAST_FAILURE, 'alive_dead': 1,
                **({'aura_peaceful': 1, 'aura_amount_peaceful': aura_points} if aura_points is not None else {})}
    expectations = []
    for claim, quote in spec.claims:
        if claim == COUNT_CLAIM:
            _, cap, _ = count
            model = {'kind': KIND, 'quote': quote, 'claim': claim, 'readings': {},
                     'count_check': {'labels': [label[f'count_alive {ally}'] for ally in count_allies(spec)],
                                     'expected': cap,
                                     **({'outside_label': label[f'count_alive {outside_ally(spec)}']}
                                        if spec.outside_yd is not None else {})}}
            expectations.append(Expectation(claim_label(spec.spell, spec.label_suffix, claim), BEHAVIOUR_CAST_COMBAT,
                                            spec.spell, spec.spell, None, str(cap), prose_rule(quote, spec.spell),
                                            model))
            continue
        if is_percent and claim in PERCENT_MAX_READING:
            value_reading, max_reading = PERCENT_MAX_READING[claim]
            fixed_readings = {reading: [label[reading], expected[reading]]
                              for reading in CLAIM_READINGS[claim][:-1]}
            percent_check = {'reading': value_reading, 'label': label[value_reading],
                             'max_label': label[max_reading], 'percent': health}
            if spec.clamp_percent:
                percent_check['clamp_percent'] = True
            model = {'kind': KIND, 'quote': quote, 'claim': claim, 'readings': fixed_readings,
                     'percent_check': percent_check}
            displayed = f'{health}%'
        else:
            model = {'kind': KIND, 'quote': quote, 'claim': claim,
                     'readings': {reading: [label[reading], expected[reading]] for reading in CLAIM_READINGS[claim]}}
            if claim == AURA_CLAIM:
                model['duration_check'] = {'label': label[AURA_DURATION_READING], 'duration_ms': aura_ms,
                                           'cast_time_ms': facts.cast_time_ms}
            displayed = str(expected[CLAIM_READINGS[claim][-1]])
        expectations.append(Expectation(claim_label(spec.spell, spec.label_suffix, claim), BEHAVIOUR_CAST_COMBAT,
                                        spec.spell, spec.spell, None, displayed, prose_rule(quote, spec.spell), model))
    return timed(scenario, waited_ms(steps)), expectations


def dead_steps(spell: int, label: dict, attempt, cast_time_ms: int) -> list[dict]:
    return ([{'action': 'die', 'actor': CASTER},
             measurement(label['caster_alive_dead'], CASTER, 'alive'),
             measurement(label['combat_dead'], CASTER, 'combat')]
            + attempt()
            + [{'action': 'wait', 'ms': cast_time_ms + CAST_GATE_WAIT_MS},
               measurement(label['cast_failure_dead'], CASTER, 'cast_failure', spell=spell)]
            + accept('accept the resurrection cast while dead')
            + [measurement(label['alive_dead'], ALLY, 'alive')])


def count_contract(spec: PeacefulResurrectSpec, count: tuple[int, int, float]) -> str:
    _, cap, radius = count
    outside = (f' A further dead ally relocated {spec.outside_yd:g} yd along x, outside the {radius:g} yd radius, '
               f'accepts too and stays dead.' if spec.outside_yd is not None else '')
    return (f' After the out-of-combat arm, {spec.dead_allies} allies lie dead at the caster (inside the {radius:g} '
            f'yd radius); one more out-of-combat cast, then each sends the resurrection response, and exactly {cap} '
            f'(MaxAffectedTargets) of them are alive.{outside}')


def count_verdict(base, run, model: dict):
    from compare import missing_measurement
    check = model['count_check']
    labels = check['labels'] + ([check['outside_label']] if 'outside_label' in check else [])
    missing = next((label for label in labels if run.values.get(label) is None), None)
    if missing is not None:
        return replace(base, explanation=missing_measurement(run, missing))
    raised = sum(float(run.values[label]) for label in check['labels'])
    expected = float(check['expected'])
    outside = float(run.values[check['outside_label']]) if 'outside_label' in check else None
    held = raised == expected and outside in (None, 0.0)
    outside_text = f', the ally outside the radius alive {outside:g} (expected 0)' if outside is not None else ''
    return replace(base, status='ok' if held else 'alert', measured=raised, expected=expected, low=expected,
                   high=expected,
                   explanation=f'{raised:g} of {len(check["labels"])} dead allies inside the radius raised (expected '
                               f'{expected:g}){outside_text}; compared exactly')


def duration_reading(run, duration_check: dict) -> tuple[str, bool]:
    from compare import elapsed_bound
    measured = float(run.values[duration_check['label']])
    expected = float(duration_check['duration_ms'])
    since_cast = elapsed_bound(run, duration_check['label'])
    if since_cast is None:
        return (f'{AURA_DURATION_READING} {measured:g} (expected {expected:g}; no step timing bounds the time '
                f'elapsed since the cast)'), False
    cast_time = float(duration_check['cast_time_ms'])
    window = since_cast - cast_time
    low = expected - window
    return (f'{AURA_DURATION_READING} {measured:g} (expected {low:g}..{expected:g}: {expected:g} ms less up to '
            f'{window:g} ms elapsed since the cast ended, {since_cast:g} ms after the cast step less its '
            f'{cast_time:g} ms cast time)'), low <= measured <= expected


def peaceful_resurrect_verdict(base, run, model: dict):
    from compare import missing_measurement
    if 'count_check' in model:
        return count_verdict(base, run, model)
    readings = model['readings']
    percent_check = model.get('percent_check')
    duration_check = model.get('duration_check')
    required_labels = [label for label, _ in readings.values()]
    if percent_check is not None:
        required_labels += [percent_check['label'], percent_check['max_label']]
    if duration_check is not None:
        required_labels.append(duration_check['label'])
    missing = next((label for label in required_labels if run.values.get(label) is None), None)
    if missing is not None:
        return replace(base, explanation=missing_measurement(run, missing))
    wrong = {reading: run.values[label] for reading, (label, expected) in readings.items()
             if abs(float(run.values[label]) - float(expected)) > 1e-9}
    unmet = sorted(reading for reading in wrong if reading in PRECONDITIONS)
    if unmet:
        read = ', '.join(f'{reading} {float(run.values[readings[reading][0]]):g} (needs {PRECONDITIONS[reading]})'
                         for reading in unmet)
        return replace(base, status='unmeasured', explanation=f'{read}: the arm did not reach its combat state, so '
                                                              f'the claim is not read')
    if percent_check is not None:
        maximum = float(run.values[percent_check['max_label']])
        percent = int(percent_check['percent'])
        measured = float(run.values[percent_check['label']])
        if maximum <= 0:
            return replace(base, status='unmeasured', measured=measured,
                           explanation=f'{percent_check["reading"]} cannot judge {percent}% against max {maximum:g}')
        expected_value = float(pct_expected(maximum, percent))
        if percent_check.get('clamp_percent'):
            expected_value = min(maximum, expected_value)
        if abs(measured - expected_value) > 1e-9:
            wrong[percent_check['reading']] = measured
        status = 'ok' if not wrong else 'alert'
        parts = [f'{reading} {float(run.values[label]):g} (expected {expected:g})'
                 for reading, (label, expected) in readings.items()]
        parts.append(f'{percent_check["reading"]} {measured:g} (expected {expected_value:g} = {percent}% of '
                     f'{maximum:g})')
        return replace(base, status=status, measured=measured, expected=expected_value, low=expected_value,
                       high=expected_value,
                       explanation=f'{", ".join(parts)}; every reading is compared exactly'
                                   + (f'; wrong: {sorted(wrong)}' if wrong else ''))
    final_label, final_expected = list(readings.values())[-1]
    measured = float(run.values[final_label])
    read = ', '.join(f'{reading} {float(run.values[label]):g} (expected {expected:g})'
                     for reading, (label, expected) in readings.items())
    if duration_check is not None:
        duration_text, duration_held = duration_reading(run, duration_check)
        read = f'{read}, {duration_text}'
        if not duration_held:
            wrong[AURA_DURATION_READING] = float(run.values[duration_check['label']])
    status = 'ok' if not wrong else 'alert'
    rule = ('every reading is compared exactly' if duration_check is None
            else 'the remaining duration within its window, every other reading exactly')
    return replace(base, status=status, measured=measured, expected=float(final_expected), low=float(final_expected),
                   high=float(final_expected),
                   explanation=f'{read}; {rule}' + (f'; wrong: {sorted(wrong)}' if wrong else ''))


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return peaceful_resurrect_scenario(class_file, peaceful_resurrect_spec(entry))


def label(entry: dict) -> list[str]:
    return [claim_label(entry['spell'], entry.get('label_suffix', 'peaceful'), raw['claim']) for raw in entry['claims']]


JUDGES = {BEHAVIOUR_CAST_COMBAT: peaceful_resurrect_verdict}
