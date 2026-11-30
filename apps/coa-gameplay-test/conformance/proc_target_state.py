from dataclasses import dataclass

from profile import CASTER, measurement
from values import TARGET, TARGET_HEALTH_FIXTURES, TARGET_HEALTH_WAIT_MS, RankFacts

KEY = 'target_state_before_trials'
METRIC = 'has_aura_state'
MINIMUM_WAIT_MS = TARGET_HEALTH_WAIT_MS
MAXIMUM_WAIT_MS = 5000
MOMENTS = ('start', 'end')


@dataclass(frozen=True)
class HeldState:
    aura_state: int
    pct: int
    wait_ms: int


def held_state(entry: dict, facts: RankFacts | None) -> HeldState | None:
    raw = entry.get(KEY)
    if raw is None:
        return None
    if not isinstance(raw, dict) or set(raw) != {'wait_ms'} or type(raw['wait_ms']) is not int \
            or not MINIMUM_WAIT_MS <= raw['wait_ms'] <= MAXIMUM_WAIT_MS:
        raise ValueError(f'Proc {entry["aura"]} {KEY} is {{"wait_ms": {MINIMUM_WAIT_MS}-{MAXIMUM_WAIT_MS}}}, '
                         f'not {raw!r}')
    if facts is None:
        raise ValueError(f'Proc {entry["aura"]} {KEY} holds the dummy below the health gate of a cast trigger at the '
                         f'dummy in one stream, not of a {entry["trigger"]["action"]} trigger')
    if facts.target_aura_state not in TARGET_HEALTH_FIXTURES:
        raise ValueError(f'Proc {entry["aura"]} {KEY}: trigger {entry["trigger"]["spell"]} has TargetAuraState '
                         f'{facts.target_aura_state}, not a health state ({sorted(TARGET_HEALTH_FIXTURES)})')
    return HeldState(facts.target_aura_state, TARGET_HEALTH_FIXTURES[facts.target_aura_state], raw['wait_ms'])


def read_label(aura: int, held: HeldState, moment: str) -> str:
    return f'{aura} proc target state {held.aura_state} {moment}'


def read_step(aura: int, held: HeldState, moment: str) -> dict:
    return measurement(read_label(aura, held, moment), CASTER, METRIC, target=TARGET, aura_state=held.aura_state)


def start_steps(aura: int, held: HeldState) -> list[dict]:
    return [{'action': 'set_health_pct', 'actor': CASTER, 'target': TARGET, 'pct': held.pct},
            {'action': 'wait', 'label': f'{KEY} settle', 'ms': held.wait_ms},
            read_step(aura, held, 'start')]


def end_steps(aura: int, held: HeldState) -> list[dict]:
    return [read_step(aura, held, 'end')]


def model(aura: int, held: HeldState) -> dict:
    return {KEY: {'aura_state': held.aura_state, 'pct': held.pct, 'wait_ms': held.wait_ms,
                  'read_labels': {moment: read_label(aura, held, moment) for moment in MOMENTS}}}


def rule(held: HeldState) -> str:
    return (f'; the dummy is set to {held.pct}% health once before the first trigger cast of each part, {held.wait_ms} '
            f'ms pass for the unit update to set AuraState {held.aura_state}, and the state is read on the dummy then '
            f'and after the last attempt: absent at either read, the proc rate is unmeasured')


def missing(model: dict, values: dict[str, float]) -> str:
    held = model.get(KEY)
    if not held:
        return ''
    off = [f'{values.get(label)} at the {moment}' for moment, label in held['read_labels'].items()
           if values.get(label) is None or values[label] <= 0]
    return f'AuraState {held["aura_state"]} on the dummy read {", ".join(off)}' if off else ''
