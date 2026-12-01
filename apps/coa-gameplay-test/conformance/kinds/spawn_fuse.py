from dataclasses import dataclass, replace
from pathlib import Path

from behaviours import (BEHAVIOUR_METRIC_DELTA, FORCED_CHANCE_OP, FORCED_CHANCE_OWNER_AURA, FORCED_CHANCE_PERCENT,
                        behaviour_entry, prose_rule, waited_ms)
from bonus import bonus_band
from compare import Run, Verdict, missing_measurement
from hits import creature_fixture, timed
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records
from values import DUMMY_DISTANCE, DUMMY_ENTRY, Expectation, GCD_WAIT_MS, TARGET, dataset, facts_of

KIND = 'spawn_fuse'
ORDER = 28
FUSE_CASTERS = ('creature', 'owner')
ANCHOR_EVENTS = ('aura_applied', 'cast')
KILL_UNITS = {'control': 'fuse_control', 'treatment': 'fuse_victim'}
KILL_OFFSET_YD = 2.0


@dataclass(frozen=True)
class SpawnFuseSpec:
    spell: int
    name: str
    quote: str
    talent: int | None
    trigger_spell: int
    entry: int
    fuse_spell: int | None
    expected_ms: int
    casts: int
    control_casts: int
    settle_ms: int
    cast_power: int | None = None
    label_suffix: str = 'fuse'
    fuse_caster: str = FUSE_CASTERS[0]
    anchor: tuple[str, int] | None = None
    kill: bool = False


def anchor_of(entry: dict) -> tuple[str, int] | None:
    raw = entry.get('anchor')
    if raw is None:
        return None
    if not isinstance(raw, dict) or set(raw) != {'event', 'spell'} or raw['event'] not in ANCHOR_EVENTS \
            or type(raw['spell']) is not int:
        raise ValueError(f'{entry["spell"]} {KIND} anchor is {{"event": {"|".join(ANCHOR_EVENTS)}, "spell": id}}, '
                         f'not {raw!r}')
    return raw['event'], raw['spell']


def spawn_fuse_spec(entry: dict) -> SpawnFuseSpec:
    anchor = anchor_of(entry)
    fuse_caster = entry.get('fuse_caster', FUSE_CASTERS[0])
    if fuse_caster not in FUSE_CASTERS:
        raise ValueError(f'{entry["spell"]} {KIND} fuse_caster is one of {FUSE_CASTERS}, not {fuse_caster!r}')
    if (anchor is None) == ('fuse_spell' not in entry) or (anchor is not None and 'fuse_caster' in entry):
        raise ValueError(f'{entry["spell"]} {KIND} judges either a fuse_spell (with an optional fuse_caster) or an '
                         f'anchor, exactly one')
    spec = SpawnFuseSpec(int(entry['spell']), entry['name'], entry['quote'],
                         int(entry['talent']) if 'talent' in entry else None,
                         int(entry['trigger_spell']), int(entry['entry']),
                         int(entry['fuse_spell']) if 'fuse_spell' in entry else None,
                         int(entry['expected_ms']), int(entry['casts']), int(entry['control_casts']),
                         int(entry['settle_ms']), entry.get('cast_power'), entry.get('label_suffix', 'fuse'),
                         fuse_caster, anchor, entry.get('kill', False) is True)
    if spec.casts < 1 or spec.control_casts < 1 or spec.settle_ms <= spec.expected_ms:
        raise ValueError(f'{spec.spell} {KIND} needs control and treatment casts and a settle past the stated fuse')
    if 'kill' in entry and (entry['kill'] is not True or spec.talent is None or spec.casts != 1
                            or spec.control_casts != 1 or spec.anchor is not None):
        raise ValueError(f'{spec.spell} {KIND} kill is true, with the talent the kill triggers, one cast per arm '
                         f'and a fuse spell')
    return spec


def fuse_mark(spec: SpawnFuseSpec, mark: str) -> str:
    return f'{spec.spell} {BEHAVIOUR_METRIC_DELTA} {spec.label_suffix} {mark}'


