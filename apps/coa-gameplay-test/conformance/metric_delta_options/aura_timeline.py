from dataclasses import dataclass, replace
import math

NAME = 'aura_timeline'
ORDER = 96
CAP = 'cap'
EXPIRY = 'expiry'
GAIN = 'gain'
KEYS = frozenset({'aura', 'holder', 'judge', 'cap', 'window', 'stop_aura', 'source', 'amount', 'ignore_steps'})
APPLIED = 'aura_applied'
REMOVED = 'aura_removed'
STACK = 'aura_stack'
AURA_REMOVE_BY_EXPIRE = 4


@dataclass(frozen=True)
class AuraTimeline:
    aura: int
    holder: str
    judge: str
    cap: int | None
    window: tuple[int, int] | None
    source: str
    stop_aura: int | None = None
    amount: int | None = None
    ignore_steps: tuple[int, ...] = ()


def positive_int(value) -> bool:
    return type(value) is int and value > 0


def parse(raw) -> AuraTimeline:
    if not isinstance(raw, dict) or not {'aura', 'holder', 'judge', 'source'} <= set(raw) <= KEYS:
        raise ValueError(f'{NAME} is {{"aura", "holder", "judge", "source"}} with "{CAP}" or "window", not {raw!r}')
    aura, holder, judge, source = raw['aura'], raw['holder'], raw['judge'], raw['source']
    if not positive_int(aura):
        raise ValueError(f'{NAME} aura is a spell id, not {aura!r}')
    if not isinstance(holder, str) or not holder:
        raise ValueError(f'{NAME} holder is a scenario unit id, not {holder!r}')
    if not isinstance(source, str) or not source.strip():
        raise ValueError(f'{NAME} source cites the stated cap or duration')
    stop = raw.get('stop_aura')
    if 'stop_aura' in raw and (judge != EXPIRY or not positive_int(stop)):
        raise ValueError(f'{NAME} stop_aura is a spell id set on the holder after the expiry judge\'s trigger, not '
                         f'{stop!r}')
    if judge != GAIN and set(raw) & {'amount', 'ignore_steps'}:
        raise ValueError(f'{NAME} amount and ignore_steps belong to the judge {GAIN!r}, not {raw!r}')
    if judge == GAIN:
        return parse_gain(raw, aura, holder, source)
    if judge == CAP:
        if set(raw) & {'window'} or not positive_int(raw.get(CAP)) or raw[CAP] < 2:
            raise ValueError(f'{NAME} judge {CAP!r} takes a stack cap of at least 2 and no window, not {raw!r}')
        return AuraTimeline(aura, holder, judge, raw[CAP], None, source)
    if judge == EXPIRY:
        window = raw.get('window')
        if CAP in raw or not isinstance(window, list) or len(window) != 2 \
                or not all(positive_int(bound) for bound in window) or window[0] > window[1]:
            raise ValueError(f'{NAME} judge {EXPIRY!r} takes a window [low, high] in ms with 0 < low <= high and no '
                             f'cap, not {raw!r}')
        return AuraTimeline(aura, holder, judge, None, (window[0], window[1]), source, stop)
    raise ValueError(f'{NAME} judge is {CAP!r}, {EXPIRY!r} or {GAIN!r}, not {judge!r}')


def step_value(value) -> bool:
    return type(value) is int and value != 0


def parse_gain(raw, aura: int, holder: str, source: str) -> AuraTimeline:
    amount, ignored = raw.get('amount'), raw.get('ignore_steps', [])
    if set(raw) & {CAP, 'window', 'stop_aura'} or not positive_int(amount):
        raise ValueError(f'{NAME} judge {GAIN!r} takes a positive stack amount and no cap, window or stop_aura, not '
                         f'{raw!r}')
    if not isinstance(ignored, list) or not all(step_value(step) for step in ignored) or amount in ignored \
            or len(set(ignored)) != len(ignored):
        raise ValueError(f'{NAME} ignore_steps is a list of distinct non-zero stack steps without the amount, not '
                         f'{ignored!r}')
    return AuraTimeline(aura, holder, GAIN, None, None, source, amount=amount, ignore_steps=tuple(ignored))


