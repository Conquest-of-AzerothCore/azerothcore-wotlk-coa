NAME = 'swing_cast'
METRIC = 'spell_damage_total'
SPELL_ATTR0_ON_NEXT_SWING_NO_DAMAGE = 0x00000004


def parse(entry: dict) -> int | None:
    raw = entry.get(NAME)
    if raw is None:
        return None
    if type(raw) is not int or raw <= 0 or entry.get('swing_hand') != 0:
        raise ValueError(f'{entry["spell"]} hit_ratio {NAME} is a spell id cast before every main-hand swing, so it '
                         f'needs swing_hand 0; here {raw!r} with swing_hand {entry.get("swing_hand")!r}')
    return raw


def check(records, spec) -> None:
    if spec.swing_cast is None:
        return
    if not int(records.field('Spell', spec.swing_cast, 'Attributes')) & SPELL_ATTR0_ON_NEXT_SWING_NO_DAMAGE:
        raise ValueError(f'{spec.spell} hit_ratio {NAME} {spec.swing_cast} lacks SPELL_ATTR0_ON_NEXT_SWING_NO_DAMAGE '
                         f'(Attributes 0x4), so it does not strike on the next swing')
    if spec.versus is not None or spec.expected_token or spec.scale_auras or spec.off_hand_item is not None:
        raise ValueError(f'{spec.spell} hit_ratio {NAME} reads the spell hits of its next-swing cast, without versus, '
                         f'expected_token, scale_auras or an off_hand_item')


def fields(spec, target: str) -> dict:
    return {'spell': spec.swing_cast, 'target': target}


def contract(spell: int, target: str) -> str:
    return (f'; before every swing the caster casts {spell} at the {target} (SPELL_ATTR0_ON_NEXT_SWING_NO_DAMAGE: '
            f'it strikes on that swing) and the arms read the damage and hits of {spell}, not the main-hand melee '
            f'hits; a trial whose swing lands no hit of {spell} is not counted')


def landed(totals: list[float], counts: list[float]) -> tuple[list[float], list[float]]:
    kept = [(total, count) for total, count in zip(totals, counts) if count > 0]
    return [total for total, _ in kept], [count for _, count in kept]
