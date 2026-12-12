import re

NAME = 'trigger_at_area'
ORDER = 33
AREA_UNIT = re.compile(r'area[1-9][0-9]*\Z')


def parse(raw) -> str:
    if not isinstance(raw, str) or AREA_UNIT.match(raw) is None:
        raise ValueError(f'trigger_at_area is an area dummy id (area1, area2, ...), not {raw!r}')
    return raw


def check(spec, value):
    if value is None:
        return
    from metric_delta_options import area_dummies
    raw = dict(spec.options).get('area_dummies')
    known = {area_dummies.area_dummy_id(index) for index in range(len(raw))} if raw is not None else set()
    if value not in known or spec.attack_swings or spec.trigger_item is not None:
        raise ValueError(f'{spec.spell} trigger_at_area {value} needs an area dummy of that id in area_dummies '
                         f'({sorted(known) or "absent"}) and a cast trigger')


def trigger_cast(spec, value: str, step: dict) -> dict:
    return {**step, 'target': value}


def fixtures(class_file: dict, spec, value: str, scenario: dict):
    scenario['contract'] += f' The trigger cast of {spec.trigger_spell} is made at {value}, not at the dummy.'
