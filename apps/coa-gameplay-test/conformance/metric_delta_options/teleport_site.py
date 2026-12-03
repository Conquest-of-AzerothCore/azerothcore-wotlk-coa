from dataclasses import dataclass

NAME = 'teleport_site'
ORDER = 13
SETTLE_MS = 2000
KEYS = frozenset({'map', 'x', 'y', 'z', 'o', 'source'})
COORDINATES = ('x', 'y', 'z', 'o')


@dataclass(frozen=True)
class TeleportSite:
    map: int
    x: float
    y: float
    z: float
    o: float
    source: str


def number(raw) -> bool:
    return isinstance(raw, (int, float)) and not isinstance(raw, bool)


def parse(raw) -> TeleportSite:
    if not isinstance(raw, dict) or set(raw) != KEYS or not isinstance(raw['map'], int) \
            or isinstance(raw['map'], bool) or raw['map'] < 0 or not all(number(raw[key]) for key in COORDINATES) \
            or not isinstance(raw['source'], str) or not raw['source'].strip():
        raise ValueError(f'teleport_site is {{"map": id, "x", "y", "z", "o": numbers, "source": text citing the '
                         f'coordinates}}, not {raw!r}')
    return TeleportSite(raw['map'], *(float(raw[key]) for key in COORDINATES), raw['source'].strip())


def fixtures(class_file: dict, spec, site: TeleportSite, scenario: dict):
    from profile import CASTER, base_steps
    prefix = base_steps(class_file)
    if scenario['steps'][:len(prefix)] != prefix:
        raise ValueError(f'{spec.spell} teleport_site finds no base steps to follow')
    scenario['steps'][len(prefix):len(prefix)] = [
        {'action': 'teleport', 'actor': CASTER, 'map': site.map, 'x': site.x, 'y': site.y, 'z': site.z, 'o': site.o},
        {'action': 'wait', 'label': 'teleport site settle', 'ms': SETTLE_MS}]
    if 'timeout_ms' in scenario:
        scenario['timeout_ms'] += SETTLE_MS
    scenario['contract'] += (f' Right after the base steps the caster is teleported to map {site.map} '
                             f'({site.x:g}, {site.y:g}, {site.z:g}), {site.source}, and waits {SETTLE_MS} ms there '
                             f'before both phases.')


def model(spec, site: TeleportSite) -> dict:
    return {NAME: {'map': site.map, 'x': site.x, 'y': site.y, 'z': site.z, 'o': site.o}}
