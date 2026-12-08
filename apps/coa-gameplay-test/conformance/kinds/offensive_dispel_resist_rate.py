from dataclasses import dataclass, replace
from functools import cache
import math
from pathlib import Path
from statistics import NormalDist

from behaviours import (BEHAVIOUR_METRIC_DELTA, STRIKER, STRIKER_DISTANCE, STRIKER_HEALTH, behaviour_entry,
                        gate_cast_steps, prose_rule, required_aura_steps, waited_ms)
from compare import Run, Verdict, banded_rate, missing_measurement, rate_judgement
from hits import MAX_SCENARIO_MS, timed
from procs import Z_99, rate_band, wilson_interval
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records
from values import ALLY, MAX_SCENARIO_STEPS, Expectation, dataset, facts_of

KIND = 'offensive_dispel_resist_rate'
ORDER = 56
CONTROL, TREATMENT, GATE_OFF = 'control', 'treatment', 'gate_off'
TREATMENT_CONTROL = 'treatment_control'
TREATMENT_CAST = 'treatment_cast'
STRIKER_ENTRY = 36
DEFAULT_DISPEL_SPELL = 527
SPELL_EFFECT_DISPEL = 38
DISPEL_NONE = 0
DISPEL_MAGIC = 1
SPELL_AURA_MOD_DISPEL_RESIST = 235
GATE_SETTLE_MS = 500
CONTROL_MIN_TRIALS = 50
DEFAULT_RESIDUAL = 1e-3
PAIR_RUNS = 2
TAIL_SDS = 14
TARGETS = (CASTER, ALLY)
ALLY_DY_YD = 2.0


@dataclass(frozen=True)
class OffensiveDispelResistSpec:
    spell: int
    name: str
    quote: str
    label_suffix: str
    buff_spell: int
    treatment_resist_pct: float
    control_resist_pct: float = 0.0
    dispel_spell: int = DEFAULT_DISPEL_SPELL
    target: str = CASTER
    learn: tuple[int, ...] = ()
    gate_cast: int | None = None
    gate_settle_ms: int = GATE_SETTLE_MS
    clear_auras: tuple[int, ...] = ()
    parts: int = 1
    residual: float = DEFAULT_RESIDUAL
    trials: int | None = None
    control_trials: int | None = None
    buff_source: str = ''
    gate_auras: tuple[tuple[int, int], ...] = ()
    control_buff_spell: int | None = None
    gate_renew_every: int | None = None
    cast_buff: bool = False
    control_buff: int | None = None
    cast_power: int | None = None


def clamped_survive_rate(resist_pct: float) -> float:
    return min(100.0, max(0.0, float(resist_pct))) / 100.0


def arm_band(rate: float) -> float:
    return rate_band(rate) if 0.0 < rate < 1.0 else 0.0


def residual_z(residual: float) -> float:
    return NormalDist().inv_cdf(1 - residual / 2)


def band_trials(rate: float, residual: float) -> int:
    return math.ceil(rate * (1 - rate) * ((Z_99 + residual_z(residual)) / rate_band(rate)) ** 2)


def binomial_pmf(events: int, trials: int, rate: float) -> float:
    return math.exp(math.lgamma(trials + 1) - math.lgamma(events + 1) - math.lgamma(trials - events + 1)
                    + events * math.log(rate) + (trials - events) * math.log(1 - rate))


def judged_arm(survived: int, trials: int, minimum: int, expected: float) -> tuple[str, float | None,
                                                                                   float | None, str]:
    if trials <= 0:
        return 'unmeasured', None, None, 'no trial'
    if trials < minimum:
        if 0.0 < expected < 1.0:
            low, high = wilson_interval(survived, trials)
            return 'insufficient_trials', low, high, (f'rate {survived / trials:.4f} [{low:.4f}, {high:.4f}]: '
                                                      f'fewer than the {minimum} trials the rate needs')
        return 'insufficient_trials', None, None, (f'rate {survived / trials:.4f}, {survived} of {trials} survived: '
                                                   f'fewer than the {minimum} trials needed')
    if expected <= 0.0:
        status = 'ok' if survived == 0 else 'alert'
        return status, 0.0, 0.0, f'rate {survived / trials:.4f}, {survived} of {trials} survived against clamped 0.0000'
    if expected >= 1.0:
        status = 'ok' if survived == trials else 'alert'
        return status, 1.0, 1.0, f'rate {survived / trials:.4f}, {survived} of {trials} survived against clamped 1.0000'
    status, low, high, why = rate_judgement(survived, trials, minimum, expected)
    if low is not None:
        return banded_rate(status, low, high, expected, why)
    return status, low, high, why


@cache
def exact_false_fail(trials: int, rate: float) -> float:
    if rate <= 0.0 or rate >= 1.0:
        return 0.0
    spread = TAIL_SDS * math.sqrt(trials * rate * (1 - rate))
    low, high = max(0, int(trials * rate - spread)), min(trials, int(trials * rate + spread))
    return sum(binomial_pmf(survived, trials, rate) for survived in range(low, high + 1)
               if judged_arm(survived, trials, trials, rate)[0] != 'ok')


@cache
def exact_false_pass(trials: int, true_rate: float, expected_rate: float) -> float:
    if expected_rate <= 0.0:
        return (1.0 - true_rate) ** trials
    if expected_rate >= 1.0:
        return true_rate ** trials
    if true_rate <= 0.0:
        return 1.0 if judged_arm(0, trials, trials, expected_rate)[0] == 'ok' else 0.0
    if true_rate >= 1.0:
        return 1.0 if judged_arm(trials, trials, trials, expected_rate)[0] == 'ok' else 0.0
    band = arm_band(expected_rate)
    low = max(0, int(math.floor(trials * (expected_rate - band))) - 2)
    high = min(trials, int(math.ceil(trials * (expected_rate + band))) + 2)
    return sum(binomial_pmf(survived, trials, true_rate) for survived in range(low, high + 1)
               if judged_arm(survived, trials, trials, expected_rate)[0] == 'ok')


