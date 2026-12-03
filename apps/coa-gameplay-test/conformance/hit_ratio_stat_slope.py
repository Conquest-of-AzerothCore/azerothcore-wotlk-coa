NAME = 'stat_slope'
ARMS = ('control', 'treatment')
STATS = ('attack_power', 'block_value', 'spell_power')
SPELL_POWER = 'spell_power'
KEYS = {'stat', 'coefficient', 'source', 'held', 'done_factor', 'school'}
DONE_FACTOR = 'done_factor'
DONE_METRIC = 'melee_spell_damage_done_scripted'
MAGIC_DONE_METRIC = 'spell_damage_done'
DONE_PROBE = 1000.0
WEAPON_DAMAGE_CLASSES = (2, 3)
MAGIC_DAMAGE_CLASSES = (0, 1)
SCHOOLS = range(1, 7)


def parse(raw) -> dict | None:
    if raw is None:
        return None
    held = raw.get('held', []) if isinstance(raw, dict) else None
    if not isinstance(raw, dict) or set(raw) - KEYS or not {'stat', 'coefficient', 'source'} <= set(raw) \
            or raw['stat'] not in STATS or type(raw['coefficient']) not in (int, float) or raw['coefficient'] <= 0 \
            or not isinstance(raw['source'], str) or not raw['source'].strip() \
            or not isinstance(held, list) or any(stat not in STATS or stat == raw['stat'] for stat in held) \
            or len(set(held)) != len(held) or type(raw.get(DONE_FACTOR, False)) is not bool:
        raise ValueError(f'hit_ratio {NAME} is {{"stat": one of {STATS}, "coefficient": above 0, "source": where the '
                         f'coefficient comes from, "held"?: other stats of {STATS} that must read the same in both '
                         f'arms, "{DONE_FACTOR}"?: bool, "school"?: the spell school 1 to 6 of a {SPELL_POWER} '
                         f'read}}, not {raw!r}')
    reads_spell_power = SPELL_POWER in (raw['stat'], *held)
    school = raw.get('school')
    if reads_spell_power != (school is not None) or school is not None and (
            isinstance(school, bool) or not isinstance(school, int) or school not in SCHOOLS):
        raise ValueError(f'hit_ratio {NAME} names a school 1 to 6 exactly when it reads {SPELL_POWER}, not '
                         f'{school!r}')
    parsed = {'stat': raw['stat'], 'coefficient': float(raw['coefficient']), 'source': raw['source'],
              'held': list(held), DONE_FACTOR: bool(raw.get(DONE_FACTOR, False))}
    return {**parsed, 'school': school} if reads_spell_power else parsed


def check_damage_class(spell: int, option: dict, observed: int, damage_class: int) -> None:
    if option[DONE_FACTOR] and damage_class not in WEAPON_DAMAGE_CLASSES + MAGIC_DAMAGE_CLASSES:
        raise ValueError(f'{spell} hit_ratio {NAME} {DONE_FACTOR} reads the done modifiers of a magic, melee or '
                         f'ranged spell, not of {observed} (DmgClass {damage_class})')


def done_metric(damage_class: int | None) -> str:
    return MAGIC_DONE_METRIC if damage_class in MAGIC_DAMAGE_CLASSES else DONE_METRIC


def check(spell: int, option: dict, expected: float, refused: dict) -> None:
    if abs(expected - option['coefficient']) > 1e-9:
        raise ValueError(f'{spell} hit_ratio {NAME} judges the coefficient, so the entry expected {expected!r} is the '
                         f'coefficient {option["coefficient"]!r}')
    used = sorted(name for name, present in refused.items() if present)
    if used:
        raise ValueError(f'{spell} hit_ratio {NAME} judges the per-hit difference of plain observed casts, not with '
                         f'{used}')


def label(prefix: str, arm: str, stat: str, trial: int) -> str:
    return f'{prefix} {arm} {NAME} {stat} {trial}'


def stats(option: dict) -> list[str]:
    return [option['stat'], *option['held']]


def reads(option: dict) -> list[str]:
    return [*stats(option), *([DONE_FACTOR] if option[DONE_FACTOR] else [])]


