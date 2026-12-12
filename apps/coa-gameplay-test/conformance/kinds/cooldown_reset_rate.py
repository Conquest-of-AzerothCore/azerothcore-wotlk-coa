from dataclasses import dataclass, replace
from pathlib import Path
from weakref import WeakKeyDictionary

from behaviours import BEHAVIOUR_METRIC_DELTA, behaviour_entry, prose_rule, waited_ms
from compare import Run, Verdict, banded_rate, missing_measurement, rate_judgement
from hits import MAX_ACCELERATED_SCENARIO_MS, base_mana_steps, creature_fixture, timed
from procs import MIN_DETECTABLE, RESIDUAL_TARGET, band_trials_needed, rate_band, residual_note, residual_sizing
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records
from values import Expectation, TARGET, dataset, facts_of

KIND = 'cooldown_reset_rate'
ORDER = 29
CLEAR_COOLDOWN_OPCODE = 0x1DE
MAXIMUM_STEPS = 10000
MAX_DUMMY_DISTANCE_YD = 100
STATUS_ORDER = ('alert', 'unmeasured', 'insufficient_trials', 'measured', 'ok')
SPELL_EFFECT_ASCENSION_RESET_COOLDOWN = 195
EFFECT_SLOTS = 3
RESET_EFFECTS: 'WeakKeyDictionary' = WeakKeyDictionary()


@dataclass(frozen=True)
class CooldownResetRateSpec:
    spell: int
    name: str
    quote: str
    talent: int
    trigger_spell: int
    reset_spell: int
    chance_pct: float
    casts: int
    control_casts: int
    cast_wait_ms: int
    label_suffix: str = 'reset_rate'
    cast_power: int | None = None
    attempt_auras: tuple[tuple[int, int], ...] = ()
    parts: int = 1
    dummy_distance: float | None = None
    residual: dict | None = None
    reset_between_attempts: bool = False
    base_mana_per_attempt: bool = False
    trial_casts: bool = False
    base_learn: tuple[int, ...] = ()
    control_chance_pct: float | None = None
    control_attempt_auras: tuple[tuple[int, int], ...] | None = None
    control_residual: dict | None = None
    prime_casts: tuple[int, ...] = ()
    prime_wait_ms: int = 0
    cast_target: str = TARGET
    clear_packets_per_reset: int = 1


def kind_residual(spell: int, entry: dict, chance_pct: float) -> dict | None:
    fields = {key: entry[key] for key in (RESIDUAL_TARGET, MIN_DETECTABLE) if key in entry}
    return residual_sizing({'aura': spell, 'band': True, **fields}, chance_pct) if fields else None


def two_rate_residuals(spell: int, entry: dict, control_chance_pct: float,
                       chance_pct: float) -> tuple[dict | None, dict | None]:
    if RESIDUAL_TARGET not in entry and MIN_DETECTABLE not in entry:
        return None, None
    target = entry.get(RESIDUAL_TARGET)
    if isinstance(target, bool) or not isinstance(target, (int, float)) or not 0 < target < 1:
        kind_residual(spell, entry, chance_pct)
    split = {**entry, RESIDUAL_TARGET: float(target) / 2}
    return kind_residual(spell, split, control_chance_pct), kind_residual(spell, split, chance_pct)


def base_learn_of(spell: int, raw, trigger_spell: int, reset_spell: int) -> tuple[int, ...]:
    if raw is None:
        return ()
    if (not isinstance(raw, list) or not raw
            or any(type(item) is not int or item <= 0 for item in raw)
            or len(set(raw)) != len(raw)):
        raise ValueError(f'{spell} {KIND} base_learn is a non-empty list of distinct positive spell ids')
    if trigger_spell in raw or reset_spell in raw:
        raise ValueError(f'{spell} {KIND} base_learn must not repeat trigger_spell or reset_spell')
    return tuple(raw)


