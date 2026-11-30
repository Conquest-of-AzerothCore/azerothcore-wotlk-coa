from dataclasses import dataclass, replace
import math
from pathlib import Path

from behaviours import BEHAVIOUR_METRIC_DELTA, behaviour_entry, hit_ratio_cast, prose_rule, waited_ms
from compare import Run, Verdict, banded_rate, missing_measurement, rate_judgement
from hits import creature_fixture, timed
from procs import Z_99, band_trials_needed, rate_band, wilson_interval
from profile import (CASTER, DBC_DIR, base_steps, measurement, off_hand_steps, off_hand_weapon, one_hand_main,
                     player_fixture)
from tooltip import Records
from values import CAST_MARGIN_MS, Expectation, TARGET, armed_for, dataset, fixture_health_step

KIND = 'aura_keep_rate'
ORDER = 43
MAXIMUM_STEPS = 10000
CONTROL = 'control'
TREATMENT = 'treatment'
KEEP_METRIC = 'aura'
TAKEN_HIT_FIELD = 'taken_hit_consumer'
TAKEN_HIT_KEYS = frozenset({'striker_entry', 'spell', 'interval_ms'})
TAKEN_HIT_UNTRIGGERED = 'striker_untriggered'
STRIKER = 'striker'
MINIMUM_STRIKE_INTERVAL_MS = 500
LANDED_METRIC = 'spell_damage_count'


@dataclass(frozen=True)
class TakenHit:
    striker_entry: int
    spell: int
    interval_ms: int
    untriggered: bool = False


@dataclass(frozen=True)
class AuraKeepRateSpec:
    spell: int
    name: str
    quote: str
    aura: int
    consumer: int
    control_spell: int
    chance_pct: float
    trials: int
    control_trials: int
    control_auras: tuple[tuple[int, int], ...]
    learn: tuple[int, ...]
    off_hand_item: int | None = None
    parts: int = 1
    label_suffix: str = 'keep_rate'
    aura_stacks: int = 1
    treatment_setup_casts: tuple[int, ...] = ()
    taken_hit: TakenHit | None = None


def aura_keep_rate_spec(entry: dict) -> AuraKeepRateSpec:
    spec = AuraKeepRateSpec(int(entry['spell']), entry['name'], entry['quote'], int(entry['aura']),
                            int(entry['consumer']), int(entry['control_spell']), float(entry['chance_pct']),
                            int(entry['trials']), int(entry['control_trials']),
                            tuple((int(spell), int(stacks)) for spell, stacks in entry.get('control_auras', ())),
                            tuple(int(spell) for spell in entry.get('learn', ())),
                            None if entry.get('off_hand_item') is None else int(entry['off_hand_item']),
                            int(entry.get('parts', 1)), entry.get('label_suffix', 'keep_rate'),
                            int(entry.get('aura_stacks', 1)), treatment_setup_casts(entry),
                            taken_hit_consumer(entry))
    if spec.aura_stacks < 1:
        raise ValueError(f'{spec.spell} {KIND} sets aura_stacks of at least 1')
    if not 0 < spec.chance_pct < 100 or spec.trials < 1 or spec.control_trials < 1:
        raise ValueError(f'{spec.spell} {KIND} needs a keep chance below 100%, trials and control trials')
    if spec.taken_hit is not None:
        if spec.treatment_setup_casts or spec.off_hand_item is not None or spec.aura_stacks != 1:
            raise ValueError(f'{spec.spell} {KIND} {TAKEN_HIT_FIELD} takes no treatment_setup_casts or off_hand_item '
                             f'and one stack, so that a consumed stack reads the aura absent')
        if not spec.consumer == spec.control_spell == spec.taken_hit.spell:
            raise ValueError(f'{spec.spell} {KIND} {TAKEN_HIT_FIELD} makes the strike {spec.taken_hit.spell} the '
                             f'consumer and the control, so consumer and control_spell name it')
        if spec.spell in spec.learn:
            raise ValueError(f'{spec.spell} {KIND} {TAKEN_HIT_FIELD} learns {spec.spell} after the control arm, so '
                             f'learn must not list it')
        return spec
    if spec.treatment_setup_casts and spec.control_spell != spec.consumer:
        raise ValueError(f'{spec.spell} {KIND} treatment_setup_casts makes the control the consumer {spec.consumer} '
                         f'without them, so control_spell is the consumer')
    if not spec.treatment_setup_casts and spec.control_spell == spec.consumer:
        raise ValueError(f'{spec.spell} {KIND} needs a control spell other than the consumer {spec.consumer}')
    if spec.aura in spec.treatment_setup_casts:
        raise ValueError(f'{spec.spell} {KIND} casts the kept aura {spec.aura} as a treatment setup cast')
    return spec


