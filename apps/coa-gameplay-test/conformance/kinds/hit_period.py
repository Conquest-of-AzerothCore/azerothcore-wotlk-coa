from dataclasses import dataclass
from pathlib import Path

from behaviours import (BEHAVIOUR_METRIC_DELTA, behaviour_entry, dummy_placement, dummy_placement_text, prose_rule,
                        waited_ms)
from bonus import bonus_band
from hits import base_mana_steps, creature_fixture, timed
from kinds.aura_window import AURA_WINDOW_STEP_OVERHEAD_MS
from kinds.cast_period import cast_period_label
from kinds.pulse_targets import PULSE_TARGETS_METRIC
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records
from values import Expectation, TARGET, dataset, facts_of

KIND = 'hit_period'
ORDER = 11
EXTRA_INITIAL_PERIOD = 0x200


@dataclass(frozen=True)
class HitPeriodSpec:
    spell: int
    name: str
    quote: str
    trigger_spell: int
    hit_spell: int
    expected_ms: int
    window: tuple[int, int]
    fixtures: tuple[tuple[int, str], ...] = ()
    poll_ms: int = 1
    label_suffix: str = 'hit_period'
    setup_casts: tuple[tuple[str, int, str, int], ...] = ()
    learn: tuple[int, ...] = ()
    read_at_cast: bool = False
    dummy_distance: float | None = None
    first_tick_at_apply: bool = False


SETUP_ACTORS = (CASTER, TARGET)


def setup_cast(raw: dict) -> tuple[str, int, str, int]:
    actor, target = raw.get('actor', CASTER), raw.get('target', CASTER)
    if actor not in SETUP_ACTORS or target not in SETUP_ACTORS or int(raw['wait_ms']) < 0:
        raise ValueError(f'hit_period setup cast {raw!r}: actor and target are {list(SETUP_ACTORS)}, wait_ms >= 0')
    return actor, int(raw['spell']), target, int(raw['wait_ms'])


def setup_steps(class_file: dict, records: Records, spec: 'HitPeriodSpec') -> list[dict]:
    steps = []
    for actor, spell, target, wait_ms in spec.setup_casts:
        if actor == CASTER:
            facts = facts_of(records, spell)
            steps += base_mana_steps(class_file, facts) or (
                [{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': facts.mana_cost}]
                if facts.mana_cost > 0 else [])
            steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spell})
        steps += [{'action': 'cast', 'actor': actor, 'spell': spell, 'target': target},
                  {'action': 'wait', 'label': 'hit period setup', 'ms': wait_ms}]
    return steps


def hit_period_spec(entry: dict) -> HitPeriodSpec:
    spec = HitPeriodSpec(entry['spell'], entry['name'], entry['quote'], int(entry['trigger_spell']),
                         int(entry['hit_spell']), int(entry['expected_ms']),
                         tuple(int(value) for value in entry['window']),
                         tuple((int(spell), str(on)) for spell, on in entry.get('fixtures', ())),
                         int(entry.get('poll_ms', 1)), entry.get('label_suffix', 'hit_period'),
                         tuple(setup_cast(raw) for raw in entry.get('setup_casts', ())),
                         tuple(int(spell) for spell in entry.get('learn', ())),
                         read_at_cast_of(entry), entry.get('dummy_distance'), first_tick_at_apply_of(entry))
    low, high = spec.window
    if not 0 <= low < high or high - low < 2 * spec.expected_ms:
        raise ValueError(f'{spec.spell} hit_period polls a window of at least two periods after the cast')
    if spec.read_at_cast and spec.first_tick_at_apply:
        raise ValueError(f'{spec.spell} hit_period read_at_cast needs a first tick at the cast and first_tick_at_apply '
                         f'tolerates one at the apply: set one')
    if spec.read_at_cast or spec.first_tick_at_apply:
        three_ticks_window(spec)
    return spec


def read_at_cast_of(entry: dict) -> bool:
    value = entry.get('read_at_cast', False)
    if type(value) is not bool:
        raise ValueError(f"{entry['spell']} hit_period read_at_cast is true or false, not {value!r}")
    return value


def first_tick_at_apply_of(entry: dict) -> bool:
    value = entry.get('first_tick_at_apply', False)
    if type(value) is not bool:
        raise ValueError(f"{entry['spell']} hit_period first_tick_at_apply is true or false, not {value!r}")
    return value


def three_ticks_window(spec: HitPeriodSpec):
    low, high = spec.window
    band = bonus_band(float(spec.expected_ms))
    if low != 0 or not 2 * spec.expected_ms + band <= high <= 3 * spec.expected_ms - 2 * band:
        raise ValueError(f'{spec.spell} hit_period read_at_cast polls from the cast (window low 0) to a high between '
                         f'{2 * spec.expected_ms + band:g} and {3 * spec.expected_ms - 2 * band:g} ms: three ticks '
                         f'when the first lands at the cast, two when it lands one period late')