def bound(spec):
    return dict(spec.options).get('bind_owned')


def uses_dummy(spec) -> bool:
    from behaviours import TARGET
    return TARGET in (spec.target, spec.measure_actor, spec.fields.get('target'))


def check(spec, value: AuraTimeline | None):
    from behaviours import CASTER, TARGET
    if value is None:
        return
    if spec.target_entry is not None:
        raise ValueError(f'{spec.spell} {NAME} opens its timeline on the dummy entry, so the dummy keeps its entry')
    if not uses_dummy(spec) and bound(spec) is None:
        raise ValueError(f'{spec.spell} {NAME} opens its timeline on the dummy or, without one, on the bind_owned '
                         f'creature, which the entry must have')
    owned = None if bound(spec) is None else bound(spec).unit
    if value.holder not in (spec.measure_actor, CASTER, TARGET, owned):
        raise ValueError(f'{spec.spell} {NAME} holder {value.holder} is the measured unit, the caster, the dummy or '
                         f'the bind_owned creature')
    if spec.game_time is not None or 'apply_stamp' in dict(spec.options):
        raise ValueError(f'{spec.spell} {NAME} opens the one encounter timeline of its scenario')


def opening(spec):
    from behaviours import CASTER
    from values import DUMMY_ENTRY
    return {'action': 'encounter_start', 'actor': CASTER,
            'boss_entry': DUMMY_ENTRY if uses_dummy(spec) else bound(spec).entry}


def phase_steps(spec, value: AuraTimeline, after: bool) -> list[dict]:
    return [opening(spec)] if after and not spec.attack_swings else []


def attack_phase_steps(spec, value: AuraTimeline, after: bool) -> list[dict]:
    return [opening(spec)] if after else []


def after_trigger_steps(spec, value: AuraTimeline, after: bool) -> list[dict]:
    from behaviours import phase_aura_step, CASTER
    if not after or value.stop_aura is None:
        return []
    return [phase_aura_step((value.stop_aura, 1, value.holder, CASTER))]


def fixtures(class_file: dict, spec, value: AuraTimeline, scenario: dict):
    if value.judge == GAIN:
        gain_fixtures(value, scenario)
        return
    claim = (f'a further application at {value.cap} stacks leaves it at {value.cap}, and none goes above it'
             if value.judge == CAP else
             f'each expiry of the aura (aura_removed with AURA_REMOVE_BY_EXPIRE) lies {value.window[0]}..'
             f'{value.window[1]} ms after its last application before it')
    scenario['contract'] += (f' Aura timeline: an encounter timeline opened at the start of the after phase records '
                             f'every application of {value.aura} on {value.holder} with its stack count and every '
                             f'removal with its mode, in game time; {claim} ({value.source}). No such event leaves '
                             f'the reading unmeasured, never ok.')
    if value.stop_aura is not None:
        scenario['contract'] += (f' Right after the after phase\'s trigger, {value.stop_aura} is set on {value.holder} '
                                 f'(the harness set_aura step), so no application follows and the last one expires '
                                 f'before the reading.')


def gain_fixtures(value: AuraTimeline, scenario: dict):
    ignored = ', '.join(f'{step:+d}' for step in value.ignore_steps) or 'none'
    scenario['contract'] += (f' Aura timeline: an encounter timeline opened at the start of the after phase records '
                             f'every change of the stack count of {value.aura} on {value.holder} (aura_stack, with the '
                             f'count before and after), in game time; every step other than the ignored ones '
                             f'({ignored}) is exactly {value.amount:+d} ({value.source}). No such step leaves the '
                             f'reading unmeasured, never ok.')


def model(spec, value: AuraTimeline) -> dict:
    if value.judge == GAIN:
        return {NAME: {'aura': value.aura, 'holder': value.holder, 'judge': value.judge, 'amount': value.amount,
                       'ignore_steps': list(value.ignore_steps), 'source': value.source}}
    return {NAME: {'aura': value.aura, 'holder': value.holder, 'judge': value.judge, 'cap': value.cap,
                   'window': None if value.window is None else list(value.window), 'source': value.source}}


