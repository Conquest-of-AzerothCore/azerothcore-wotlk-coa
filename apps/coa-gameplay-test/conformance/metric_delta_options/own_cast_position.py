NAME = 'own_cast_position'
ORDER = 40
METRIC = 'own_cast_position'
READS = ('position_x', 'position_y', 'map_id', 'distance_2d')
METRIC_EVIDENCE = {METRIC: 'state'}
STATE_PROMISES = {METRIC: r'teleport\w*|swap\w* places|back to|rewind\w*|yank\w*|pull\w*|location|position'}


def parse(raw) -> bool:
    if raw is not True:
        raise ValueError(f'{NAME} is true, not {raw!r}')
    return True


def check(spec, value):
    if value is None:
        return
    if spec.metric not in READS:
        raise ValueError(f'{spec.spell} {NAME} judges a position read, one of {READS}, not {spec.metric!r}')
    bound = dict(spec.options).get('binder_activate') is not None
    if (spec.trigger_spell != spec.spell or spec.cast_in_before == (not bound) or spec.setup_only_after
            or spec.gate_timing != 'between' or spec.trigger_only_after or spec.attack_swings
            or spec.trigger_item is not None or spec.forced_chance is not None):
        raise ValueError(f'{spec.spell} {NAME} contrasts the caster\'s own cast of {spec.spell} with no cast: '
                         f'trigger_spell is the spell, cast_in_before false (true with binder_activate, whose phases '
                         f'both cast and differ by the bind), gate_timing between, no swings, item, '
                         f'forced chance or trigger_only_after')
    if spec.setup_casts and not spec.setup_in_before:
        raise ValueError(f'{spec.spell} {NAME} repeats its setup casts in the before phase (setup_in_before), so '
                         f'the own cast is the only difference between the phases')
    if spec.evidence_metric is not None or 'displacement' in dict(spec.options):
        raise ValueError(f'{spec.spell} {NAME} stamps its own evidence metric, so the entry names no '
                         f'evidence_metric and no displacement')
    present = dict(spec.options)
    phase_differences = [name for name, found in (
        ('before_at_least', 'before_at_least' in present), ('after_at_least', spec.after_at_least is not None),
        ('after_at_most', spec.after_at_most is not None), ('after_auras', bool(spec.after_auras)),
        ('phase_power', spec.phase_power is not None), ('setup_only_before', 'setup_only_before' in present),
        ('before_auras', bool(present.get('before_auras'))), ('expected_ratio', spec.expected_ratio is not None)) if found]
    if phase_differences:
        raise ValueError(f'{spec.spell} {NAME} refuses {", ".join(phase_differences)}: they widen or add a difference '
                         f'between the phases besides the own cast, so the cast would no longer be what the two '
                         f'readings contrast')
    if None in (spec.expected, spec.before_expected, spec.tolerance) or \
            abs(spec.expected - spec.before_expected) <= 2 * spec.tolerance:
        raise ValueError(f'{spec.spell} {NAME} needs expected and before_expected more than twice the tolerance '
                         f'apart, so one reading cannot pass in both phases')


def model(spec, value) -> dict:
    return {NAME: {'read': spec.metric}, 'evidence_metric': METRIC}
