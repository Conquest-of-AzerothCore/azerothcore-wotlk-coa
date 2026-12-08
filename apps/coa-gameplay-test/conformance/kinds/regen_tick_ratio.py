from dataclasses import dataclass, replace
import math
from pathlib import Path

from behaviours import BEHAVIOUR_METRIC_DELTA, behaviour_entry, prose_rule, waited_ms
from hits import creature_fixture, timed
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records
from values import Expectation, dataset, facts_of

KIND = 'regen_tick_ratio'
ORDER = 48
HEALTH_REGEN_PERCENT_AURA = 88
REGEN_TICK_MS = 2000
MIN_TICKS = 3
ARMS = ('control', 'treatment', 'control after')


@dataclass(frozen=True)
class RegenTickRatioSpec:
    spell: int
    name: str
    quote: str
    aura: int
    aura_source: str
    expected_ratio: float
    start_health: int
    reads: int
    read_ms: int
    label_suffix: str = 'regen_tick_ratio'


def regen_tick_ratio_spec(entry: dict) -> RegenTickRatioSpec:
    spell = int(entry['spell'])
    spec = RegenTickRatioSpec(spell, entry['name'], entry['quote'], entry['aura'], entry.get('aura_source', ''),
                              entry['expected_ratio'], entry['start_health'], entry['reads'], entry['read_ms'],
                              entry.get('label_suffix', 'regen_tick_ratio'))
    integers = (spec.aura, spec.start_health, spec.reads, spec.read_ms)
    if any(isinstance(value, bool) or not isinstance(value, int) or value < 1 for value in integers):
        raise ValueError(f'{spell} {KIND} aura, start_health, reads and read_ms are positive integers')
    if isinstance(spec.expected_ratio, bool) or not isinstance(spec.expected_ratio, (int, float)) \
            or spec.expected_ratio <= 0 or spec.expected_ratio == 1:
        raise ValueError(f'{spell} {KIND} expected_ratio is a positive ratio other than 1')
    if not spec.aura_source.strip():
        raise ValueError(f'{spell} {KIND} aura_source says why the aura stands for the claim')
    if spec.read_ms >= REGEN_TICK_MS or spec.reads * spec.read_ms < (MIN_TICKS + 1) * REGEN_TICK_MS:
        raise ValueError(f'{spell} {KIND} reads faster than one regeneration tick ({REGEN_TICK_MS} ms) and long '
                         f'enough for {MIN_TICKS} ticks per arm')
    return spec


def read_label(spec: RegenTickRatioSpec, arm: str, index: int) -> str:
    return f'{spec.spell} {BEHAVIOUR_METRIC_DELTA} {spec.label_suffix} {arm} health {index}'


def regen_tick_ratio_scenario(class_file: dict, spec: RegenTickRatioSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, KIND, spec.quote, float(spec.expected_ratio))
    if HEALTH_REGEN_PERCENT_AURA not in facts_of(records, spec.aura).aura_names:
        raise ValueError(f'{spec.spell} {KIND} aura {spec.aura} carries no SPELL_AURA_MOD_HEALTH_REGEN_PERCENT')
    reads = {arm: [read_label(spec, arm, index) for index in range(spec.reads)] for arm in ARMS}

    def phase(arm: str) -> list[dict]:
        steps = [{'action': 'set_aura', 'actor': CASTER, 'spell': spec.aura, 'stacks': int(arm == 'treatment')},
                 {'action': 'set_health', 'actor': CASTER, 'value': spec.start_health}]
        for label in reads[arm]:
            steps += [measurement(label, CASTER, 'health'),
                      {'action': 'wait', 'label': f'{arm} regeneration', 'ms': spec.read_ms}]
        return steps

    steps = base_steps(class_file) + [step for arm in ARMS for step in phase(arm)]
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour regen tick ratio',
        'contract': (f'The caster\'s health is set to {spec.start_health} and read every {spec.read_ms} ms, '
                     f'{spec.reads} times, out of combat, in three arms: without aura {spec.aura} (control), with it '
                     f'set on the caster ({spec.aura_source}) (treatment), and without it again (control after). Each '
                     f'rise between two reads is one regeneration tick; an arm needs at least {MIN_TICKS} ticks of '
                     f'one size, and both control arms the same size, or the run is unmeasured. A tick truncates its '
                     f'amount, so a control tick C stands for an amount in [C, C + 1) and the treatment tick must lie '
                     f'in [floor({spec.expected_ratio:g} x C), ceil({spec.expected_ratio:g} x (C + 1)) - 1].'),
        'players': [player_fixture(class_file)],
        'creatures': [creature_fixture(class_file)],
        'steps': steps}
    model = {'kind': KIND, 'metric': 'health', 'quote': entry.quote, 'reads': reads,
             'expected_ratio': spec.expected_ratio, 'aura': spec.aura}
    expectation = Expectation(f'{spec.spell} {BEHAVIOUR_METRIC_DELTA} {spec.label_suffix}', BEHAVIOUR_METRIC_DELTA,
                              spec.spell, spec.aura, None, str(spec.expected_ratio),
                              prose_rule(entry.quote, spec.spell), model)
    return timed(scenario, waited_ms(steps)), [expectation]


def arm_tick(values: list[float]) -> float | str:
    rises = [after - before for before, after in zip(values, values[1:]) if after != before]
    if any(rise < 0 for rise in rises):
        return 'the health fell between two reads'
    if len(rises) < MIN_TICKS:
        return f'{len(rises)} regeneration ticks, fewer than {MIN_TICKS}'
    if len(set(rises)) > 1:
        return f'ticks of several sizes {sorted(set(rises))}'
    return rises[0]


def regen_tick_ratio_verdict(base, run, model: dict):
    from compare import missing_measurement
    labels = [label for arm in model['reads'].values() for label in arm]
    missing = next((label for label in labels if run.values.get(label) is None), None)
    if missing is not None:
        return replace(base, status='unmeasured', explanation=missing_measurement(run, missing))
    ticks = {}
    for arm, arm_labels in model['reads'].items():
        tick = arm_tick([run.values[label] for label in arm_labels])
        if isinstance(tick, str):
            return replace(base, status='unmeasured', explanation=f'{arm}: {tick}')
        ticks[arm] = tick
    control, treatment = ticks['control'], ticks['treatment']
    if ticks['control after'] != control:
        return replace(base, status='unmeasured',
                       explanation=f'the control tick moved between the control arms: {control:g} then '
                                   f'{ticks["control after"]:g}')
    ratio = float(model['expected_ratio'])
    low, high = math.floor(ratio * control), math.ceil(ratio * (control + 1)) - 1
    stated = (f'regeneration tick {control:g} without aura {model["aura"]}, {treatment:g} with it, '
              f'{ticks["control after"]:g} after it; expected ratio {ratio:g}: a treatment tick in [{low:g}, {high:g}] '
              f'(a truncated tick C stands for [C, C + 1))')
    return replace(base, status='ok' if low <= treatment <= high else 'alert', measured=treatment / control,
                   expected=ratio, low=low / control, high=high / control, explanation=stated)


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return regen_tick_ratio_scenario(class_file, regen_tick_ratio_spec(entry))


def label(entry: dict) -> list[str]:
    return [f"{entry['spell']} {BEHAVIOUR_METRIC_DELTA} {entry.get('label_suffix', 'regen_tick_ratio')}"]


JUDGES = {BEHAVIOUR_METRIC_DELTA: regen_tick_ratio_verdict}
