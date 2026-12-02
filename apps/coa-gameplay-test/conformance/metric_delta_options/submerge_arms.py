from dataclasses import dataclass, replace

NAME = 'submerge_arms'
ORDER = 25
CONTROL_ACTOR = 'control'
MIRROR_TIMER_START_OPCODE = 473
BREATH_TIMER_TYPE = 1
POSITION_Z_TOLERANCE = 0.1
MIN_WAIT_MS = 500
MAX_WAIT_MS = 15000
KEYS = frozenset({'dive_dz', 'submerged_z', 'wait_ms'})
LABEL_PARTS = (
    'control_surface_water',
    'control_surface_packets',
    'control_submerged_water',
    'control_submerged_z',
    'control_timer_type',
    'caster_surface_water',
    'caster_surface_packets',
    'caster_submerged_water',
    'caster_submerged_z',
    'caster_form_aura',
)


@dataclass(frozen=True)
class SubmergeArms:
    dive_dz: float
    submerged_z: float
    wait_ms: int


def number(raw) -> bool:
    return isinstance(raw, (int, float)) and not isinstance(raw, bool)


def parse(raw) -> SubmergeArms:
    if not isinstance(raw, dict) or set(raw) != KEYS or not number(raw['dive_dz']) or float(raw['dive_dz']) >= 0 \
            or not number(raw['submerged_z']) or type(raw['wait_ms']) is not int \
            or not MIN_WAIT_MS <= raw['wait_ms'] <= MAX_WAIT_MS:
        raise ValueError(f'submerge_arms is {{"dive_dz": negative yards, "submerged_z": number, "wait_ms": '
                         f'{MIN_WAIT_MS}..{MAX_WAIT_MS}}}, not {raw!r}')
    return SubmergeArms(float(raw['dive_dz']), float(raw['submerged_z']), raw['wait_ms'])


def check(spec, value: SubmergeArms | None):
    if value is None:
        return
    from profile import CASTER
    options = dict(spec.options)
    site = options.get('teleport_site')
    if site is None:
        raise ValueError(f'{spec.spell} submerge_arms requires teleport_site at the surface water coordinates')
    if spec.cast_in_before or spec.gate_timing != 'between' or spec.target != CASTER or spec.measure_actor != CASTER \
            or spec.expiry_wait_ms is not None or spec.attack_swings or spec.setup_only_after:
        raise ValueError(f'{spec.spell} submerge_arms requires cast_in_before false, default between gate timing, '
                         f'caster target and caster measurement without expiry, attack swings or setup_only_after')
    if spec.metric != 'server_packets' or spec.fields != {'opcode': MIRROR_TIMER_START_OPCODE}:
        raise ValueError(f'{spec.spell} submerge_arms measures server_packets opcode {MIRROR_TIMER_START_OPCODE}, '
                         f'not {spec.metric!r} {spec.fields!r}')
    if abs(site.z + value.dive_dz - value.submerged_z) > 1e-3:
        raise ValueError(f'{spec.spell} submerge_arms submerged_z {value.submerged_z:g} must equal '
                         f'teleport_site.z ({site.z:g}) + dive_dz ({value.dive_dz:g})')


def read_label(spec, part: str) -> str:
    return f'{spec.spell} {NAME} {part}'