def pair_false_pass(trials: int, true_rate: float, expected_rate: float) -> float:
    return exact_false_pass(trials, true_rate, expected_rate) ** PAIR_RUNS


def boundary_trials_needed(other_rate: float, expected_rate: float, residual: float) -> int:
    mismatch = 1.0 - other_rate if expected_rate <= 0.0 else other_rate
    if mismatch <= 0.0:
        return CONTROL_MIN_TRIALS
    if mismatch >= 1.0:
        return CONTROL_MIN_TRIALS
    single_target = math.sqrt(residual)
    return max(CONTROL_MIN_TRIALS, math.ceil(math.log(single_target) / math.log(mismatch)))


@cache
def split_interior_trials(rate: float, residual: float, parts: int) -> int:
    per_part = max(1, math.ceil(band_trials(rate, residual) / parts))
    while exact_false_fail(per_part * parts, rate) > residual:
        per_part += 1
    return per_part


def split_arm_trials(rate: float, other_rate: float, ff_budget: float, fp_budget: float, parts: int) -> int:
    if 0.0 < rate < 1.0:
        per_part = split_interior_trials(rate, ff_budget, parts)
        while pair_false_pass(per_part * parts, other_rate, rate) > fp_budget:
            per_part += 1
            if per_part * parts > MAX_SCENARIO_STEPS * parts:
                break
        return per_part
    return math.ceil(boundary_trials_needed(other_rate, rate, fp_budget) / parts)


def spec_arms(spec: OffensiveDispelResistSpec) -> tuple[str, ...]:
    return (CONTROL, TREATMENT, GATE_OFF) if spec.gate_cast is not None else (CONTROL, TREATMENT)


def arm_rates(spec: OffensiveDispelResistSpec) -> dict[str, float]:
    control = clamped_survive_rate(spec.control_resist_pct)
    treatment = clamped_survive_rate(spec.treatment_resist_pct)
    rates = {CONTROL: control, TREATMENT: treatment}
    if spec.gate_cast is not None:
        rates[GATE_OFF] = control
    return rates


def arm_trials(spec: OffensiveDispelResistSpec) -> dict[str, int]:
    rates = arm_rates(spec)
    control_rate, treatment_rate = rates[CONTROL], rates[TREATMENT]
    interior = sum(1 for rate in rates.values() if 0.0 < rate < 1.0)
    ff_budget = spec.residual / (PAIR_RUNS * max(1, interior))
    fp_budget = spec.residual
    auto_control = split_arm_trials(control_rate, treatment_rate, ff_budget, fp_budget, spec.parts)
    auto_treatment = split_arm_trials(treatment_rate, control_rate, ff_budget, fp_budget, spec.parts)
    control = auto_control if spec.control_trials is None else spec.control_trials
    treatment = auto_treatment if spec.trials is None else spec.trials
    trials = {CONTROL: control, TREATMENT: treatment}
    if spec.gate_cast is not None:
        trials[GATE_OFF] = control
    return trials


def arm_risk(spec: OffensiveDispelResistSpec) -> dict:
    rates = arm_rates(spec)
    trials = arm_trials(spec)
    ff = {arm: exact_false_fail(trials[arm] * spec.parts, rates[arm]) for arm in spec_arms(spec)}
    fp = {
        CONTROL: pair_false_pass(trials[CONTROL] * spec.parts, rates[TREATMENT], rates[CONTROL]),
        TREATMENT: pair_false_pass(trials[TREATMENT] * spec.parts, rates[CONTROL], rates[TREATMENT]),
    }
    if GATE_OFF in rates:
        fp[GATE_OFF] = pair_false_pass(trials[GATE_OFF] * spec.parts, rates[TREATMENT], rates[GATE_OFF])
    return {'false_fail': ff, 'false_fail_pair': PAIR_RUNS * sum(ff.values()),
            'false_pass_pair': fp, 'max_false_pass_pair': max(fp.values())}


def parse_gate_auras(spell: int, raw) -> tuple[tuple[int, int], ...]:
    if raw is None:
        return ()
    if not isinstance(raw, list):
        raise ValueError(f'{spell} {KIND} gate_auras must be a list of [spell, stacks] pairs, not {raw!r}')
    parsed: list[tuple[int, int]] = []
    for item in raw:
        if not isinstance(item, list) or len(item) != 2 or any(type(v) is not int for v in item) \
                or item[0] <= 0 or item[1] < 0:
            raise ValueError(f'{spell} {KIND} gate_auras item must be [positive_spell_id, non_negative_stacks], '
                             f'not {item!r}')
        parsed.append((item[0], item[1]))
    return tuple(parsed)


def parse_gate_renew_every(spell: int, raw) -> int | None:
    if raw is None:
        return None
    if type(raw) is not int or raw < 1:
        raise ValueError(f'{spell} {KIND} gate_renew_every must be a positive whole number of trials, not {raw!r}')
    return raw


def parse_cast_buff(spell: int, raw) -> bool:
    if raw is None:
        return False
    if type(raw) is not bool:
        raise ValueError(f'{spell} {KIND} cast_buff must be true or false, not {raw!r}')
    return raw