def treatment_setup_casts(entry: dict) -> tuple[int, ...]:
    raw = entry.get('treatment_setup_casts', [])
    if not isinstance(raw, list) or any(type(spell) is not int or spell < 1 for spell in raw) \
            or len(set(raw)) != len(raw):
        raise ValueError(f'{entry["spell"]} {KIND} treatment_setup_casts is a list of distinct spell ids, not {raw!r}')
    return tuple(raw)


def taken_hit_consumer(entry: dict) -> TakenHit | None:
    raw = entry.get(TAKEN_HIT_FIELD)
    if raw is None:
        return None
    if not isinstance(raw, dict) or set(raw) - {TAKEN_HIT_UNTRIGGERED} != TAKEN_HIT_KEYS \
            or any(type(raw[key]) is not int or raw[key] < 1 for key in TAKEN_HIT_KEYS) \
            or raw['interval_ms'] < MINIMUM_STRIKE_INTERVAL_MS \
            or type(raw.get(TAKEN_HIT_UNTRIGGERED, False)) is not bool:
        raise ValueError(f'{entry["spell"]} {KIND} {TAKEN_HIT_FIELD} is {{"striker_entry": creature entry, "spell": '
                         f'strike spell, "interval_ms": at least {MINIMUM_STRIKE_INTERVAL_MS}, '
                         f'"{TAKEN_HIT_UNTRIGGERED}"?: true or false}}, not {raw!r}')
    return TakenHit(raw['striker_entry'], raw['spell'], raw['interval_ms'], raw.get(TAKEN_HIT_UNTRIGGERED, False))


def residual_failure(chance: float, trials: int) -> float | None:
    spread = math.sqrt(chance * (1 - chance) / trials)
    margin = rate_band(chance) - Z_99 * spread
    return math.erfc(margin / spread / math.sqrt(2)) if margin > 0 else None


def sizing_sentence(spec: AuraKeepRateSpec) -> str:
    chance, total = spec.chance_pct / 100, spec.trials * spec.parts
    needed = band_trials_needed(chance)
    residual = residual_failure(chance, total)
    if total < needed or residual is None:
        return (f' {total} casts over {spec.parts} part(s) are fewer than the {needed} the band needs: G-20 step 1, '
                f'effect present with its interval, not final.')
    return (f' {total} casts over {spec.parts} parts (the band needs {needed}): at a true {spec.chance_pct:g}% a '
            f'conformant server leaves the band with probability {residual:.1e} per run (normal approximation).')


def setup_sentence(records: Records, spec: AuraKeepRateSpec) -> str:
    if not spec.treatment_setup_casts:
        return ''
    return (f' Treatment setup: {list(spec.treatment_setup_casts)} are cast at the caster for real (harness cooldown '
            f'clear first) before the first treatment cast and again before any trial that would end later than '
            f'{CAST_MARGIN_MS} ms before the shortest of their durations; they are never set by a fixture. Each '
            f'treatment trial reads them on the caster before its cast, and a trial without one is no trial. The '
            f'control is the consumer without them: no control cast may keep {spec.aura}.')