def number(raw) -> float | None:
    try:
        found = float(raw)
    except (TypeError, ValueError):
        return None
    return found if math.isfinite(found) else None


def aura_events(run, recorded: dict) -> list[tuple[str, float, float]]:
    found = []
    for event in getattr(run, 'timeline', ()) or ():
        if event.get('event') not in (APPLIED, REMOVED) or number(event.get('spell')) != recorded['aura'] \
                or event.get('target') != recorded['holder']:
            continue
        at, value = number(event.get('at_ms')), number(event.get('value'))
        if at is None or value is None:
            continue
        found.append((event['event'], at, value))
    return found


def stack_steps(run, recorded: dict) -> list[int]:
    found = []
    for event in getattr(run, 'timeline', ()) or ():
        if event.get('event') != STACK or number(event.get('spell')) != recorded['aura'] \
                or event.get('target') != recorded['holder']:
            continue
        after, before = number(event.get('value')), number(event.get('previous'))
        if after is not None and before is not None and after != before:
            found.append(int(after - before))
    return found


def gain_judgement(steps: list[int], amount: int, ignored: list[int]) -> tuple[str | None, str]:
    judged = [step for step in steps if step not in ignored]
    text = (f'{len(steps)} stack steps, {len(steps) - len(judged)} ignored ({", ".join(map(str, ignored)) or "none"}), '
            f'{len(judged)} judged against {amount:+d}')
    if not judged:
        return 'unmeasured', f'{text}: no judged step'
    wrong = sorted({step for step in judged if step != amount})
    if wrong:
        return 'alert', f'{text}: steps {", ".join(f"{step:+d}" for step in wrong)} differ from {amount:+d}'
    return None, text


def cap_judgement(events: list[tuple[str, float, float]], cap: int) -> tuple[str | None, str]:
    stacks = [value for kind, _, value in events if kind == APPLIED]
    if not stacks:
        return 'unmeasured', 'no application recorded'
    if max(stacks) > cap:
        return 'alert', f'an application reached {max(stacks):g} stacks, above the cap {cap}'
    held, previous = 0, None
    for kind, _, value in events:
        if kind == REMOVED:
            previous = None
            continue
        if previous == cap and value == cap:
            held += 1
        previous = value
    text = f'{len(stacks)} applications, at most {max(stacks):g} stacks, {held} further applications at the cap'
    if max(stacks) < cap or not held:
        return 'unmeasured', f'{text}: the cap was not reached and then held'
    return None, text


def expiry_judgement(events: list[tuple[str, float, float]], window: list[int]) -> tuple[str | None, str]:
    gaps, last = [], None
    for kind, at, value in events:
        if kind == APPLIED:
            last = at
        elif value == AURA_REMOVE_BY_EXPIRE and last is not None:
            gaps.append(at - last)
            last = None
        else:
            last = None
    if not gaps:
        return 'unmeasured', 'no expiry after a recorded application'
    low, high = window
    text = (f'{len(gaps)} expiries, {min(gaps):g}..{max(gaps):g} ms after the last application (window '
            f'{low}..{high} ms)')
    if any(not low <= gap <= high for gap in gaps):
        return 'alert', f'{text}: an expiry leaves its window'
    return None, text


def verdict(verdict, run, recorded: dict):
    if verdict.status == 'unmeasured':
        return verdict
    if recorded['judge'] == GAIN:
        status, text = gain_judgement(stack_steps(run, recorded), recorded['amount'], recorded['ignore_steps'])
    else:
        events = aura_events(run, recorded)
        status, text = (cap_judgement(events, recorded['cap']) if recorded['judge'] == CAP
                        else expiry_judgement(events, recorded['window']))
    explanation = f'{verdict.explanation}; aura timeline of {recorded["aura"]} on {recorded["holder"]}: {text} ' \
                  f'({recorded["source"]})'
    if status is None or verdict.status == 'alert':
        return replace(verdict, explanation=explanation)
    return replace(verdict, status=status, explanation=explanation)