def check_cast_buff(spec: OffensiveDispelResistSpec):
    if not spec.cast_buff:
        if spec.control_buff is not None or spec.cast_power is not None:
            raise ValueError(f'{spec.spell} {KIND} control_buff and cast_power belong to a cast_buff entry')
        return
    if spec.cast_power is not None and spec.cast_power < 0:
        raise ValueError(f'{spec.spell} {KIND} cast_power is a power of at least 0')
    if spec.control_buff is None:
        raise ValueError(f'{spec.spell} {KIND} cast_buff needs control_buff, the Magic buff the control arm has '
                         f'dispelled without {spec.spell}')
    if spec.gate_cast is not None or spec.gate_auras or spec.control_buff_spell is not None \
            or spec.target != CASTER or spec.control_buff in (spec.buff_spell, spec.spell):
        raise ValueError(f'{spec.spell} {KIND} cast_buff casts {spec.spell} itself at the caster: no gate_cast, '
                         f'gate_auras, control_buff_spell or ally target, and control_buff is another buff than '
                         f'buff_spell')


def treatment_resist_pct(entry: dict) -> float:
    if 'treatment_resist_pct' not in entry and entry.get('control_buff_spell') is not None:
        return 100.0
    return float(entry['treatment_resist_pct'])


def resisted_buff(spec: OffensiveDispelResistSpec) -> bool:
    return spec.control_buff_spell is not None and 0.0 < clamped_survive_rate(spec.treatment_resist_pct) < 1.0


def check_undispellable(spec: OffensiveDispelResistSpec):
    if spec.control_buff_spell is None:
        return
    if spec.control_buff_spell == spec.buff_spell or spec.gate_cast is not None:
        raise ValueError(f'{spec.spell} {KIND} control_buff_spell is another buff than buff_spell, without gate_cast')
    if clamped_survive_rate(spec.control_resist_pct) != 0.0 or clamped_survive_rate(spec.treatment_resist_pct) == 0.0:
        raise ValueError(f'{spec.spell} {KIND} control_buff_spell judges a dispelled control buff (survive rate 0) '
                         f'against an undispellable buff (survive rate 1) or a buff that carries its own dispel '
                         f'resistance (interior survive rate)')


def offensive_dispel_resist_spec(entry: dict) -> OffensiveDispelResistSpec:
    spell = int(entry['spell'])
    gate_auras = parse_gate_auras(spell, entry.get('gate_auras'))
    spec = OffensiveDispelResistSpec(
        spell, entry['name'], entry['quote'], entry['label_suffix'], int(entry['buff_spell']),
        treatment_resist_pct(entry), float(entry.get('control_resist_pct', 0.0)),
        int(entry.get('dispel_spell', DEFAULT_DISPEL_SPELL)), entry.get('target', CASTER),
        tuple(int(item) for item in entry.get('learn', ())),
        None if entry.get('gate_cast') is None else int(entry['gate_cast']),
        int(entry.get('gate_settle_ms', GATE_SETTLE_MS)),
        tuple(int(aura) for aura in entry.get('clear_auras', ())),
        int(entry.get('parts', 1)), float(entry.get('residual', DEFAULT_RESIDUAL)),
        None if entry.get('trials') is None else int(entry['trials']),
        None if entry.get('control_trials') is None else int(entry['control_trials']),
        str(entry.get('buff_source', '')),
        gate_auras,
        None if entry.get('control_buff_spell') is None else int(entry['control_buff_spell']),
        parse_gate_renew_every(spell, entry.get('gate_renew_every')),
        parse_cast_buff(spell, entry.get('cast_buff')),
        None if entry.get('control_buff') is None else int(entry['control_buff']),
        None if entry.get('cast_power') is None else int(entry['cast_power']))
    check_undispellable(spec)
    check_cast_buff(spec)
    if spec.gate_auras and spec.gate_cast is None:
        raise ValueError(f'{spell} {KIND} gate_auras requires gate_cast')
    if spec.gate_renew_every is not None and spec.gate_cast is None:
        raise ValueError(f'{spell} {KIND} gate_renew_every requires gate_cast')
    if spec.target not in TARGETS:
        raise ValueError(f'{spell} {KIND} target must be one of {TARGETS}, not {spec.target!r}')
    if spec.parts < 1 or not 0 < spec.residual < 1 or spec.gate_settle_ms < 0:
        raise ValueError(f'{spell} {KIND} needs parts >= 1, residual in (0, 1) and non-negative gate_settle_ms')
    if spec.spell in spec.learn:
        raise ValueError(f'{spell} {KIND} learns {spec.spell} only between the control and treatment arms')
    if spec.trials is not None and spec.trials < 1:
        raise ValueError(f'{spell} {KIND} trials must be positive, not {spec.trials}')
    if spec.control_trials is not None and spec.control_trials < 1:
        raise ValueError(f'{spell} {KIND} control_trials must be positive, not {spec.control_trials}')
    control_rate = clamped_survive_rate(spec.control_resist_pct)
    treatment_rate = clamped_survive_rate(spec.treatment_resist_pct)
    if control_rate == treatment_rate:
        raise ValueError(f'{spell} {KIND} clamped survive rates are identical ({control_rate:.4f} vs '
                         f'{treatment_rate:.4f}): nothing to tell apart')
    band_gap = arm_band(control_rate) + arm_band(treatment_rate)
    if abs(treatment_rate - control_rate) <= band_gap + 1e-12:
        raise ValueError(f'{spell} {KIND} clamped survive rates {control_rate:.4f} and {treatment_rate:.4f} '
                         f'are within their combined G-20 bands ({band_gap:.4f}) and cannot be told apart')
    risk = arm_risk(spec)
    if risk['false_fail_pair'] > spec.residual:
        raise ValueError(f'{spell} {KIND} conformant pair false-fail probability {risk["false_fail_pair"]:.2e} '
                         f'exceeds residual {spec.residual:.1e}: increase trials or parts')
    if risk['max_false_pass_pair'] > spec.residual:
        raise ValueError(f'{spell} {KIND} pair false-pass probability {risk["max_false_pass_pair"]:.2e} '
                         f'exceeds residual {spec.residual:.1e}: rates {control_rate:.4f} and {treatment_rate:.4f} '
                         f'cannot be told apart at the given sample')
    for arm, count in arm_trials(spec).items():
        if count * spec.parts < CONTROL_MIN_TRIALS:
            raise ValueError(f'{spell} {KIND} {arm} plans {count * spec.parts} trials across {spec.parts} part(s), '
                             f'below the minimum {CONTROL_MIN_TRIALS}')
    return spec