def taken_hit_sentence(spec: AuraKeepRateSpec) -> str:
    if spec.taken_hit is None:
        return ''
    strike = spec.taken_hit
    return (f' Taken-hit consumer: a stationary passive {STRIKER} (entry {strike.striker_entry}) casts {strike.spell} '
            f'at the caster in every trial of both arms{untriggered_text(strike)}, the caster at full health of the '
            f'fixture before it and {spec.aura} removed and set again at {spec.aura_stacks} stack(s), so every trial '
            f'starts its full duration; {spec.aura} is read {strike.interval_ms} ms later '
            f'with the cumulative landed hits of {strike.spell} on the caster, and a trial whose strike did not land '
            f'exactly once is no trial. The control arm strikes before {spec.spell} is learned and must keep '
            f'{spec.aura} in no trial; {spec.spell} is learned between the arms.')


def untriggered_text(strike: TakenHit) -> str:
    return (' as an untriggered cast (TRIGGERED_NONE: a triggered strike carries TRIGGERED_DISALLOW_PROC_EVENTS and '
            'cannot proc an aura without PROC_ATTR_TRIGGERED_CAN_PROC)' if strike.untriggered else '')


def fixture_sentence(spec: AuraKeepRateSpec) -> str:
    return f' {spec.aura} is set at {spec.aura_stacks} stacks, the consumer\'s cost.' if spec.aura_stacks != 1 else ''


def label_prefix(spell: int, suffix: str) -> str:
    return f'{spell} {BEHAVIOUR_METRIC_DELTA} {suffix}'


def keep_label(prefix: str, arm: str, trial: int, read: str) -> str:
    return f'{prefix} {arm} {trial} {read}'


def setup_label(prefix: str, trial: int, spell: int) -> str:
    return keep_label(prefix, TREATMENT, trial, f'setup {spell}')


def setup_cast_steps(records: Records, spec: AuraKeepRateSpec) -> list[dict]:
    return [step for spell in spec.treatment_setup_casts for step in hit_ratio_cast(records, spell, target=CASTER)]


def setup_read_steps(spec: AuraKeepRateSpec, trial: int) -> list[dict]:
    prefix = label_prefix(spec.spell, spec.label_suffix)
    return [measurement(setup_label(prefix, trial, spell), CASTER, KEEP_METRIC, spell=spell)
            for spell in spec.treatment_setup_casts]


def treatment_steps(records: Records, spec: AuraKeepRateSpec) -> list[dict]:
    if not spec.treatment_setup_casts:
        return [step for trial in range(1, spec.trials + 1) for step in trial_steps(records, spec, TREATMENT, trial)]
    lasting = min(records.duration_ms(spell) for spell in spec.treatment_setup_casts) - CAST_MARGIN_MS
    recast = setup_cast_steps(records, spec)
    steps, since_cast = [], None
    for trial in range(1, spec.trials + 1):
        trial_part = setup_read_steps(spec, trial) + trial_steps(records, spec, TREATMENT, trial)
        if since_cast is None or since_cast + waited_ms(trial_part) > lasting:
            steps += recast
            since_cast = waited_ms(recast)
        steps += trial_part
        since_cast += waited_ms(trial_part)
    return steps


def landed_label(prefix: str, arm: str, trial: int) -> str:
    return keep_label(prefix, arm, trial, 'landed')


def landed_step(spec: AuraKeepRateSpec, arm: str, trial: int) -> dict:
    return measurement(landed_label(label_prefix(spec.spell, spec.label_suffix), arm, trial), CASTER, LANDED_METRIC,
                       spell=spec.taken_hit.spell, target=CASTER, caster=STRIKER)


