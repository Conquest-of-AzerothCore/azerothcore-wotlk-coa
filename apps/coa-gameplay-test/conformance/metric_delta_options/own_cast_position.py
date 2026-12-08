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
    if None in (spec.expected, spec.before_expected, spec.tolerance) or \
            abs(spec.expected - spec.before_expected) <= 2 * spec.tolerance:
        raise ValueError(f'{spec.spell} {NAME} needs expected and before_expected more than twice the tolerance '
                         f'apart, so one reading cannot pass in both phases')


def model(spec, value) -> dict:
    return {NAME: {'read': spec.metric}, 'evidence_metric': METRIC}