def check_label(spec: OffensiveDispelResistSpec, suffix: str = '') -> str:
    return f'{spec.spell} {BEHAVIOUR_METRIC_DELTA} {spec.label_suffix}{suffix}'


def read_label(prefix: str, arm: str, trial: int) -> str:
    return f'{prefix} {arm} {trial} survived'


def gate_label(prefix: str, arm: str, edge: str) -> str:
    return f'{prefix} {arm} gate {edge}'


def clear_steps(spec: OffensiveDispelResistSpec) -> list[dict]:
    steps = [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': 0, 'target': spec.target}
             for aura in spec.clear_auras]
    buffs = (spec.buff_spell,) if spec.control_buff_spell is None else (spec.buff_spell, spec.control_buff_spell)
    if spec.cast_buff:
        buffs = (spec.buff_spell, spec.spell, spec.control_buff)
    for buff in buffs:
        steps.append({'action': 'set_aura', 'actor': CASTER, 'spell': buff, 'stacks': 0,
                      'target': spec.target, 'caster': CASTER})
    return steps


def applied_buff(spec: OffensiveDispelResistSpec, arm: str) -> int:
    if spec.cast_buff and arm == CONTROL:
        return spec.control_buff
    return spec.control_buff_spell if arm == CONTROL and spec.control_buff_spell is not None else spec.buff_spell


def co_applied(spec: OffensiveDispelResistSpec, arm: str) -> bool:
    return arm == TREATMENT and spec.control_buff_spell is not None and not resisted_buff(spec)


def renewal_trials(spec: OffensiveDispelResistSpec, arm: str, count: int) -> range:
    if spec.gate_renew_every is None or arm == GATE_OFF:
        return range(0)
    return range(spec.gate_renew_every + 1, count + 1, spec.gate_renew_every)


def gate_on_steps(records: Records, spec: OffensiveDispelResistSpec) -> list[dict]:
    steps = [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.gate_cast}]
    steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': stacks}
              for aura, stacks in spec.gate_auras]
    steps += required_aura_steps(facts_of(records, spec.gate_cast))
    steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.gate_cast, 'target': CASTER})
    if spec.gate_settle_ms:
        steps.append({'action': 'wait', 'label': f'{KIND} gate settle', 'ms': spec.gate_settle_ms})
    return steps


def cast_label(prefix: str, trial: int) -> str:
    return f'{prefix} {TREATMENT_CAST} {trial} survived'


def before_label(prefix: str, trial: int) -> str:
    return f'{prefix} {TREATMENT_CAST} {trial} before'


def cast_trial_steps(records: Records, spec: OffensiveDispelResistSpec, prefix: str, trial: int) -> list[dict]:
    steps = [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': 0, 'target': spec.target,
              'caster': CASTER} for aura in (spec.spell, spec.buff_spell)]
    if spec.cast_power is not None:
        steps.append({'action': 'set_power', 'actor': CASTER, 'power': facts_of(records, spec.spell).power_type,
                      'value': spec.cast_power})
    steps += gate_cast_steps(records, spec.spell)
    if spec.gate_settle_ms:
        steps.append({'action': 'wait', 'label': f'{KIND} cast settle', 'ms': spec.gate_settle_ms})
    steps.append(measurement(before_label(prefix, trial), spec.target, 'aura', spell=spec.buff_spell))
    steps.append({'action': 'cast', 'actor': STRIKER, 'spell': spec.dispel_spell, 'target': spec.target})
    steps.append(measurement(read_label(prefix, TREATMENT, trial), spec.target, 'aura', spell=spec.buff_spell))
    steps.append(measurement(cast_label(prefix, trial), spec.target, 'aura', spell=spec.spell))
    return steps


