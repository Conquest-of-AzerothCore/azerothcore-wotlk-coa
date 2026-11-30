NAME = 'weapon_set'
ORDER = 47


def parse(raw) -> str:
    if not isinstance(raw, str) or not raw.strip() or raw != raw.strip():
        raise ValueError(f'{NAME} must be a non-empty trimmed weapon set name, not {raw!r}')
    return raw


def class_file(class_file: dict, spec, name: str, records) -> dict:
    from profile import weapon_set_unfit_reason, with_weapon_set
    from values import weapon_requirement
    sets = class_file.get('weapon_sets')
    if not isinstance(sets, dict) or name not in sets:
        available = sorted(sets) if isinstance(sets, dict) else []
        raise ValueError(f'{spec.spell} {NAME} {name!r} is not in class_file weapon_sets {available}')
    requirement = weapon_requirement(records, spec.trigger_spell, class_file)
    unfit = weapon_set_unfit_reason(sets[name], requirement)
    if unfit is not None:
        raise ValueError(f'{spec.spell} {NAME} {name!r} does not fit trigger spell {spec.trigger_spell}: {unfit}')
    return with_weapon_set(class_file, name, requirement)


def fixtures(class_file: dict, spec, name: str, scenario: dict):
    scenario['contract'] += f' Per-entry weapon_set override equips {name}.'


def model(spec, name: str) -> dict:
    return {NAME: name}
