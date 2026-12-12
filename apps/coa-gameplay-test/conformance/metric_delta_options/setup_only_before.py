NAME = 'setup_only_before'
ORDER = 26
AFTER_PHASE_SETUP_OPTIONS = ('after_setup_reads', 'after_setup_stacks', 'after_setup_auras',
                              'after_setup_owned_auras')


def parse(raw) -> bool:
    if raw is not True:
        raise ValueError(f'setup_only_before is true or absent, not {raw!r}')
    return True


def check(spec, only_before):
    if not only_before:
        return
    present = dict(spec.options)
    if not spec.setup_in_before or any(name in present for name in AFTER_PHASE_SETUP_OPTIONS):
        raise ValueError(f'{spec.spell} setup_only_before needs setup_in_before and no read of the after phase\'s setup '
                         f'casts ({", ".join(AFTER_PHASE_SETUP_OPTIONS)})')


def fixtures(class_file: dict, spec, only_before: bool, scenario: dict):
    scenario['contract'] += (f' The setup casts {list(spec.setup_casts)} are made in the before phase only; the after '
                             f'phase casts the trigger on the state they left.')