def arm_steps(records: Records, spec: OffensiveDispelResistSpec, arm: str, count: int) -> list[dict]:
    prefix = check_label(spec)
    steps = clear_steps(spec)
    if spec.cast_buff and arm == TREATMENT:
        for trial in range(1, count + 1):
            steps += cast_trial_steps(records, spec, prefix, trial)
        return steps + clear_steps(spec)
    if spec.gate_cast is not None:
        gate_auras = [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': stacks}
                      for aura, stacks in spec.gate_auras]
        if arm == GATE_OFF:
            steps.append({'action': 'set_aura', 'actor': CASTER, 'spell': spec.gate_cast, 'stacks': 0})
            steps += gate_auras
            if spec.gate_settle_ms:
                steps.append({'action': 'wait', 'label': f'{KIND} gate off settle', 'ms': spec.gate_settle_ms})
        else:
            steps += gate_on_steps(records, spec)
        steps.append(measurement(gate_label(prefix, arm, 'before'), CASTER, 'aura', spell=spec.gate_cast))
    buff = applied_buff(spec, arm)
    renewals = renewal_trials(spec, arm, count)
    for trial in range(1, count + 1):
        if trial in renewals:
            steps += gate_on_steps(records, spec)
            steps.append(measurement(gate_label(prefix, arm, f'renewed before trial {trial}'), CASTER, 'aura',
                                     spell=spec.gate_cast))
        steps.append({'action': 'set_aura', 'actor': CASTER, 'spell': buff, 'stacks': 1,
                      'target': spec.target, 'caster': CASTER})
        if co_applied(spec, arm):
            steps.append({'action': 'set_aura', 'actor': CASTER, 'spell': spec.control_buff_spell, 'stacks': 1,
                          'target': spec.target, 'caster': CASTER})
        steps.append({'action': 'cast', 'actor': STRIKER, 'spell': spec.dispel_spell, 'target': spec.target})
        steps.append(measurement(read_label(prefix, arm, trial), spec.target, 'aura', spell=buff))
        if co_applied(spec, arm):
            steps.append(measurement(read_label(prefix, TREATMENT_CONTROL, trial), spec.target, 'aura',
                                     spell=spec.control_buff_spell))
    if spec.gate_cast is not None:
        steps.append(measurement(gate_label(prefix, arm, 'after'), CASTER, 'aura', spell=spec.gate_cast))
        if arm != GATE_OFF:
            steps.append({'action': 'set_aura', 'actor': CASTER, 'spell': spec.gate_cast, 'stacks': 0})
    return steps + clear_steps(spec)


def scenario_steps(records: Records, class_file: dict, spec: OffensiveDispelResistSpec) -> list[dict]:
    steps = base_steps(class_file)
    if spec.target == ALLY:
        steps += [{'action': 'relocate', 'actor': ALLY, 'dy': ALLY_DY_YD},
                  {'action': 'group', 'actor': CASTER, 'target': ALLY}]
    steps += [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in spec.learn]
    trials = arm_trials(spec)
    steps += arm_steps(records, spec, CONTROL, trials[CONTROL])
    steps.append({'action': 'learn', 'actor': CASTER, 'spell': spec.spell})
    steps += arm_steps(records, spec, TREATMENT, trials[TREATMENT])
    if spec.gate_cast is not None:
        steps += arm_steps(records, spec, GATE_OFF, trials[GATE_OFF])
    return steps


def residual_text(value: float) -> str:
    return f'{value:.1e}'


def scenario_contract(spec: OffensiveDispelResistSpec) -> str:
    rates = arm_rates(spec)
    trials = arm_trials(spec)
    risk = arm_risk(spec)
    holder = 'a grouped ally player' if spec.target == ALLY else 'the caster'
    buff_note = f' ({spec.buff_source})' if spec.buff_source else ''
    gate_note = (f' Gate {spec.gate_cast} is cast before control and treatment (read present before and after each '
                 f'arm) and removed before gate_off (read absent before and after: {trials[GATE_OFF]} trials/part, '
                 f'expected survive rate {rates[GATE_OFF]:.4f}).' if spec.gate_cast is not None else '')
    if spec.gate_renew_every is not None:
        gate_note += (f' The gate is cast again before every trial that follows {spec.gate_renew_every} trials of a '
                      f'control or treatment arm, and read present after each renewal, so a gate that outlasts its '
                      f'own duration cannot run out inside an arm.')
    if resisted_buff(spec):
        return resisted_contract(spec, holder, buff_note, trials, risk)
    if spec.control_buff_spell is not None:
        return undispellable_contract(spec, holder, buff_note, trials, risk)
    if spec.cast_buff:
        return cast_buff_contract(spec, buff_note, rates, trials, risk)
    return (f'Offensive dispel survival through Aura::CalcDispelChance (SpellAuras.cpp:1153-1178, resistChance clamped '
            f'to [0, 100], survive rate = clamp(resist, 0, 100) / 100): positive Magic buff {spec.buff_spell}'
            f'{buff_note} is applied to {holder} (caster = caster) before each trial, and a stationary passive '
            f'hostile striker (creature {STRIKER_ENTRY}, spell_hit_bonus 100) casts {spec.dispel_spell} at '
            f'{spec.target}; each trial reads aura {spec.buff_spell} on {spec.target} immediately after. Control: '
            f'{trials[CONTROL]} trials/part before {spec.spell} is learned (raw {spec.control_resist_pct:g}%, clamped '
            f'survive rate {rates[CONTROL]:.4f}). Then {spec.spell} is learned (a real learn). Treatment: '
            f'{trials[TREATMENT]} trials/part (raw {spec.treatment_resist_pct:g}%, clamped survive rate '
            f'{rates[TREATMENT]:.4f}).{gate_note} Pooled over {spec.parts} part(s); interior rates judged by Wilson '
            f'99% interval inside the G-20 band, clamped 0/1 rates by exact survival. Residual per counted pair of '
            f'{PAIR_RUNS} runs (exact binomial): conformant false-fail {residual_text(risk["false_fail_pair"])}, '
            f'cross-arm false-pass at most {residual_text(risk["max_false_pass_pair"])} (target <= '
            f'{residual_text(spec.residual)}).')


