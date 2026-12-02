NAME = 'learn_after_specialization'
ORDER = 28


def parse(raw) -> list[int]:
    if not isinstance(raw, list) or not raw or not all(type(spell) is int and spell > 0 for spell in raw) \
            or len(set(raw)) != len(raw):
        raise ValueError(f'learn_after_specialization is a non-empty list of distinct spell ids, not {raw!r}')
    return list(raw)


def check(spec, spells):
    if spells is None:
        return
    if 'specialization' not in dict(spec.options):
        raise ValueError(f'{spec.spell} learn_after_specialization requires specialization; use learn otherwise')


def phase_steps(spec, spells: list[int], after: bool) -> list[dict]:
    from profile import CASTER
    if after:
        return []
    return [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in spells]


def fixtures(class_file: dict, spec, spells: list[int], scenario: dict):
    specialization = dict(spec.options)['specialization']
    scenario['contract'] += (
        f' After switching to specialization {specialization}, {spells} are learned before the before reading, a '
        f'precondition fixture: the switch removes the CoA talent spells the caster knew, so a spell learned before '
        f'it is gone in both arms.')