def fixtures(class_file: dict, spec, value: SubmergeArms, scenario: dict):
    from behaviours import AFTER, BEFORE, METRIC_DELTA_UNTIMED_WAIT_MS, metric_delta_label
    from hits import MAX_ACCELERATED_SCENARIO_MS, timed
    from profile import CASTER, measurement, player_fixture
    site = dict(spec.options)['teleport_site']
    scenario['players'].append({**player_fixture(class_file), 'id': CONTROL_ACTOR})
    steps = list(scenario['steps'])
    teleport_index = next((index for index, step in enumerate(steps)
                           if step.get('action') == 'teleport' and step.get('actor') == CASTER), None)
    if teleport_index is None:
        raise ValueError(f'{spec.spell} submerge_arms finds no teleport_site step to mirror for {CONTROL_ACTOR}')
    steps.insert(teleport_index + 1, {'action': 'teleport', 'actor': CONTROL_ACTOR, 'map': site.map, 'x': site.x,
                                      'y': site.y, 'z': site.z, 'o': site.o})
    before_label = metric_delta_label(spec, BEFORE)
    before_index = next(index for index, step in enumerate(steps) if step.get('label') == before_label)
    steps[before_index] = {**steps[before_index], 'actor': CONTROL_ACTOR}
    control_dive = [
        measurement(read_label(spec, 'control_surface_water'), CONTROL_ACTOR, 'terrain_in_water'),
        measurement(read_label(spec, 'control_surface_packets'), CONTROL_ACTOR, 'server_packets',
                    opcode=MIRROR_TIMER_START_OPCODE),
        {'action': 'relocate', 'actor': CONTROL_ACTOR, 'dz': value.dive_dz},
        {'action': 'wait', 'label': 'control submerge wait', 'ms': value.wait_ms},
        measurement(read_label(spec, 'control_submerged_water'), CONTROL_ACTOR, 'terrain_in_water'),
        measurement(read_label(spec, 'control_submerged_z'), CONTROL_ACTOR, 'position_z'),
        measurement(read_label(spec, 'control_timer_type'), CONTROL_ACTOR, 'server_packet_u32',
                    opcode=MIRROR_TIMER_START_OPCODE, index=0, offset=0),
    ]
    steps[before_index:before_index] = control_dive
    after_start = before_index + len(control_dive) + 1
    cast_index = next(index for index in range(after_start, len(steps))
                      if steps[index].get('action') == 'cast' and steps[index].get('actor') == CASTER
                      and steps[index].get('spell') == spec.trigger_spell)
    caster_surface = [
        measurement(read_label(spec, 'caster_surface_water'), CASTER, 'terrain_in_water'),
        measurement(read_label(spec, 'caster_surface_packets'), CASTER, 'server_packets',
                    opcode=MIRROR_TIMER_START_OPCODE),
    ]
    steps[cast_index:cast_index] = caster_surface
    after_label = metric_delta_label(spec, AFTER)
    after_index = next(index for index, step in enumerate(steps) if step.get('label') == after_label)
    caster_dive = [
        {'action': 'relocate', 'actor': CASTER, 'dz': value.dive_dz},
        {'action': 'wait', 'label': 'caster submerge wait', 'ms': value.wait_ms},
        measurement(read_label(spec, 'caster_submerged_water'), CASTER, 'terrain_in_water'),
        measurement(read_label(spec, 'caster_submerged_z'), CASTER, 'position_z'),
        measurement(read_label(spec, 'caster_form_aura'), CASTER, 'aura', spell=spec.trigger_spell),
    ]
    steps[after_index:after_index] = caster_dive
    scenario['steps'] = steps
    waited = sum(step['ms'] for step in steps if step['action'] == 'wait')
    if 'timeout_ms' in scenario or waited > METRIC_DELTA_UNTIMED_WAIT_MS:
        timed(scenario, waited, MAX_ACCELERATED_SCENARIO_MS)
    scenario['contract'] += (f' A second identical player ({CONTROL_ACTOR}) teleports to the same surface water point '
                             f'as the control arm (before reading) without casting {spec.trigger_spell}; both players '
                             f'verify terrain_in_water 1 and 0 SMSG_START_MIRROR_TIMER ({MIRROR_TIMER_START_OPCODE}) '
                             f'packets at the surface, then relocate by dz {value.dive_dz:g} to z '
                             f'{value.submerged_z:g} (after the real {spec.trigger_spell} cast on caster only) and '
                             f'wait {value.wait_ms} ms. Both arms prove submersion (terrain_in_water 1, position_z '
                             f'{value.submerged_z:g}), caster proves aura {spec.trigger_spell} remains active, and '
                             f'{CONTROL_ACTOR} confirms packet payload timer type {BREATH_TIMER_TYPE} (BREATH_TIMER).')


def model(spec, value: SubmergeArms) -> dict:
    return {NAME: {'dive_dz': value.dive_dz, 'submerged_z': value.submerged_z, 'wait_ms': value.wait_ms,
                   'trigger_spell': spec.trigger_spell, 'timer_type': BREATH_TIMER_TYPE,
                   'labels': {part: read_label(spec, part) for part in LABEL_PARTS}}}


def verdict(verdict, run, data: dict):
    labels = data['labels']
    submerged_z = float(data['submerged_z'])
    preconditions = (
        ('control surface terrain_in_water', labels['control_surface_water'], 1.0, 0.0),
        ('control surface mirror-timer packets', labels['control_surface_packets'], 0.0, 0.0),
        ('control submerged terrain_in_water', labels['control_submerged_water'], 1.0, 0.0),
        ('control submerged position_z', labels['control_submerged_z'], submerged_z, POSITION_Z_TOLERANCE),
        ('caster surface terrain_in_water', labels['caster_surface_water'], 1.0, 0.0),
        ('caster surface mirror-timer packets', labels['caster_surface_packets'], 0.0, 0.0),
        ('caster submerged terrain_in_water', labels['caster_submerged_water'], 1.0, 0.0),
        ('caster submerged position_z', labels['caster_submerged_z'], submerged_z, POSITION_Z_TOLERANCE),
        (f'caster submerged aura {data["trigger_spell"]}', labels['caster_form_aura'], 1.0, 0.0),
    )
    bad = []
    for desc, key, expected, tol in preconditions:
        read = run.values.get(key)
        if read is None or abs(float(read) - expected) > tol:
            bad.append(f'{desc} read {read} (expected {expected:g})')
    if bad:
        return replace(verdict, status='unmeasured',
                       explanation=f'{verdict.explanation}; submerge_arms preconditions failed ({", ".join(bad)})')
    timer_type = run.values.get(labels['control_timer_type'])
    expected_timer = float(data['timer_type'])
    if verdict.status == 'ok' and (timer_type is None or abs(float(timer_type) - expected_timer) > 0.0):
        return replace(verdict, status='alert',
                       explanation=f'{verdict.explanation}; control SMSG_START_MIRROR_TIMER payload timer type '
                                   f'read {timer_type} (expected {expected_timer:g} BREATH_TIMER)')
    timer_text = 'missing' if timer_type is None else f'{float(timer_type):g}'
    return replace(verdict,
                   explanation=f'{verdict.explanation}; both arms verified in water at surface (0 packets) and '
                               f'submerged at z={submerged_z:g}, form aura {data["trigger_spell"]} active underwater, '
                               f'control timer type {timer_text}')