def prime_casts_of(spell: int, entry: dict, trigger_spell: int) -> tuple[tuple[int, ...], int]:
    raw, wait = entry.get('prime_casts'), entry.get('prime_wait_ms')
    if raw is None:
        if wait is not None:
            raise ValueError(f'{spell} {KIND} prime_wait_ms belongs to prime_casts')
        return (), 0
    if (not isinstance(raw, list) or not raw or any(type(item) is not int or item <= 0 for item in raw)
            or len(set(raw)) != len(raw) or trigger_spell in raw):
        raise ValueError(f'{spell} {KIND} prime_casts is a non-empty list of distinct positive spell ids other than '
                         f'trigger_spell')
    if type(wait) is not int or wait <= 0:
        raise ValueError(f'{spell} {KIND} prime_casts needs a positive prime_wait_ms before the trigger')
    if entry.get('trial_casts') is not True:
        raise ValueError(f'{spell} {KIND} prime_casts needs trial_casts: the handler rolls on the trigger cast')
    return tuple(raw), wait


def cast_target_of(spell: int, entry: dict) -> str:
    raw = entry.get('cast_target')
    if raw is None:
        return TARGET
    if raw != CASTER:
        raise ValueError(f'{spell} {KIND} cast_target is {CASTER!r} (the trigger and prime casts at the caster), not '
                         f'{raw!r}')
    if entry.get('trial_casts') is not True:
        raise ValueError(f'{spell} {KIND} cast_target {CASTER!r} needs trial_casts: no damaging hit lands on the dummy')
    return CASTER


def clear_packets_per_reset_of(spell: int, entry: dict) -> int:
    raw = entry.get('clear_packets_per_reset')
    if raw is None:
        return 1
    if type(raw) is not int or raw < 2:
        raise ValueError(f'{spell} {KIND} clear_packets_per_reset is an integer of at least 2, not {raw!r}')
    return raw


def reset_effects(records: Records) -> dict[int, list[tuple[int, int]]]:
    found = RESET_EFFECTS.get(records.dbc)
    if found is None:
        found = {}
        for spell in records.dbc.load('Spell')[2]:
            for effect in range(EFFECT_SLOTS):
                if records.field('Spell', spell, f'Effect[{effect}]') == SPELL_EFFECT_ASCENSION_RESET_COOLDOWN:
                    cleared = int(records.field('Spell', spell, f'EffectMiscValue[{effect}]'))
                    found.setdefault(cleared, []).append(
                        (spell, int(records.field('Spell', spell, f'EffectMiscValueB[{effect}]'))))
        RESET_EFFECTS[records.dbc] = found
    return found


def clear_packets_check(records: Records, spec: 'CooldownResetRateSpec'):
    if spec.clear_packets_per_reset < 2:
        return
    category = int(records.field('Spell', spec.reset_spell, 'Category'))
    if not category:
        raise ValueError(f'{spec.spell} {KIND} clear_packets_per_reset counts the packets of the category clear, but '
                         f'{spec.reset_spell} has no Category in Spell.dbc')
    if not any(clears_category for _, clears_category in reset_effects(records).get(spec.reset_spell, ())):
        raise ValueError(f'{spec.spell} {KIND} clear_packets_per_reset needs a SPELL_EFFECT_ASCENSION_RESET_COOLDOWN '
                         f'effect of {spec.reset_spell} with MiscValueB 1 (also clear the category) in Spell.dbc')


def minimum_trials(chance_pct: float, residual: dict | None) -> int:
    needed = band_trials_needed(chance_pct / 100)
    return max(needed, residual['trials']) if residual else needed


def flag_of(spell: int, entry: dict, name: str) -> bool:
    value = entry.get(name, False)
    if not isinstance(value, bool):
        raise ValueError(f'{spell} {KIND} {name} is true or false')
    return value


