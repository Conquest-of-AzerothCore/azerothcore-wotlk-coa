NAME = 'control_wait'
ORDER = 60
LABEL = 'timed no-cast control on the caster'


def parse(raw) -> bool:
    if raw is not True:
        raise ValueError(f'control_wait is true, not {raw!r}')
    return raw


def check(spec, applies):
    if applies is None:
        return
    options = dict(spec.options)
    if 'ally_arm' in options:
        raise ValueError(f'{spec.spell} control_wait is the form without an ally arm; with one, use ally_arm '
                         f'control_wait')
    if spec.cast_in_before or spec.trigger_only_after or spec.gate_timing != 'between' or spec.setup_only_after \
            or spec.setup_in_before or spec.attack_swings or spec.strike is not None or spec.target_casts_before \
            or spec.enemy_casts_in_before or spec.caster_health is not None:
        raise ValueError(f'{spec.spell} control_wait times an uncast before phase only: cast_in_before false, the '
                         f'default gate timing, no trigger_only_after, setup_only_after, setup_in_before, swings, '
                         f'strike, target casts before, enemy casts in before or caster_health')
    if (spec.setup_casts and spec.setup_wait_ms) or spec.enemy_casts or spec.helper_casts or spec.target_casts:
        raise ValueError(f'{spec.spell} control_wait reads the uncast control at the treatment\'s interval only '
                         f'without after-phase-only acts: no setup_wait_ms, enemy, helper or target casts')


def phase_steps(spec, applies: bool, after: bool) -> list[dict]:
    if after:
        return []
    return [{'action': 'wait', 'label': LABEL, 'ms': spec.wait_ms}]


def waited(steps: list[dict]) -> int:
    return sum(step['ms'] for step in steps if step['action'] == 'wait')


def fixtures(class_file: dict, spec, applies: bool, scenario: dict):
    from behaviours import metric_delta_label
    from profile import CASTER
    steps = scenario['steps']
    labels = [step.get('label') for step in steps]
    before = labels.index(metric_delta_label(spec, 'before'))
    after = labels.index(metric_delta_label(spec, 'after'))
    control = waited(steps[labels.index(LABEL):before])
    trigger = max(index for index, step in enumerate(steps[:after])
                  if step['action'] in ('cast', 'use_item') and step.get('actor') == CASTER
                  and step.get('spell') == spec.trigger_spell)
    treatment = waited(steps[trigger + 1:after])
    if treatment != control:
        raise ValueError(f'{spec.spell} control_wait reads the uncast control {control} ms after its wait starts but '
                         f'the treatment {treatment} ms after the trigger: no option waits after the trigger, so '
                         f'both intervals match')
    scenario['contract'] += (f' The uncast before phase waits {spec.wait_ms} ms, the after phase\'s interval from '
                             f'the trigger to its reading, after its phase fixtures and before its reading (timed '
                             f'no-cast control on the caster, no ally arm).')


def model(spec, applies: bool) -> dict:
    return {NAME: spec.wait_ms}