def spawn_fuse_scenario(class_file: dict, spec: SpawnFuseSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, KIND, spec.quote, float(spec.expected_ms))
    facts = facts_of(records, spec.trigger_spell)
    power = spec.cast_power if spec.cast_power is not None else facts.mana_cost
    spawns = {'event': 'spawn', 'source_entry': spec.entry}
    if spec.anchor is not None:
        fuses = {'event': spec.anchor[0], 'spell': spec.anchor[1]}
    else:
        fuses = {'event': 'cast', 'spell': spec.fuse_spell,
                 **({'source_entry': spec.entry} if spec.fuse_caster == FUSE_CASTERS[0] else {})}
    talented = spec.talent is not None
    forced = ([{'action': 'spell_mod_mutant', 'actor': CASTER, 'spell': spec.talent, 'op': FORCED_CHANCE_OP,
                'percent': FORCED_CHANCE_PERCENT}] if talented else [])
    released = ([{'action': 'set_aura', 'actor': CASTER, 'spell': FORCED_CHANCE_OWNER_AURA, 'stacks': 0}]
                if talented else [])
    learn_trigger = [{'action': 'learn', 'actor': CASTER, 'spell': spec.trigger_spell}] if talented else []
    control_anchors = ([measurement(fuse_mark(spec, 'control anchors'), CASTER, 'timeline_count', **fuses)]
                       if spec.anchor is not None else [])

    def casts(count: int, arm: str = '') -> list[dict]:
        powered = [{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': power}] if power else []
        unit = KILL_UNITS[arm] if spec.kill else TARGET
        killed = [{'action': 'set_health', 'actor': unit, 'value': 1}] if spec.kill else []
        return [step for _ in range(count) for step in (
            *powered,
            {'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.trigger_spell},
            *killed,
            {'action': 'cast', 'actor': CASTER, 'spell': spec.trigger_spell, 'target': unit},
            {'action': 'wait', 'label': 'cast', 'ms': GCD_WAIT_MS})]

    def alive(arm: str) -> list[dict]:
        return [measurement(fuse_mark(spec, f'{arm} alive'), KILL_UNITS[arm], 'alive')] if spec.kill else []

    steps = (base_steps(class_file)
             + learn_trigger
             + [{'action': 'encounter_start', 'actor': CASTER, 'boss_entry': DUMMY_ENTRY}]
             + forced
             + casts(spec.control_casts, 'control') + alive('control')
             + [{'action': 'wait', 'label': 'control settle', 'ms': spec.settle_ms},
                measurement(fuse_mark(spec, 'control spawns'), CASTER, 'timeline_count', **spawns)]
             + control_anchors
             + [{'action': 'learn', 'actor': CASTER, 'spell': spec.talent if talented else spec.trigger_spell}]
             + casts(spec.casts, 'treatment') + alive('treatment')
             + [{'action': 'wait', 'label': 'treatment settle', 'ms': spec.settle_ms},
                measurement(fuse_mark(spec, 'spawns'), CASTER, 'timeline_count', **spawns),
                measurement(fuse_mark(spec, 'first spawn'), CASTER, 'timeline_first_ms', **spawns),
                measurement(fuse_mark(spec, 'first fuse'), CASTER, 'timeline_first_ms', **fuses)]
             + released
             + [measurement(fuse_mark(spec, 'released'), CASTER, 'spell_mod_mutants')])
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour spawn fuse {spec.label_suffix}',
        'contract': contract(spec),
        'players': [player_fixture(class_file)],
        'creatures': [creature_fixture(class_file)] + kill_creatures(class_file, spec),
        'steps': steps}
    model = {'kind': KIND, 'metric': 'timeline_first_ms', 'quote': entry.quote, 'expected_ms': spec.expected_ms,
             'band': bonus_band(float(spec.expected_ms)),
             'reads': {mark: fuse_mark(spec, mark)
                       for mark in ('control spawns', 'spawns', 'first spawn', 'first fuse', 'released',
                                    *(('control anchors',) if spec.anchor is not None else ()))},
             **({'anchor': list(spec.anchor)} if spec.anchor is not None else {})}
    if spec.kill:
        model['kill'] = True
        model['reads'].update({f'{arm} alive': fuse_mark(spec, f'{arm} alive') for arm in KILL_UNITS})
    expectation = Expectation(fuse_mark(spec, '').rstrip(), BEHAVIOUR_METRIC_DELTA, spec.spell, spec.trigger_spell,
                              None, str(spec.expected_ms), prose_rule(entry.quote, spec.spell), model)
    return timed(scenario, waited_ms(steps)), [expectation]


def kill_creatures(class_file: dict, spec: SpawnFuseSpec) -> list[dict]:
    if not spec.kill:
        return []
    dummy = {key: value for key, value in creature_fixture(class_file).items() if key != 'distance'}
    return [{**dummy, 'id': unit, 'dx': float(DUMMY_DISTANCE), 'dy': side * KILL_OFFSET_YD}
            for side, unit in zip((1, -1), KILL_UNITS.values())]


def contract(spec: SpawnFuseSpec) -> str:
    if spec.kill:
        return (f'An encounter timeline records every spawn and cast on the map from the start. Two creatures like '
                f'the dummy stand {KILL_OFFSET_YD:g} yd to either side of it; each arm sets its own to 1 health and '
                f'kills it with one {spec.trigger_spell} (alive read 0, else unmeasured). A forcing fixture raises '
                f'the roll of {spec.talent} by {FORCED_CHANCE_PERCENT}% (removed at the end and read gone). '
                f'Control: the kill without {spec.talent}: no creature {spec.entry} spawns. Treatment: the kill with '
                f'it learned; the first {spec.fuse_spell} cast by '
                + (f'a creature {spec.entry}' if spec.fuse_caster == FUSE_CASTERS[0] else 'its owner (the caster)')
                + f' must follow the first spawn of {spec.entry} by {spec.expected_ms} ms within the G-19 band, the '
                  f'dummy standing in reach of the corpse.')
    if spec.talent is not None:
        opening = (f'A forcing fixture raises the roll of {spec.talent} by {FORCED_CHANCE_PERCENT}% (removed at the '
                   f'end and read gone). Control: {spec.control_casts} casts of {spec.trigger_spell} at the dummy '
                   f'without {spec.talent}: no creature {spec.entry} spawns. Treatment: {spec.casts} casts with it learned; ')
    else:
        opening = (f'Control: {spec.control_casts} casts of {spec.trigger_spell} at the dummy before it is learned '
                   f'(refused): no creature {spec.entry} spawns. Treatment: {spec.casts} casts with it learned; ')
    if spec.anchor is not None:
        event, spell = spec.anchor
        closing = (f'the control holds no {event} event of {spell} either; the first spawn of {spec.entry} must follow '
                   f'the first {event} event of {spell} by {spec.expected_ms} ms within the G-19 band.')
    else:
        source = f'a creature {spec.entry}' if spec.fuse_caster == FUSE_CASTERS[0] else 'its owner (the caster)'
        closing = (f'the first {spec.fuse_spell} cast by {source} must follow the first spawn of {spec.entry} by '
                   f'{spec.expected_ms} ms within the G-19 band.')
    return f'An encounter timeline records every spawn and cast on the map from the start. {opening}{closing}'


def spawn_fuse_verdict(base: Verdict, run: Run, model: dict) -> Verdict:
    reads = model['reads']
    values = {mark: run.values.get(label) for mark, label in reads.items()}
    contrasts = ('control spawns', 'spawns', 'released', *(('control anchors',) if 'anchor' in model else ()))
    for mark in contrasts:
        if values[mark] is None:
            return replace(base, explanation=missing_measurement(run, reads[mark]))
    if model.get('kill'):
        survivors = [arm for arm in KILL_UNITS if values[f'{arm} alive'] is None or values[f'{arm} alive'] != 0]
        if survivors:
            return replace(base, status='unmeasured',
                           explanation=f'the {", ".join(survivors)} creature was not killed by its cast')
    if values['control spawns'] != 0 or values['released'] != 0 or values.get('control anchors', 0) != 0:
        anchors = (f' and {values["control anchors"]:g} {model["anchor"][0]} events of {model["anchor"][1]}'
                   if 'anchor' in model else '')
        return replace(base, status='alert', explanation=f'the control spawned {values["control spawns"]:g}{anchors} '
                                                         f'and {values["released"]:g} forcing modifiers remain')
    spawn, fuse = values['first spawn'], values['first fuse']
    if values['spawns'] < 1 or spawn is None or spawn != spawn:
        return replace(base, status='unmeasured', explanation='no creature spawned in the treatment')
    if fuse is None or fuse != fuse:
        missing = 'no anchor event was recorded' if 'anchor' in model else 'none cast the fuse spell'
        return replace(base, status='alert', explanation=f'{values["spawns"]:g} creatures spawned and {missing}')
    if 'anchor' in model:
        return anchored_verdict(base, model, values['spawns'], fuse, spawn)
    measured = fuse - spawn
    expected, band = float(model['expected_ms']), float(model['band'])
    low, high = expected - band, expected + band
    status = 'ok' if low - 1e-9 <= measured <= high + 1e-9 else 'alert'
    return replace(base, status=status, measured=measured, expected=expected, low=low, high=high,
                   detail={'first_spawn_ms': spawn, 'first_fuse_ms': fuse, 'spawns': values['spawns']},
                   explanation=f'no creature in the control; in the treatment {values["spawns"]:g} spawned, the '
                               f'first at {spawn:g} ms of the timeline and the first fuse cast at {fuse:g} ms: '
                               f'{measured:g} ms against the stated {expected:g} ms, band {low:g} to {high:g}: '
                               f'{status}')


def anchored_verdict(base: Verdict, model: dict, spawns: float, anchor: float, spawn: float) -> Verdict:
    event, spell = model['anchor']
    measured = spawn - anchor
    expected, band = float(model['expected_ms']), float(model['band'])
    low, high = expected - band, expected + band
    status = 'ok' if low - 1e-9 <= measured <= high + 1e-9 else 'alert'
    return replace(base, status=status, measured=measured, expected=expected, low=low, high=high,
                   detail={'first_anchor_ms': anchor, 'first_spawn_ms': spawn, 'spawns': spawns},
                   explanation=f'no creature and no {event} event of {spell} in the control; in the treatment the '
                               f'first {event} event of {spell} at {anchor:g} ms of the timeline and the first of '
                               f'{spawns:g} spawns at {spawn:g} ms: {measured:g} ms against the stated {expected:g} '
                               f'ms, band {low:g} to {high:g}: {status}')


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return spawn_fuse_scenario(class_file, spawn_fuse_spec(entry))


def label(entry: dict) -> list[str]:
    return [f"{entry['spell']} behaviour_metric_delta {entry.get('label_suffix', 'fuse')}"]


JUDGES = {BEHAVIOUR_METRIC_DELTA: spawn_fuse_verdict}