def cast_buff_contract(spec: OffensiveDispelResistSpec, buff_note: str, rates: dict, trials: dict,
                       risk: dict) -> str:
    power = '' if spec.cast_power is None else f' (the caster\'s power is set to {spec.cast_power} first)'
    return (f'Dispel survival of a buff a real cast puts on the caster: a stationary passive hostile striker (creature '
            f'{STRIKER_ENTRY}, spell_hit_bonus 100) casts {spec.dispel_spell} at the caster once per trial. Control: '
            f'{trials[CONTROL]} trials/part before {spec.spell} is learned, the Magic buff {spec.control_buff} alone '
            f'(applied with caster = caster before each trial), expected survive rate {rates[CONTROL]:.4f} (the '
            f'dispel lands). Then {spec.spell} is learned (a real learn). Treatment: {trials[TREATMENT]} trials/part, '
            f'each removing {spec.spell} and {spec.buff_spell}, resetting the cooldown of {spec.spell} and casting it '
            f'at the caster afresh{power}, so every trial draws a new dispel candidate list; after '
            f'{spec.gate_settle_ms} ms '
            f'aura {spec.buff_spell} is read on the caster (it must be there), the dispel is cast and aura '
            f'{spec.buff_spell}{buff_note} is read on the caster (judged, raw '
            f'{spec.treatment_resist_pct:g}%, expected survive rate {rates[TREATMENT]:.4f}), and aura {spec.spell} is '
            f'read beside it (recorded in the verdict, not judged). Pooled over {spec.parts} part(s); interior rates '
            f'judged by Wilson 99% interval inside the G-20 band, clamped 0/1 rates by exact survival. Residual per '
            f'counted pair of {PAIR_RUNS} runs (exact binomial): conformant false-fail '
            f'{residual_text(risk["false_fail_pair"])}, cross-arm false-pass at most '
            f'{residual_text(risk["max_false_pass_pair"])} (target <= {residual_text(spec.residual)}).')


def undispellable_contract(spec: OffensiveDispelResistSpec, holder: str, buff_note: str, trials: dict,
                           risk: dict) -> str:
    return (f'Undispellable buff against a dispelled control: Spell::EffectDispel (SpellEffects.cpp:3652) takes its '
            f'list from Unit::GetDispellableAuraList (Unit.cpp:6834-6873), which keeps only auras whose '
            f'GetDispelMask() meets the dispel mask, and buff {spec.buff_spell}{buff_note} has Dispel 0 in '
            f'Spell.dbc while the control buff {spec.control_buff_spell} is a Magic buff (Dispel 1). A stationary '
            f'passive hostile striker (creature {STRIKER_ENTRY}, spell_hit_bonus 100) casts {spec.dispel_spell} at '
            f'{spec.target} ({holder}), and the buffs are applied with caster = caster before each trial and read '
            f'right after. Control: {trials[CONTROL]} trials/part before {spec.spell} is learned, the control buff '
            f'{spec.control_buff_spell} alone, expected survive rate 0.0000 (the dispel lands). Then {spec.spell} is '
            f'learned (a real learn). Treatment: {trials[TREATMENT]} trials/part with {spec.buff_spell} and '
            f'{spec.control_buff_spell} both applied: {spec.buff_spell} expected survive rate 1.0000 and '
            f'{spec.control_buff_spell} 0.0000 in the same trial, so every trial shows the dispel landed. Pooled '
            f'over {spec.parts} part(s), judged by exact survival. Residual per counted pair of {PAIR_RUNS} runs '
            f'(exact binomial): conformant false-fail {residual_text(risk["false_fail_pair"])}, cross-arm '
            f'false-pass at most {residual_text(risk["max_false_pass_pair"])} (target <= '
            f'{residual_text(spec.residual)}).')


def resisted_contract(spec: OffensiveDispelResistSpec, holder: str, buff_note: str, trials: dict, risk: dict) -> str:
    rate = clamped_survive_rate(spec.treatment_resist_pct)
    return (f'Buff carrying its own dispel resistance against a dispelled control: Spell::EffectDispel '
            f'(SpellEffects.cpp:3630) draws one aura at random from Unit::GetDispellableAuraList (Unit.cpp:6835-6898) '
            f'per removal the dispel spell grants and rolls Aura::CalcDispelChance (SpellAuras.cpp:1164-1189), '
            f'survive chance = clamp(resist, 0, 100) / 100 where an offensive dispel adds the target\'s total '
            f'SPELL_AURA_MOD_DISPEL_RESIST ({SPELL_AURA_MOD_DISPEL_RESIST}). Magic buff {spec.buff_spell}{buff_note} '
            f'carries that aura and Magic buff {spec.control_buff_spell} does not; {spec.dispel_spell} removes one '
            f'aura. A stationary passive hostile striker (creature {STRIKER_ENTRY}, spell_hit_bonus 100) casts '
            f'{spec.dispel_spell} at {spec.target} ({holder}); the buff of the arm is applied with caster = caster '
            f'before each trial and read right after, the other buff cleared. Control: {trials[CONTROL]} trials/part '
            f'before {spec.spell} is learned, {spec.control_buff_spell} alone, expected survive rate 0.0000 (the '
            f'dispel lands, and no other dispellable aura shares the draw: one would keep the control buff in about '
            f'half the trials). Then {spec.spell} is learned (a real learn). Treatment: {trials[TREATMENT]} '
            f'trials/part with {spec.buff_spell} as the only dispellable aura, so its one draw is certain and its '
            f'survive rate is the resist alone: raw {spec.treatment_resist_pct:g}%, expected {rate:.4f}. Pooled over '
            f'{spec.parts} part(s); the interior rate judged by Wilson 99% interval inside the G-20 band, the control '
            f'by exact survival. Residual per counted pair of {PAIR_RUNS} runs (exact binomial): conformant '
            f'false-fail {residual_text(risk["false_fail_pair"])}, cross-arm false-pass at most '
            f'{residual_text(risk["max_false_pass_pair"])} (target <= {residual_text(spec.residual)}).')