def taken_hit_trial_steps(spec: AuraKeepRateSpec, arm: str, trial: int) -> list[dict]:
    fixtures = [] if arm == TREATMENT else [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': stacks}
                                            for aura, stacks in spec.control_auras]
    prefix = label_prefix(spec.spell, spec.label_suffix)
    return ([fixture_health_step(CASTER, 100)] + fixtures
            + [{'action': 'set_aura', 'actor': CASTER, 'spell': spec.aura, 'stacks': 0},
               {'action': 'set_aura', 'actor': CASTER, 'spell': spec.aura, 'stacks': spec.aura_stacks},
               {'action': 'cast', 'actor': STRIKER, 'spell': spec.taken_hit.spell, 'target': CASTER,
                **({'triggered': False} if spec.taken_hit.untriggered else {})},
               {'action': 'wait', 'ms': spec.taken_hit.interval_ms},
               measurement(keep_label(prefix, arm, trial, 'aura'), CASTER, KEEP_METRIC, spell=spec.aura),
               landed_step(spec, arm, trial)])


def taken_hit_arm_steps(spec: AuraKeepRateSpec, arm: str, trials: int) -> list[dict]:
    return [landed_step(spec, arm, 0)] + [step for trial in range(1, trials + 1)
                                           for step in taken_hit_trial_steps(spec, arm, trial)]


def striker_fixture(class_file: dict, spec: AuraKeepRateSpec) -> dict:
    from behaviours import STRIKER_DISTANCE, STRIKER_HEALTH
    return {'id': STRIKER, 'owner': CASTER, 'entry': spec.taken_hit.striker_entry, 'level': class_file['level'],
            'health': STRIKER_HEALTH, 'distance': STRIKER_DISTANCE, 'reaction': 0, 'stationary': True}


def trial_steps(records: Records, spec: AuraKeepRateSpec, arm: str, trial: int) -> list[dict]:
    spell = spec.consumer if arm == TREATMENT else spec.control_spell
    fixtures = [] if arm == TREATMENT else [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': stacks}
                                            for aura, stacks in spec.control_auras]
    prefix = label_prefix(spec.spell, spec.label_suffix)
    return (fixtures + [{'action': 'set_aura', 'actor': CASTER, 'spell': spec.aura, 'stacks': spec.aura_stacks}]
             + hit_ratio_cast(records, spell)
             + [measurement(keep_label(prefix, arm, trial, 'aura'), CASTER, KEEP_METRIC, spell=spec.aura),
                measurement(keep_label(prefix, arm, trial, 'cast'), CASTER, 'cast_failure', spell=spell)])