def attempt_auras_of(spell: int, raw) -> tuple[tuple[int, int], ...]:
    if raw is None:
        return ()
    if not isinstance(raw, list) or not raw or not all(
            isinstance(aura, dict) and set(aura) == {'spell', 'stacks', 'source'} and isinstance(aura['spell'], int)
            and isinstance(aura['stacks'], int) and aura['stacks'] >= 0 and aura['source'] for aura in raw):
        raise ValueError(f'{spell} {KIND} attempt_auras lists {{"spell", "stacks", "source"}} caster auras')
    return tuple((aura['spell'], aura['stacks']) for aura in raw)


def cooldown_reset_rate_spec(entry: dict) -> CooldownResetRateSpec:
    spell = int(entry['spell'])
    talent = int(entry['talent'])
    trigger_spell = int(entry['trigger_spell'])
    reset_spell = int(entry['reset_spell'])
    chance_pct = float(entry['chance_pct'])
    base_learn = base_learn_of(spell, entry.get('base_learn'), trigger_spell, reset_spell)
    raw_control = entry.get('control_chance_pct')
    if raw_control is not None and (isinstance(raw_control, bool) or not isinstance(raw_control, (int, float))):
        raise ValueError(f'{spell} {KIND} control_chance_pct must be a number in (0, 100)')
    control_chance = None if raw_control is None else float(raw_control)
    attempt_auras = attempt_auras_of(spell, entry.get('attempt_auras'))
    primes, prime_wait_ms = prime_casts_of(spell, entry, trigger_spell)
    raw_control_auras = entry.get('control_attempt_auras')
    control_auras = None if raw_control_auras is None else attempt_auras_of(spell, raw_control_auras)
    if control_chance is None:
        residual = kind_residual(spell, entry, chance_pct)
        control_residual = None
    else:
        if not 0 < control_chance < 100:
            raise ValueError(f'{spell} {KIND} control_chance_pct must be in (0, 100)')
        control_residual, residual = two_rate_residuals(spell, entry, control_chance, chance_pct)
    spec = CooldownResetRateSpec(spell, entry['name'], entry['quote'], talent, trigger_spell, reset_spell,
                                 chance_pct, int(entry['casts']), int(entry['control_casts']),
                                 int(entry['cast_wait_ms']), entry.get('label_suffix', 'reset_rate'),
                                 None if entry.get('cast_power') is None else int(entry['cast_power']),
                                 attempt_auras, int(entry.get('parts', 1)),
                                 None if entry.get('dummy_distance') is None else float(entry['dummy_distance']),
                                 residual,
                                 *(flag_of(spell, entry, name)
                                   for name in ('reset_between_attempts', 'base_mana_per_attempt', 'trial_casts')),
                                 base_learn=base_learn, control_chance_pct=control_chance,
                                 control_attempt_auras=control_auras, control_residual=control_residual,
                                 prime_casts=primes, prime_wait_ms=prime_wait_ms,
                                 cast_target=cast_target_of(spell, entry),
                                 clear_packets_per_reset=clear_packets_per_reset_of(spell, entry))
    if spec.dummy_distance is not None and not 0 < spec.dummy_distance <= MAX_DUMMY_DISTANCE_YD:
        raise ValueError(f'{spec.spell} {KIND} places the dummy {spec.dummy_distance:g} yd away, outside (0, '
                         f'{MAX_DUMMY_DISTANCE_YD}] yd')
    if not 0 < spec.chance_pct < 100 or spec.control_casts < 1 or spec.cast_wait_ms < 1 or spec.parts < 1:
        raise ValueError(f'{spec.spell} {KIND} needs a chance below 100%, control casts, a wait between casts and at '
                         f'least one part')
    needed = minimum_trials(spec.chance_pct, spec.residual)
    if spec.casts * spec.parts < needed:
        raise ValueError(f'{spec.spell} {KIND} casts {spec.casts} times in {spec.parts} pooled parts, fewer than the '
                         f'{needed} trials its rate band needs')
    if spec.base_mana_per_attempt and spec.cast_power is not None:
        raise ValueError(f'{spec.spell} {KIND} sets both base_mana_per_attempt and cast_power')
    if spec.control_chance_pct is None:
        if spec.control_attempt_auras is not None:
            raise ValueError(f'{spec.spell} {KIND} control_attempt_auras requires control_chance_pct')
        if spec.talent in spec.base_learn:
            raise ValueError(f'{spec.spell} {KIND} base_learn must not contain talent without a two-rate condition')
    else:
        if not spec.base_learn:
            raise ValueError(f'{spec.spell} {KIND} control_chance_pct requires base_learn for the baseline proc')
        bands = (rate_band(spec.control_chance_pct / 100) + rate_band(spec.chance_pct / 100)) * 100
        if abs(spec.chance_pct - spec.control_chance_pct) <= bands + 1e-9:
            raise ValueError(f'{spec.spell} {KIND} control_chance_pct {spec.control_chance_pct:g}% and chance_pct '
                             f'{spec.chance_pct:g}% do not have disjoint G-20 bands')
        control_needed = minimum_trials(spec.control_chance_pct, spec.control_residual)
        if spec.control_casts * spec.parts < control_needed:
            raise ValueError(f'{spec.spell} {KIND} control casts {spec.control_casts} times in {spec.parts} pooled '
                             f'parts, fewer than the {control_needed} trials its baseline band needs')
        if spec.talent in spec.base_learn:
            if spec.control_attempt_auras is None or spec.control_attempt_auras == spec.attempt_auras:
                raise ValueError(f'{spec.spell} {KIND} with talent in base_learn requires control_attempt_auras '
                                 f'distinct from attempt_auras')
        elif spec.control_attempt_auras is not None:
            raise ValueError(f'{spec.spell} {KIND} learned contrast must not also vary control_attempt_auras')
    return spec


