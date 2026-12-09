import re

NAME = 'setup_cast_targets'
ORDER = 26
UNITS = ('caster', 'dummy', 'enemy', 'corpse')
AREA_UNIT = re.compile(r'area[1-9][0-9]*\Z')


def parse(raw) -> tuple[str, ...]:
    if not isinstance(raw, list) or not raw or any(
            target not in UNITS and not (isinstance(target, str) and AREA_UNIT.match(target)) for target in raw):
        raise ValueError(f'setup_cast_targets is a non-empty list of {" or ".join(UNITS)} or an area dummy (area1, '
                         f'area2, ...), one per setup cast, not {raw!r}')
    return tuple(raw)


def check(spec, value):
    if value is None:
        return
    if len(value) != len(spec.setup_casts) or spec.setup_target is not None or spec.gate_cast or spec.attack_swings:
        raise ValueError(f'{spec.spell} setup_cast_targets names one target per setup cast, without setup_target, '
                         f'gate_cast or attack_swings')
    area_units = [target for target in value if AREA_UNIT.match(target)]
    if area_units:
        from metric_delta_options import area_dummies
        raw = dict(spec.options).get('area_dummies')
        known = {area_dummies.area_dummy_id(index) for index in range(len(raw))} if raw is not None else set()
        missing = [target for target in area_units if target not in known]
        if missing:
            raise ValueError(f'{spec.spell} setup_cast_targets names {missing}, which the entry\'s area_dummies '
                             f'({sorted(known) or "absent"}) does not create')


def setup_cast_target(spec, targets, index: int) -> str:
    return targets[index]


def fixtures(class_file: dict, spec, targets, scenario: dict):
    scenario['contract'] += (' The setup casts are made at their own targets: '
                             + ', '.join(f'{spell} at the {target}' for spell, target in zip(spec.setup_casts, targets))
                             + '.')