def read_step(option: dict, read: str, observed: int, target: str,
              damage_class: int | None = None) -> tuple[str, dict]:
    if read == DONE_FACTOR:
        return done_metric(damage_class), {'spell': observed, 'target': target}
    return (read, {'school': option['school']}) if read == SPELL_POWER else (read, {})


def model(option: dict, prefix: str, trials: int, damage_class: int | None = None) -> dict:
    magic = {'done_metric': MAGIC_DONE_METRIC} if option[DONE_FACTOR] and damage_class in MAGIC_DAMAGE_CLASSES else {}
    return {**option, **magic,
            'reads': {arm: {stat: [label(prefix, arm, stat, trial) for trial in range(1, trials + 1)]
                            for stat in reads(option)} for arm in ARMS}}


def contract(option: dict, caster: str, damage_class: int | None = None) -> str:
    held = (f'; {", ".join(option["held"])} must read the same in both arms' if option['held'] else '')
    probed = ('Unit::SpellDamageBonusDone' if done_metric(damage_class) == MAGIC_DONE_METRIC
              else 'Unit::MeleeDamageBonusDone and the scripted taken modifiers')
    done = (f', times the damage-done factor {done_metric(damage_class)} of a {DONE_PROBE:g} probe of the observed '
            f'spell at its target over {DONE_PROBE:g} ({probed}), read before '
            f'every observed cast and the same in both arms' if option[DONE_FACTOR] else '')
    return (f'; the {caster}\'s {option["stat"]} is read before every observed cast and must hold one value per arm; '
            f'the per-hit mean of the treatment arm over the control arm must differ by {option["coefficient"]:g} '
            f'times the {option["stat"]} difference of the arms ({option["source"]}){done}{held}; the ratio of the '
            f'arms is not judged')


def arm_values(runs, option: dict) -> dict | str:
    found = {}
    for arm in ARMS:
        for stat in reads(option):
            values = set()
            for number, run in enumerate(runs, start=1):
                for read in option['reads'][arm][stat]:
                    value = run.values.get(read)
                    if value is None:
                        part = f' (part {number})' if len(runs) > 1 else ''
                        return f'"{read}"{part} reads nothing'
                    values.add(value)
            if len(values) != 1:
                return f'the {arm} arm\'s {stat} moved between its trials: {sorted(values)}'
            found[(arm, stat)] = values.pop()
    for stat in [*option['held'], *([DONE_FACTOR] if option[DONE_FACTOR] else [])]:
        if found[('control', stat)] != found[('treatment', stat)]:
            return (f'the held {stat} differs between the arms: {found[("control", stat)]:g} against '
                    f'{found[("treatment", stat)]:g}')
    if found[('treatment', option['stat'])] == found[('control', option['stat'])]:
        return f'the arms read the same {option["stat"]} {found[("control", option["stat"])]:g}'
    return found


def factor(option: dict, found: dict) -> float:
    return found[('control', DONE_FACTOR)] / DONE_PROBE if option[DONE_FACTOR] else 1.0


def expected_delta(option: dict, found: dict) -> float:
    stat = option['stat']
    return option['coefficient'] * (found[('treatment', stat)] - found[('control', stat)]) * factor(option, found)


def text(option: dict, found: dict, bonus) -> str:
    stat = option['stat']
    low, high = found[('control', stat)], found[('treatment', stat)]
    scale = factor(option, found)
    step = (high - low) * scale
    held = ''.join(f', {name} {found[("control", name)]:g} in both arms' for name in option['held'])
    done = (f', damage-done factor {scale:g} ({option.get("done_metric", DONE_METRIC)} '
            f'{found[("control", DONE_FACTOR)]:g} of {DONE_PROBE:g}) '
            f'in both arms' if option[DONE_FACTOR] else '')
    stated = (f'{option["coefficient"]:g} x {high - low:g}' + (f' x {scale:g}' if option[DONE_FACTOR] else '') +
              f' = {expected_delta(option, found):.6g}')
    ends = sorted((bonus.low / step, bonus.high / step)) if bonus.half < float('inf') else None
    slope = (f'measured coefficient {bonus.measured / step:.5g} per point' +
             (f' (99% interval {ends[0]:.5g} to {ends[1]:.5g})' if ends else ''))
    return (f'; {NAME}: {stat} {low:g} control and {high:g} treatment{held}{done}; the stated difference is '
            f'{stated} per hit ({option["source"]}); {slope}')