def fixture_resets(spec: CooldownResetRateSpec, casts: int) -> int:
    trigger_reset = spec.reset_between_attempts and spec.reset_spell == spec.trigger_spell
    return casts if trigger_reset or spec.reset_spell in spec.prime_casts else 0


def reset_mark(spec: CooldownResetRateSpec, mark: str) -> str:
    return f'{spec.spell} {BEHAVIOUR_METRIC_DELTA} {spec.label_suffix} {mark}'


def cooldown_reset_rate_scenario(class_file: dict, spec: CooldownResetRateSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, KIND, spec.quote, spec.chance_pct)
    clear_packets_check(records, spec)
    facts = facts_of(records, spec.trigger_spell)
    mana = base_mana_steps(class_file, facts) if spec.base_mana_per_attempt else []
    if spec.base_mana_per_attempt and (not mana or facts.mana_cost_per_level):
        raise ValueError(f'{spec.spell} {KIND} sets base_mana_per_attempt, but {spec.trigger_spell} costs no '
                         f'percentage of base mana, costs mana per level or the class file states no base mana')
    if spec.cast_power is None and not mana and (facts.mana_cost or facts.mana_cost_percentage):
        raise ValueError(f'{spec.spell} {KIND} repeats {spec.trigger_spell}, which needs a cost-free trigger or a '
                         f'cast_power')
    if spec.cast_power is not None and (facts.mana_cost_percentage or facts.mana_cost_per_level
                                        or not facts.mana_cost <= spec.cast_power):
        raise ValueError(f'{spec.spell} {KIND} cast_power {spec.cast_power} must cover the flat cost '
                         f'{facts.mana_cost} of {spec.trigger_spell}')
    base_refill = ([{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': spec.cast_power}]
                   if spec.cast_power is not None else mana)
    base_refill += ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.trigger_spell}]
                    if spec.reset_between_attempts else [])
    control_auras = spec.attempt_auras if spec.control_attempt_auras is None else spec.control_attempt_auras
    control_refill = base_refill + [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks}
                                    for spell, stacks in control_auras]
    treatment_refill = base_refill + [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks}
                                      for spell, stacks in spec.attempt_auras]

    prime = [step for spell in spec.prime_casts for step in (
        {'action': 'reset_cooldown', 'actor': CASTER, 'spell': spell},
        {'action': 'cast', 'actor': CASTER, 'spell': spell, 'target': spec.cast_target},
        {'action': 'wait', 'label': 'prime', 'ms': spec.prime_wait_ms})]

    def casts(count: int, refill: list[dict]) -> list[dict]:
        return [step for _ in range(count) for step in (
            *prime,
            *refill,
            {'action': 'cast', 'actor': CASTER, 'spell': spec.trigger_spell, 'target': spec.cast_target},
            {'action': 'wait', 'label': 'cast', 'ms': spec.cast_wait_ms})]

    def reads(phase: str) -> list[dict]:
        trials = (measurement(reset_mark(spec, f'{phase} hits'), CASTER, 'spell_cast_count', spell=spec.trigger_spell)
                  if spec.trial_casts else
                  measurement(reset_mark(spec, f'{phase} hits'), CASTER, 'spell_damage_count',
                              spell=spec.trigger_spell, target=TARGET))
        return [trials,
                measurement(reset_mark(spec, f'{phase} resets'), CASTER, 'server_packets',
                            opcode=CLEAR_COOLDOWN_OPCODE, row=spec.reset_spell)]

    learn_before = ([{'action': 'learn', 'actor': CASTER, 'spell': spec.trigger_spell},
                     {'action': 'learn', 'actor': CASTER, 'spell': spec.reset_spell}]
                    + [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in spec.base_learn]
                    + [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in spec.prime_casts
                       if spell not in (spec.reset_spell, *spec.base_learn)])
    between = [] if spec.talent in spec.base_learn else [{'action': 'learn', 'actor': CASTER, 'spell': spec.talent}]
    steps = (base_steps(class_file) + learn_before
             + casts(spec.control_casts, control_refill) + reads('control')
             + between
             + casts(spec.casts, treatment_refill) + reads('treatment'))
    if len(steps) > MAXIMUM_STEPS:
        raise ValueError(f'{spec.spell} {KIND} needs {len(steps)} steps, more than {MAXIMUM_STEPS}')
    needed = minimum_trials(spec.chance_pct, spec.residual)
    trial = f'completed cast of {spec.trigger_spell}' if spec.trial_casts else f'damaging hit of {spec.trigger_spell}'
    confidence = f'{spec.residual["confidence"]:g}' if spec.residual else '99%'
    at = 'the dummy' if spec.cast_target == TARGET else 'the caster itself'
    if spec.control_chance_pct is None:
        lead = (f'{spec.trigger_spell} is cast at {at} {spec.control_casts} times before {spec.talent} is '
                f'learned (control: no SMSG_CLEAR_COOLDOWN of {spec.reset_spell}) and {spec.casts} times after; '
                f'the clear-cooldown packets of {spec.reset_spell} per {trial} '
                f'must hold {spec.chance_pct:g}% in a Wilson {confidence} interval inside the G-20 band.')
        base_note = (f' Prerequisite spell(s) {list(spec.base_learn)} are learned before control.'
                     if spec.base_learn else '')
        residual_text = (f' {RESIDUAL_TARGET} {spec.residual["target"]:g} per pair: Wilson confidence '
                         f'{spec.residual["confidence"]:g} per run instead of 99%, at least '
                         f'{spec.residual["trials"]} trials so that a deviation of '
                         f'{spec.residual["min_detectable"] * 100:g} points is outside the band.'
                         if spec.residual else '')
    else:
        control_needed = minimum_trials(spec.control_chance_pct, spec.control_residual)
        contrast = (f'with {list(spec.base_learn)} already learned (condition contrast: control auras '
                    f'{list(control_auras)} vs treatment auras {list(spec.attempt_auras)})'
                    if spec.talent in spec.base_learn else
                    f'with {list(spec.base_learn)} learned before control and {spec.talent} learned before treatment')
        lead = (f'{spec.trigger_spell} is cast at {at} {spec.control_casts} times in control and {spec.casts} '
                f'times in treatment {contrast}; the clear-cooldown packets of {spec.reset_spell} per {trial} must '
                f'hold {spec.control_chance_pct:g}% in control (at least {control_needed} trials) and '
                f'{spec.chance_pct:g}% in treatment (at least {needed} trials), each in a Wilson {confidence} '
                f'interval inside its disjoint G-20 band with non-overlapping intervals.')
        base_note = ''
        pair_target = 2 * spec.residual['target'] if spec.residual else None
        residual_text = (f' Combined {RESIDUAL_TARGET} {pair_target:g} per pair across both arms: per-arm Wilson '
                         f'confidence {spec.residual["confidence"]:g} ({spec.control_residual["trials"]} control and '
                         f'{spec.residual["trials"]} treatment minimum trials) so that a deviation of '
                         f'{spec.residual["min_detectable"] * 100:g} points is outside either band.'
                         if spec.residual else '')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour cooldown reset rate',
        'contract': (lead + base_note
                     + (f' The power of {spec.trigger_spell} is set to {spec.cast_power} before each cast.'
                        if spec.cast_power is not None else '')
                     + (f' The mana is set to the base mana before each cast (the cost of {spec.trigger_spell} is a '
                        f'percentage of base mana).' if spec.base_mana_per_attempt else '')
                     + (f' The cooldown of {spec.trigger_spell} is reset by the harness before each cast'
                        + (f'; that fixture sends one SMSG_CLEAR_COOLDOWN of {spec.reset_spell} itself, so the '
                           f'control must read exactly one packet per fixture reset (else alert) and the fixture '
                           f'resets are subtracted from the packets with the talent.'
                           if fixture_resets(spec, 1) else '.')
                        if spec.reset_between_attempts else '')
                     + (f' Before each cast the harness resets the cooldown of {list(spec.prime_casts)} and the '
                        f'caster casts them at {at}, {spec.prime_wait_ms} ms apart, so they are on cooldown when '
                        f'{spec.trigger_spell} rolls'
                        + (f'; each fixture reset sends one SMSG_CLEAR_COOLDOWN of {spec.reset_spell}, so the control '
                           f'must read exactly one packet per fixture reset (else alert) and the fixture resets are '
                           f'subtracted from the packets with the talent.'
                           if spec.reset_spell in spec.prime_casts else '.')
                        if spec.prime_casts else '')
                     + (''.join(f' Aura {spell} is set on the caster at {stacks} stacks before each control cast.'
                                for spell, stacks in spec.control_attempt_auras)
                        if spec.control_attempt_auras is not None else '')
                     + ''.join(f' Aura {spell} is set on the caster at {stacks} stacks before each cast.'
                               for spell, stacks in spec.attempt_auras)
                     + (f' This case is one of {spec.parts} identical pooled parts: the rate is judged on the hits '
                        f'and resets summed over every part (at least {needed} '
                        f'trials, so a conformant server fails the Wilson {confidence} interval inside the band with a '
                        f'probability of at most 1%), and a missing part leaves the claim unmeasured.'
                        if spec.parts > 1 else '')
                     + residual_text
                     + (f' Each reset sends {spec.clear_packets_per_reset} SMSG_CLEAR_COOLDOWN of '
                        f'{spec.reset_spell}: the packets beyond the fixture resets must be a multiple of '
                        f'{spec.clear_packets_per_reset} in every case (else alert) and count as one reset per '
                        f'{spec.clear_packets_per_reset}.' if spec.clear_packets_per_reset > 1 else '')
                     + (f' The dummy stands {spec.dummy_distance:g} yd from the caster.'
                        if spec.dummy_distance is not None else '')),
        'players': [player_fixture(class_file)],
        'creatures': [creature_fixture(class_file) if spec.dummy_distance is None
                      else creature_fixture(class_file, spec.dummy_distance)],
        'steps': steps}
    marks = ('control hits', 'control resets', 'treatment hits', 'treatment resets')
    model = {'kind': KIND, 'metric': 'server_packets', 'quote': entry.quote, 'chance_pct': spec.chance_pct,
             'minimum_trials': needed,
             'reads': {mark: reset_mark(spec, mark) for mark in marks}}
    if spec.residual:
        model['residual'] = spec.residual
    if spec.cast_target != TARGET:
        model['cast_target'] = spec.cast_target
    if spec.clear_packets_per_reset > 1:
        model['clear_packets_per_reset'] = spec.clear_packets_per_reset
    if spec.control_chance_pct is not None:
        model['control_chance_pct'] = spec.control_chance_pct
        model['control_minimum_trials'] = minimum_trials(spec.control_chance_pct, spec.control_residual)
        if spec.control_residual:
            model['control_residual'] = spec.control_residual
            model['pair_residual_target'] = 2 * spec.residual['target']
    if fixture_resets(spec, 1):
        model['fixture_resets'] = {'control': fixture_resets(spec, spec.control_casts),
                                   'treatment': fixture_resets(spec, spec.casts)}
    displayed = (f'{spec.control_chance_pct:g}% -> {spec.chance_pct:g}%'
                 if spec.control_chance_pct is not None else f'{spec.chance_pct:g}%')
    expectation = Expectation(reset_mark(spec, '').rstrip(), BEHAVIOUR_METRIC_DELTA, spec.spell, spec.trigger_spell,
                              None, displayed, prose_rule(entry.quote, spec.spell), model)
    return timed(scenario, waited_ms(steps), MAX_ACCELERATED_SCENARIO_MS), [expectation]


