from dataclasses import dataclass

from hits import CREATURE_WEAPON, CreatureWeapon
from profile import CASTER, measurement

KEYS = frozenset({'min_per_level', 'max_per_level', 'rap', 'intellect', 'attack_time_ms', 'source'})
READS = (('attack_power', 'owned_creature_attack_power'), ('attack_time_ms', 'owned_creature_attack_time_ms'),
         ('weapon_min', 'owned_creature_weapon_damage_min'))


@dataclass(frozen=True)
class CreatureWeaponEntry:
    weapon: CreatureWeapon
    source: str


def number(value) -> bool:
    return type(value) in (int, float) and value >= 0


def parse(entry: dict) -> CreatureWeaponEntry | None:
    if CREATURE_WEAPON not in entry:
        return None
    data = entry[CREATURE_WEAPON]
    if type(data) is not dict or set(data) != KEYS:
        raise ValueError(f'{entry["spell"]} script_hit {CREATURE_WEAPON} holds exactly {sorted(KEYS)}, not {data!r}')
    if (not all(number(data[key]) for key in ('min_per_level', 'max_per_level', 'rap', 'intellect'))
            or data['min_per_level'] > data['max_per_level'] or data['max_per_level'] <= 0
            or type(data['attack_time_ms']) is not int or data['attack_time_ms'] <= 0
            or type(data['source']) is not str or not data['source']):
        raise ValueError(f'{entry["spell"]} script_hit {CREATURE_WEAPON} needs non-negative per-level damage with '
                         f'min <= max, non-negative attack power coefficients, a positive whole attack_time_ms and '
                         f'a source, not {data!r}')
    if type(entry.get('caster_entry')) is not int or entry.get('creature_cast') is not True \
            or entry.get('normalized_value') is not True:
        raise ValueError(f'{entry["spell"]} script_hit {CREATURE_WEAPON} is a part of a creature_cast, '
                         f'normalized_value hit of a caster_entry creature')
    weapon = CreatureWeapon(entry['caster_entry'], float(data['min_per_level']), float(data['max_per_level']),
                            float(data['rap']), float(data['intellect']), data['attack_time_ms'])
    return CreatureWeaponEntry(weapon, data['source'])


def read_label(label: str, name: str) -> str:
    return f'{label} creature {name}'


def reads(creature: CreatureWeaponEntry | None, label: str) -> list[dict]:
    if creature is None:
        return []
    return [measurement(read_label(label, name), CASTER, metric, entry=creature.weapon.entry)
            for name, metric in READS]


def record(creature: CreatureWeaponEntry, label: str) -> dict:
    weapon = creature.weapon
    return {'entry': weapon.entry, 'min_per_level': weapon.min_per_level, 'max_per_level': weapon.max_per_level,
            'rap': weapon.rap, 'intellect': weapon.intellect, 'reference_attack_time_ms': weapon.attack_time_ms,
            'source': creature.source, 'reads': {name: read_label(label, name) for name, _ in READS}}


def rule(creature: CreatureWeaponEntry | None) -> str:
    if creature is None:
        return ''
    weapon = creature.weapon
    return (f'; the strike rolls the weapon of creature {weapon.entry}: level x {weapon.min_per_level:g} .. '
            f'x {weapon.max_per_level:g} plus its attack power / 14, times its attack time, read after the trials '
            f'(reference attack power {weapon.rap:g} x RAP + {weapon.intellect:g} x Intellect, '
            f'{weapon.attack_time_ms} ms; {creature.source}); its read weapon minimum must equal the modelled one')


def setup_casts(entry: dict) -> tuple[tuple[int, str], ...]:
    casts = entry.get('setup_casts', ())
    if not isinstance(casts, (list, tuple)) or any(
            not isinstance(cast, (list, tuple)) or len(cast) != 2 or type(cast[0]) is not int or cast[0] <= 0
            or type(cast[1]) is not str for cast in casts):
        raise ValueError(f'{entry["spell"]} script_hit setup_casts is a list of [spell, target], not {casts!r}')
    return tuple((spell, target) for spell, target in casts)
