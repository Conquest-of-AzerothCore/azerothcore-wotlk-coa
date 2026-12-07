from dataclasses import dataclass

NAME = 'cancel_aura_after_ms'
ORDER = 97


@dataclass(frozen=True)
class CancelAuraAfter:
    spell: int
    ms: int


def parse(raw) -> CancelAuraAfter:
    if not isinstance(raw, dict) or set(raw) != {'spell', 'ms'} \
            or any(type(raw[key]) is not int or raw[key] <= 0 for key in raw):
        raise ValueError(f'{NAME} is {{"spell", "ms"}} with two whole positive numbers, not {raw!r}')
    return CancelAuraAfter(raw['spell'], raw['ms'])


def check(spec, value):
    if value is None:
        return
    from metric_delta_options import option_modules
    if value.ms >= spec.wait_ms:
        raise ValueError(f'{spec.spell} {NAME} cancels at {value.ms} ms, not inside the wait of {spec.wait_ms} ms')
    present = dict(spec.options)
    others = [module.NAME for module in option_modules()
              if module.NAME != NAME and module.NAME in present and hasattr(module, 'after_trigger_steps')]
    if others or spec.attack_swings or spec.target_health_after is not None \
            or (spec.strike is not None and spec.strike.after_trigger_ms is not None):
        raise ValueError(f'{spec.spell} {NAME} times the cancel from the trigger cast: no attack_swings, strike or '
                         f'health change after the trigger, or option with after-trigger steps ({others})')


def cancel_step(value: CancelAuraAfter) -> dict:
    from profile import CASTER
    return {'action': 'cancel_aura', 'actor': CASTER, 'spell': value.spell}


def after_trigger_steps(spec, value: CancelAuraAfter, after: bool) -> list[dict]:
    if not after:
        return []
    return [{'action': 'wait', 'label': 'before the cancel', 'ms': value.ms}, cancel_step(value)]


def fixtures(class_file: dict, spec, value: CancelAuraAfter, scenario: dict):
    steps = scenario['steps']
    cancels = [index for index, step in enumerate(steps) if step == cancel_step(value)]
    if len(cancels) != 1 or steps[cancels[0] + 1] != {'action': 'wait', 'ms': spec.wait_ms}:
        raise ValueError(f'{spec.spell} {NAME} found no single cancel followed by the wait of the treatment cast')
    steps[cancels[0] + 1] = {'action': 'wait', 'ms': spec.wait_ms - value.ms}
    scenario['contract'] += (f' In the treatment phase only, the caster sends the client cancel of aura {value.spell} '
                             f'{value.ms} ms after the cast of {spec.trigger_spell}; the reading still follows that '
                             f'cast by {spec.wait_ms} ms.')


def model(spec, value: CancelAuraAfter) -> dict:
    return {NAME: {'spell': value.spell, 'ms': value.ms}}
