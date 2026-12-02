NAME = 'swing_phase_aura_amounts'
ORDER = 3


def parse(raw) -> bool:
    if raw is not True:
        raise ValueError(f'metric_delta swing_phase_aura_amounts is true or absent, not {raw!r}')
    return True


def amounts_of(spec) -> tuple:
    return dict(spec.options).get('phase_aura_amounts') or ()


def check(spec, value):
    if value is None:
        return
    from metric_delta_options.phase_aura_amounts import phase_aura_of
    amounts = amounts_of(spec)
    if not spec.attack_swings or not amounts:
        raise ValueError(f'{spec.spell} swing_phase_aura_amounts carries phase_aura_amounts into auto-attack phases, '
                         f'which needs attack_swings and phase_aura_amounts')
    after_only = [spell for spell, _, _ in amounts if phase_aura_of(spec, spell, False) is None]
    if after_only:
        raise ValueError(f'{spec.spell} swing_phase_aura_amounts sets amounts of {after_only}, which are not phase '
                         f'auras: an auto-attack phase sets phase auras only')


def attack_phase_steps(spec, value, after: bool) -> list[dict]:
    from metric_delta_options.phase_aura_amounts import phase_steps
    return phase_steps(spec, amounts_of(spec), False)


def fixtures(class_file: dict, spec, value, scenario: dict):
    scenario['contract'] += (f' Each auto-attack phase also sets the phase aura amounts '
                             f'{[list(amount) for amount in amounts_of(spec)]} (spell, effect, amount) before it '
                             f'starts attacking.')