def judged_arm_rate(events: float, trials: float, minimum: int, expected: float, residual: dict | None):
    if residual:
        status, low, high, why = rate_judgement(events, trials, minimum, expected,
                                                residual['z'], f'{residual["confidence"]:g}')
    else:
        status, low, high, why = rate_judgement(events, trials, minimum, expected)
    if low is not None:
        status, low, high, why = banded_rate(status, low, high, expected, why)
    if residual and low is not None:
        why += residual_note(residual, expected, trials)
    return status, low, high, why


def cooldown_reset_rate_verdict(base: Verdict, run: Run, model: dict) -> Verdict:
    return cooldown_reset_rate_pooled_verdict(base, [run], model)


def cooldown_reset_rate_pooled_verdict(base: Verdict, runs: list[Run], model: dict) -> Verdict:
    reads = model['reads']
    fixtures = model.get('fixture_resets', {'control': 0, 'treatment': 0})
    two_rate = 'control_chance_pct' in model
    per_reset = int(model.get('clear_packets_per_reset', 1))
    values = {mark: 0.0 for mark in reads}
    for run in runs:
        found = {mark: run.values.get(label) for mark, label in reads.items()}
        missing = next((mark for mark, value in found.items() if value is None), None)
        if missing:
            return replace(base, status='unmeasured', explanation=missing_measurement(run, reads[missing]))
        if not two_rate and found['control resets'] != fixtures['control']:
            where = f' in {run.key}' if len(runs) > 1 else ''
            if fixtures['control']:
                return replace(base, status='alert',
                               explanation=f'{found["control resets"]:g} clear-cooldown packets for '
                                           f'{fixtures["control"]} fixture resets before the talent was learned '
                                           f'(control): fixture packets not 1:1{where}')
            return replace(base, status='alert', explanation=f'{found["control resets"]:g} resets before the talent '
                                                             f'was learned (control){where}')
        packets = {'treatment': found['treatment resets'] - found['control resets'] - fixtures['treatment'],
                   'control': found['control resets'] - fixtures['control']}
        uneven = next((arm for arm, count in packets.items() if count % per_reset), None) if per_reset > 1 else None
        if uneven:
            where = f' in {run.key}' if len(runs) > 1 else ''
            return replace(base, status='alert',
                           explanation=f'{packets[uneven]:g} {uneven} clear-cooldown packets beyond the fixture '
                                       f'resets, not a multiple of the {per_reset} packets of one reset{where}')
        for mark, value in found.items():
            values[mark] += value
    trials = values['treatment hits'] - values['control hits']
    events = (values['treatment resets'] - values['control resets'] - fixtures['treatment'] * len(runs)) / per_reset
    expected = float(model['chance_pct']) / 100
    status, low, high, why = judged_arm_rate(events, trials, int(model['minimum_trials']), expected,
                                             model.get('residual'))
    if not two_rate:
        control = (f'exactly one packet per fixture reset in the control ({fixtures["control"] * len(runs):g}), '
                   f'{fixtures["treatment"] * len(runs):g} fixture packets subtracted with the talent'
                   if fixtures['control'] else 'no reset in the control')
        packets = f'; {per_reset} clear-cooldown packets per reset' if per_reset > 1 else ''
        return replace(base, status=status, measured=events / trials if trials > 0 else None, expected=expected,
                       low=low, high=high, detail={'resets': events, 'hits': trials},
                       explanation=f'{control} ({values["control hits"]:g} hits){packets}; {events:g} resets in '
                                   f'{trials:g} hits with the talent' + (f' over {len(runs)} pooled parts'
                                                                          if len(runs) > 1 else '') + f': {why}')
    ctrl_trials = values['control hits']
    ctrl_events = (values['control resets'] - fixtures['control'] * len(runs)) / per_reset
    ctrl_expected = float(model['control_chance_pct']) / 100
    ctrl_status, ctrl_low, ctrl_high, ctrl_why = judged_arm_rate(
        ctrl_events, ctrl_trials, int(model['control_minimum_trials']), ctrl_expected, model.get('control_residual'))
    separation = ''
    if ctrl_low is not None and low is not None:
        separated = ctrl_high < low if expected > ctrl_expected else high < ctrl_low
        if not separated:
            status = 'alert'
            separation = '; control and treatment intervals overlap'
    combined = min((ctrl_status, status), key=STATUS_ORDER.index)
    ctrl_rate = ctrl_events / ctrl_trials if ctrl_trials > 0 else None
    treat_rate = events / trials if trials > 0 else None
    delta = treat_rate - ctrl_rate if ctrl_rate is not None and treat_rate is not None else None
    parts_note = f' over {len(runs)} pooled parts' if len(runs) > 1 else ''
    delta_note = f'; delta {delta:+.4f} (expected {expected - ctrl_expected:+.4f})' if delta is not None else ''
    return replace(base, status=combined, measured=treat_rate, expected=expected, low=low, high=high,
                   detail={'control_resets': ctrl_events, 'control_hits': ctrl_trials, 'control_rate': ctrl_rate,
                           'resets': events, 'hits': trials, 'delta': delta},
                   explanation=f'control {ctrl_events:g} resets in {ctrl_trials:g} hits{parts_note}: {ctrl_why}; '
                               f'treatment {events:g} resets in {trials:g} hits{parts_note}: {why}'
                               f'{delta_note}{separation}')


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return cooldown_reset_rate_scenario(class_file, cooldown_reset_rate_spec(entry))


def label(entry: dict) -> list[str]:
    return [f"{entry['spell']} behaviour_metric_delta {entry.get('label_suffix', 'reset_rate')}"]


JUDGES = {BEHAVIOUR_METRIC_DELTA: cooldown_reset_rate_verdict}
POOLED_JUDGE = cooldown_reset_rate_pooled_verdict