def dispel_of(records: Records, spell: int) -> int:
    return int(records.field('Spell', spell, 'Dispel') or 0)


def carries_dispel_resist(records: Records, spell: int) -> bool:
    return any(int(records.field('Spell', spell, f'EffectApplyAuraName[{index}]') or 0) == SPELL_AURA_MOD_DISPEL_RESIST
               for index in range(3))


def dispel_removals(records: Records, spell: int) -> int:
    return (int(records.field('Spell', spell, 'EffectBasePoints[0]') or 0)
            + int(records.field('Spell', spell, 'EffectDieSides[0]') or 0))


def validate_resisted(records: Records, spec: OffensiveDispelResistSpec):
    if dispel_of(records, spec.buff_spell) != DISPEL_MAGIC or not carries_dispel_resist(records, spec.buff_spell):
        raise ValueError(f'{spec.spell} {KIND} buff_spell {spec.buff_spell} with an interior treatment rate beside '
                         f'control_buff_spell must be a Magic buff (Dispel 1) carrying aura '
                         f'{SPELL_AURA_MOD_DISPEL_RESIST}')
    if carries_dispel_resist(records, spec.control_buff_spell):
        raise ValueError(f'{spec.spell} {KIND} control_buff_spell {spec.control_buff_spell} carries aura '
                         f'{SPELL_AURA_MOD_DISPEL_RESIST}: the control must be dispelled every time')
    if dispel_removals(records, spec.dispel_spell) != 1:
        raise ValueError(f'{spec.spell} {KIND} dispel_spell {spec.dispel_spell} must remove one aura per cast')


def validate_spells(records: Records, spec: OffensiveDispelResistSpec):
    if resisted_buff(spec):
        validate_resisted(records, spec)
        if dispel_of(records, spec.control_buff_spell) != DISPEL_MAGIC:
            raise ValueError(f'{spec.spell} {KIND} control_buff_spell {spec.control_buff_spell} is not '
                             f'Magic-dispellable (Dispel != 1)')
    elif spec.control_buff_spell is not None:
        if dispel_of(records, spec.buff_spell) != DISPEL_NONE:
            raise ValueError(f'{spec.spell} {KIND} buff_spell {spec.buff_spell} is dispellable (Dispel != 0): judge '
                             f'it without control_buff_spell')
        if dispel_of(records, spec.control_buff_spell) != DISPEL_MAGIC:
            raise ValueError(f'{spec.spell} {KIND} control_buff_spell {spec.control_buff_spell} is not '
                             f'Magic-dispellable (Dispel != 1)')
    elif dispel_of(records, spec.buff_spell) != DISPEL_MAGIC:
        raise ValueError(f'{spec.spell} {KIND} buff_spell {spec.buff_spell} is not Magic-dispellable (Dispel != 1)')
    if spec.control_buff is not None and dispel_of(records, spec.control_buff) != DISPEL_MAGIC:
        raise ValueError(f'{spec.spell} {KIND} control_buff {spec.control_buff} is not Magic-dispellable '
                         f'(Dispel != 1)')
    if int(records.field('Spell', spec.dispel_spell, 'Effect[0]') or 0) != SPELL_EFFECT_DISPEL or \
            int(records.field('Spell', spec.dispel_spell, 'EffectMiscValue[0]') or 0) != DISPEL_MAGIC or \
            float(records.field('Spell', spec.dispel_spell, 'Speed') or 0) != 0.0:
        raise ValueError(f'{spec.spell} {KIND} dispel_spell {spec.dispel_spell} must be an instant Magic dispel')


def offensive_dispel_resist_scenario(class_file: dict,
                                     spec: OffensiveDispelResistSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    validate_spells(records, spec)
    entry = behaviour_entry(records, spec.spell, spec.name, KIND, spec.quote, spec.treatment_resist_pct)
    steps = scenario_steps(records, class_file, spec)
    if len(steps) > MAX_SCENARIO_STEPS:
        raise ValueError(f'{spec.spell} {KIND} takes {len(steps)} steps, above {MAX_SCENARIO_STEPS}: add parts')
    players = [player_fixture(class_file)]
    if spec.target == ALLY:
        players.append({**player_fixture(class_file), 'id': ALLY})
    striker = {'id': STRIKER, 'owner': CASTER, 'entry': STRIKER_ENTRY, 'level': class_file['level'],
               'health': STRIKER_HEALTH, 'distance': STRIKER_DISTANCE, 'stationary': True, 'reaction': 0,
               'spell_hit_bonus': 100}
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour offensive dispel resist rate',
        'contract': scenario_contract(spec),
        'players': players,
        'creatures': [striker],
        'steps': steps}
    rates = arm_rates(spec)
    trials = arm_trials(spec)
    arms = [CONTROL, TREATMENT]
    if co_applied(spec, TREATMENT):
        rates[TREATMENT_CONTROL] = rates[CONTROL]
        trials[TREATMENT_CONTROL] = trials[TREATMENT]
        arms = [CONTROL, TREATMENT_CONTROL, TREATMENT]
    minimum = {arm: count * spec.parts for arm, count in trials.items()}
    common = {'kind': KIND, 'metric': 'aura', 'quote': entry.quote, 'prefix': check_label(spec),
              'rates': rates, 'trials': trials, 'minimum': minimum, 'gate_cast': spec.gate_cast}
    if spec.control_buff_spell is not None:
        common['control_buff_spell'] = spec.control_buff_spell
    if spec.gate_renew_every is not None:
        common['gate_renew_every'] = spec.gate_renew_every
    if spec.cast_buff:
        common['cast_aura'] = spec.spell
        common['cast_buff_spell'] = spec.buff_spell
    rule = prose_rule(entry.quote, spec.spell)
    expectations = [
        Expectation(check_label(spec), BEHAVIOUR_METRIC_DELTA, spec.spell, spec.buff_spell, None,
                    f'{rates[TREATMENT]:.4f}', rule, {**common, 'arms': arms})]
    if spec.gate_cast is not None:
        expectations.append(
            Expectation(check_label(spec, '_gate_off'), BEHAVIOUR_METRIC_DELTA, spec.spell, spec.buff_spell, None,
                        f'{rates[GATE_OFF]:.4f}', rule, {**common, 'arms': [CONTROL, GATE_OFF]}))
    return timed(scenario, waited_ms(steps), MAX_SCENARIO_MS), expectations