def aura_keep_rate_scenario(class_file: dict, spec: AuraKeepRateSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, KIND, spec.quote, spec.chance_pct)
    equip = []
    if spec.off_hand_item is None:
        class_file = class_file if spec.taken_hit else armed_for(class_file, records, spec.consumer)
    else:
        off_hand_weapon(class_file, spec.off_hand_item)
        class_file = one_hand_main(class_file)
        if class_file is None:
            raise ValueError(f'{spec.spell} {KIND} dual wields, which needs a one-handed main-hand weapon')
        equip = off_hand_steps(spec.off_hand_item)
    learned = ((*spec.learn, spec.consumer, spec.control_spell) if not spec.treatment_setup_casts
               else tuple(dict.fromkeys((*spec.learn, spec.consumer, *spec.treatment_setup_casts))))
    if spec.taken_hit is not None:
        learned = tuple(dict.fromkeys(spec.learn))
    steps = base_steps(class_file) + equip + [{'action': 'learn', 'actor': CASTER, 'spell': spell}
                                              for spell in learned]
    if spec.taken_hit is not None:
        steps += (taken_hit_arm_steps(spec, CONTROL, spec.control_trials)
                  + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}]
                  + taken_hit_arm_steps(spec, TREATMENT, spec.trials))
    else:
        for trial in range(1, spec.control_trials + 1):
            steps += trial_steps(records, spec, CONTROL, trial)
        steps += treatment_steps(records, spec)
    if len(steps) > MAXIMUM_STEPS:
        raise ValueError(f'{spec.spell} {KIND} needs {len(steps)} steps, more than {MAXIMUM_STEPS}')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour aura keep rate',
        'contract': (f'{spec.aura} is set on the caster (harness set_aura, the precondition fixture) before every '
                     f'cast and read on the caster after it. Control: {spec.control_trials} casts of '
                     f'{spec.control_spell} at the dummy keep it every time. Treatment: {spec.trials} casts of '
                     f'{spec.consumer} at the dummy keep it with {spec.chance_pct:g}% chance. A cast that failed is '
                     f'no trial. Pooled over the parts, the kept share must hold {spec.chance_pct:g}% in a Wilson '
                     f'99% interval inside the G-20 band.' + fixture_sentence(spec) + setup_sentence(records, spec)
                     + taken_hit_sentence(spec) + sizing_sentence(spec)),
        'players': [player_fixture(class_file)],
        'creatures': [creature_fixture(class_file)] + ([striker_fixture(class_file, spec)] if spec.taken_hit else []),
        'steps': steps}
    model = {'kind': KIND, 'metric': KEEP_METRIC, 'quote': entry.quote, 'chance_pct': spec.chance_pct,
             'minimum_trials': band_trials_needed(spec.chance_pct / 100),
             'prefix': label_prefix(spec.spell, spec.label_suffix), 'aura': spec.aura,
             'arms': {CONTROL: spec.control_trials, TREATMENT: spec.trials}}
    if spec.treatment_setup_casts:
        model['setup_casts'] = list(spec.treatment_setup_casts)
    if spec.taken_hit is not None:
        model[TAKEN_HIT_FIELD] = {'striker': STRIKER, 'striker_entry': spec.taken_hit.striker_entry,
                                  'spell': spec.taken_hit.spell, 'interval_ms': spec.taken_hit.interval_ms}
        if spec.taken_hit.untriggered:
            model[TAKEN_HIT_FIELD][TAKEN_HIT_UNTRIGGERED] = True
    expectation = Expectation(label_prefix(spec.spell, spec.label_suffix), BEHAVIOUR_METRIC_DELTA,
                              spec.spell, spec.consumer, None, f'{spec.chance_pct:g}%',
                              prose_rule(entry.quote, spec.spell), model)
    return timed(scenario, waited_ms(steps)), [expectation]


def counted_taken_hits(run: Run, model: dict) -> tuple[dict, str | None]:
    counts = {CONTROL: [0, 0, 0, 0], TREATMENT: [0, 0, 0, 0]}
    for arm, count in model['arms'].items():
        start = landed_label(model['prefix'], arm, 0)
        if run.values.get(start) is None:
            return counts, missing_measurement(run, start)
        landed = run.values[start]
        for trial in range(1, count + 1):
            aura, hits = keep_label(model['prefix'], arm, trial, 'aura'), landed_label(model['prefix'], arm, trial)
            for read in (aura, hits):
                if run.values.get(read) is None:
                    return counts, missing_measurement(run, read)
            tally = counts[arm]
            added, landed = run.values[hits] - landed, run.values[hits]
            if added != 1:
                tally[2] += 1
                continue
            tally[0] += 1
            tally[1] += run.values[aura] != 0
    return counts, None


def counted_trials(run: Run, model: dict) -> tuple[dict, str | None]:
    if model.get(TAKEN_HIT_FIELD):
        return counted_taken_hits(run, model)
    counts = {CONTROL: [0, 0, 0, 0], TREATMENT: [0, 0, 0, 0]}
    for arm, count in model['arms'].items():
        for trial in range(1, count + 1):
            aura, cast = (keep_label(model['prefix'], arm, trial, read) for read in ('aura', 'cast'))
            setups = [setup_label(model['prefix'], trial, spell)
                      for spell in (model.get('setup_casts', ()) if arm == TREATMENT else ())]
            for read in (*setups, aura, cast):
                if run.values.get(read) is None:
                    return counts, missing_measurement(run, read)
            tally = counts[arm]
            if any(run.values[read] == 0 for read in setups):
                tally[3] += 1
                continue
            if run.values[cast] != 0:
                tally[2] += 1
                continue
            tally[0] += 1
            tally[1] += run.values[aura] != 0
    return counts, None