def hit_period_scenario(class_file: dict, spec: HitPeriodSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    if spec.first_tick_at_apply and not records.field('Spell', spec.hit_spell, 'AttributesEx5') & EXTRA_INITIAL_PERIOD:
        raise ValueError(f'{spec.spell} hit_period first_tick_at_apply needs hit spell {spec.hit_spell} to carry '
                         f'SPELL_ATTR5_EXTRA_INITIAL_PERIOD (AttributesEx5 0x200)')
    entry = behaviour_entry(records, spec.spell, spec.name, 'hit_period', spec.quote, float(spec.expected_ms))
    distance = dummy_placement(records, spec.spell, spec.dummy_distance, None)
    facts = facts_of(records, spec.trigger_spell)
    fixtures = [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 1,
                 **({'target': on, 'caster': CASTER} if on != CASTER else {})} for spell, on in spec.fixtures]
    control = cast_period_label(spec, 'control')
    start = cast_period_label(spec, 'start')
    learned = dict.fromkeys([spec.trigger_spell, *spec.learn,
                             *(spell for actor, spell, _, _ in spec.setup_casts if actor == CASTER)])
    steps = (base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in learned]
             + fixtures + [measurement(control, CASTER, PULSE_TARGETS_METRIC, spell=spec.hit_spell, target=TARGET)]
             + setup_steps(class_file, records, spec)
             + [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.trigger_spell}]
             + ([{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': facts.mana_cost}]
                if facts.mana_cost > 0 else [])
             + [measurement(start, CASTER, 'game_time_ms')]
             + ([measurement(at_cast_label(spec), CASTER, PULSE_TARGETS_METRIC, spell=spec.hit_spell, target=TARGET)]
                if spec.read_at_cast else [])
             + [{'action': 'cast', 'actor': CASTER, 'spell': spec.trigger_spell, 'target': TARGET}])
    low, high = spec.window
    gap = max(1, low - AURA_WINDOW_STEP_OVERHEAD_MS)
    steps.append({'action': 'wait', 'label': 'to the window', 'ms': gap})
    elapsed, reads = gap + AURA_WINDOW_STEP_OVERHEAD_MS, [[start, at_cast_label(spec)]] if spec.read_at_cast else []
    while elapsed <= high:
        index = len(reads)
        row = [cast_period_label(spec, f'{index} time'), cast_period_label(spec, f'{index} hits')]
        steps += [measurement(row[0], CASTER, 'game_time_ms'),
                  measurement(row[1], CASTER, PULSE_TARGETS_METRIC, spell=spec.hit_spell, target=TARGET),
                  {'action': 'wait', 'label': 'hit period poll', 'ms': spec.poll_ms}]
        reads.append(row)
        elapsed += spec.poll_ms + AURA_WINDOW_STEP_OVERHEAD_MS
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour hit period',
        'contract': (f'{spec.trigger_spell} cast at the dummy (fixtures {list(spec.fixtures)}{setup_text(spec)}); '
                     f'the game time and the '
                     f'{spec.hit_spell} hits on the dummy are read every {spec.poll_ms} ms of wait over {spec.window} '
                     f'ms of game time after the cast; (last stamped hit - first stamped hit) / (hits - 1) must lie '
                     f'inside {spec.expected_ms} ms +- the G-19 band; no hit before the cast.{at_cast_text(spec)}'
                     f'{at_apply_text(spec)}{dummy_placement_text(distance)}'),
        'players': [player_fixture(class_file)],
        'creatures': [creature_fixture(class_file, distance)],
        'steps': steps}
    model = {'kind': 'cast_period', 'metric': PULSE_TARGETS_METRIC, 'quote': entry.quote,
             'expected_ms': spec.expected_ms, 'band_ms': bonus_band(float(spec.expected_ms)), 'reads': reads,
             'control_label': control, 'start_label': start, **({'first_at_cast': True} if spec.read_at_cast else {}),
             **({'first_tick_at_apply': True} if spec.first_tick_at_apply else {})}
    expectation = Expectation(f'{spec.spell} {BEHAVIOUR_METRIC_DELTA} {spec.label_suffix}', BEHAVIOUR_METRIC_DELTA,
                              spec.spell, spec.hit_spell, None, str(spec.expected_ms),
                              prose_rule(entry.quote, spec.spell), model)
    return timed(scenario, waited_ms(steps)), [expectation]


def at_cast_label(spec: HitPeriodSpec) -> str:
    return cast_period_label(spec, 'at cast hits')


def at_cast_text(spec: HitPeriodSpec) -> str:
    if not spec.read_at_cast:
        return ''
    return (f' The hits are also read between the start stamp and the cast, so a first tick at the cast lies in '
            f'(start, first poll] and must lie there; the window {list(spec.window)} holds three ticks when the first '
            f'lands at the cast and two (unmeasured) when it lands one period late; a first hit after the first poll '
            f'alerts, whatever the game time the last poll reaches.')


def at_apply_text(spec: HitPeriodSpec) -> str:
    if not spec.first_tick_at_apply:
        return ''
    return (f' The first tick lands at the aura apply (SPELL_ATTR5_EXTRA_INITIAL_PERIOD), which can fall before or '
            f'after the first poll: a first read of one hit is accepted and the first tick then lies in (start, first '
            f'poll]; the window {list(spec.window)} holds three ticks when the first lands at the apply and two '
            f'(unmeasured) when it lands one period late.')


def setup_text(spec: HitPeriodSpec) -> str:
    learned = f'; {list(spec.learn)} learned at the start' if spec.learn else ''
    if not spec.setup_casts:
        return learned
    casts = ', '.join(f'{actor} casts {spell} at {target}, {wait_ms} ms' for actor, spell, target, wait_ms
                      in spec.setup_casts)
    return f'{learned}; real setup casts after the control read, before the cast: {casts}'


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return hit_period_scenario(class_file, hit_period_spec(entry))


def label(entry: dict) -> list[str]:
    return [f"{entry['spell']} behaviour_metric_delta "
            f"{entry.get('label_suffix', 'hit_period')}"]