def arm_reads(run: Run, model: dict, arm: str) -> tuple[list[bool], str | None]:
    prefix = model['prefix']
    if model.get('gate_cast') is not None:
        want = 0 if arm == GATE_OFF else 1
        for edge in ('before', 'after'):
            label = gate_label(prefix, arm, edge)
            value = run.values.get(label)
            if value is None:
                return [], missing_measurement(run, label)
            if (value == 0) != (want == 0):
                state = 'absent' if want == 0 else 'present'
                return [], f'{arm} gate aura {model["gate_cast"]} read {value:g} ({edge}), expected {state}'
    if model.get('gate_renew_every') is not None and arm != GATE_OFF:
        every, count = int(model['gate_renew_every']), int(model['trials'][arm])
        for trial in range(every + 1, count + 1, every):
            label = gate_label(prefix, arm, f'renewed before trial {trial}')
            value = run.values.get(label)
            if value is None:
                return [], missing_measurement(run, label)
            if value == 0:
                return [], f'{arm} gate aura {model["gate_cast"]} read {value:g} after its renewal before trial {trial}'
    found = []
    for trial in range(1, int(model['trials'][arm]) + 1):
        label = read_label(prefix, arm, trial)
        value = run.values.get(label)
        if value is None:
            return [], missing_measurement(run, label)
        found.append(value > 0)
    return found, None


def cast_observation(runs: list[Run], model: dict) -> dict | str:
    present = trials = before = 0
    for run in runs:
        for trial in range(1, int(model['trials'][TREATMENT]) + 1):
            values = []
            for label in (cast_label(model['prefix'], trial), before_label(model['prefix'], trial)):
                value = run.values.get(label)
                if value is None:
                    return missing_measurement(run, label)
                values.append(value > 0)
            trials += 1
            present += values[0]
            before += values[1]
    return {'trials': trials, 'present': present, 'before': before}


def worst(statuses: list[str]) -> str:
    for status in ('unmeasured', 'alert', 'insufficient_trials', 'measured'):
        if status in statuses:
            return status
    return 'ok'


def offensive_dispel_resist_verdict(base: Verdict, runs: list[Run], model: dict) -> Verdict:
    counts = {arm: [0, 0] for arm in model['arms']}
    for run in runs:
        for arm in model['arms']:
            found, problem = arm_reads(run, model, arm)
            if problem is not None:
                return replace(base, status='unmeasured', explanation=problem)
            counts[arm][0] += len(found)
            counts[arm][1] += sum(found)
    rates = model['rates']
    statuses, parts, detail = [], [], {}
    for arm in model['arms']:
        trials, survived = counts[arm]
        expected = float(rates[arm])
        status, low, high, why = judged_arm(survived, trials, int(model['minimum'][arm]), expected)
        statuses.append(status)
        detail[arm] = {'trials': trials, 'survived': survived, 'low': low, 'high': high}
        parts.append(f'{arm} survived {survived} of {trials} against {expected:.4f}: {status}, {why}')
    judged = model['arms'][-1]
    trials, survived = counts[judged]
    if model.get('cast_aura') is not None:
        observed = cast_observation(runs, model)
        if isinstance(observed, str):
            return replace(base, status='unmeasured', explanation=observed)
        if observed['before'] < observed['trials']:
            return replace(base, status='unmeasured',
                           explanation=f'aura {model["cast_buff_spell"]} was on the caster before the dispel in '
                                       f'{observed["before"]} of {observed["trials"]} '
                                       f'treatment trials, so the cast did not put it there every time; '
                                       f'{"; ".join(parts)}')
        detail[TREATMENT_CAST] = observed
        parts.append(f'the cast aura {model["cast_aura"]} was present in {observed["present"]} of '
                     f'{observed["trials"]} treatment trials (recorded, not judged)')
    return replace(base, status=worst(statuses), measured=survived / trials if trials else None,
                   expected=float(rates[judged]), low=detail[judged]['low'], high=detail[judged]['high'],
                   detail={**detail, 'parts': len(runs)}, explanation='; '.join(parts))


def offensive_dispel_resist_single_verdict(base: Verdict, run: Run, model: dict) -> Verdict:
    return offensive_dispel_resist_verdict(base, [run], model)


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return offensive_dispel_resist_scenario(class_file, offensive_dispel_resist_spec(entry))


def label(entry: dict) -> list[str]:
    base = f"{entry['spell']} {BEHAVIOUR_METRIC_DELTA} {entry['label_suffix']}"
    return [base, f'{base}_gate_off'] if entry.get('gate_cast') is not None else [base]


JUDGES = {BEHAVIOUR_METRIC_DELTA: offensive_dispel_resist_single_verdict}
POOLED_JUDGE = offensive_dispel_resist_verdict