def keep_rate_verdict(base: Verdict, runs: list[Run], model: dict) -> Verdict:
    control, treatment = [0, 0, 0, 0], [0, 0, 0, 0]
    for run in runs:
        counts, problem = counted_trials(run, model)
        if problem is not None:
            return replace(base, status='unmeasured', explanation=problem)
        control = [total + add for total, add in zip(control, counts[CONTROL])]
        treatment = [total + add for total, add in zip(treatment, counts[TREATMENT])]
    detail = {'control_trials': control[0], 'control_kept': control[1], 'control_failed': control[2],
              'trials': treatment[0], 'kept': treatment[1], 'failed': treatment[2], 'parts': len(runs)}
    setup = model.get('setup_casts')
    if model.get(TAKEN_HIT_FIELD):
        if control[0] == 0 or control[1] != 0:
            return replace(base, status='unmeasured' if control[0] == 0 else 'alert', detail=detail,
                           explanation=f'control before {base.spell_id} is learned: {control[1]} of {control[0]} '
                                       f'landed strikes kept the aura ({control[2]} strikes not landed once); no '
                                       f'control strike may keep it')
    elif setup:
        detail['setup_absent'] = treatment[3]
        if control[0] == 0 or control[1] != 0:
            return replace(base, status='unmeasured' if control[0] == 0 else 'alert', detail=detail,
                           explanation=f'control without {setup}: {control[1]} of {control[0]} casts kept the aura '
                                       f'({control[2]} failed casts); no control cast may keep it')
    elif control[0] == 0 or control[1] != control[0]:
        return replace(base, status='unmeasured' if control[0] == 0 else 'alert', detail=detail,
                       explanation=f'control: {control[1]} of {control[0]} casts kept the aura '
                                   f'({control[2]} failed casts); every control cast must keep it')
    expected = float(model['chance_pct']) / 100
    minimum = int(model['minimum_trials'])
    kept, trials = treatment[1], treatment[0]
    status, low, high, why = rate_judgement(kept, trials, minimum, expected)
    if status == 'insufficient_trials':
        low, high = wilson_interval(kept, trials)
        why = (f'rate {kept / trials:.4f}, Wilson 99% interval [{low:.4f}, {high:.4f}]: {why} (G-20 step 1, '
               f'effect present, interval stated, not final)')
    elif low is not None:
        status, low, high, why = banded_rate(status, low, high, expected, why)
    return replace(base, status=status, measured=kept / trials if trials > 0 else None, expected=expected,
                   low=low, high=high, detail=detail,
                   explanation=f'{model["aura"]} set by harness set_aura before every cast (precondition fixture); '
                               f'control kept it in {control[1]} of {control[0]} casts; {kept:g} of {trials:g} '
                               f'casts of the consumer kept it ({treatment[2]} failed casts left out'
                               + (f', {treatment[3]} trials without {setup} left out' if setup else '')
                               + f'): {why}')


def keep_rate_single_verdict(base: Verdict, run: Run, model: dict) -> Verdict:
    return keep_rate_verdict(base, [run], model)


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return aura_keep_rate_scenario(class_file, aura_keep_rate_spec(entry))


def label(entry: dict) -> list[str]:
    return [label_prefix(entry['spell'], entry.get('label_suffix', 'keep_rate'))]


JUDGES = {BEHAVIOUR_METRIC_DELTA: keep_rate_single_verdict}
POOLED_JUDGE = keep_rate_verdict
