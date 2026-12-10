from mitigation import armor_reduction

NAME = 'stat_slope'
ARMS = ('control', 'treatment')
STATS = ('attack_power', 'block_value', 'spell_power', 'stamina', 'ranged_attack_power', 'spirit')
SPELL_POWER = 'spell_power'
STAT_READS = {'stamina': ('stat', {'stat': 2}), 'spirit': ('stat', {'stat': 4})}
KEYS = {'stat', 'coefficient', 'source', 'held', 'done_factor', 'done_effect', 'school', 'armor'}
ARMOR = 'armor'
TARGET_ARMOR = 'target_armor'
TARGET_LEVEL = 'target_level'
ARMOR_READS = (TARGET_ARMOR, TARGET_LEVEL)
PHYSICAL_SCHOOL_MASK = 1
DONE_FACTOR = 'done_factor'
DONE_METRIC = 'melee_spell_damage_done_scripted'
MAGIC_DONE_METRIC = 'spell_damage_done'
DONE_PROBE = 1000.0
WEAPON_DAMAGE_CLASSES = (2, 3)
MAGIC_DAMAGE_CLASSES = (0, 1)
SCHOOLS = range(1, 7)
DONE_EFFECT = 'done_effect'
DONE_LOW = 'done_probe'
DONE_HIGH = 'done_probe_doubled'
SPELL_PATH_BASES = {DONE_LOW: 1000, DONE_HIGH: 2000}
SPELL_PATH_TRUNCATION = 1.0
EFFECTS = range(3)
SPELL_EFFECT_SCHOOL_DAMAGE = 2


def parse(raw) -> dict | None:
    if raw is None:
        return None
    held = raw.get('held', []) if isinstance(raw, dict) else None
    if not isinstance(raw, dict) or set(raw) - KEYS or not {'stat', 'coefficient', 'source'} <= set(raw) \
            or raw['stat'] not in STATS or type(raw['coefficient']) not in (int, float) or raw['coefficient'] <= 0 \
            or not isinstance(raw['source'], str) or not raw['source'].strip() \
            or not isinstance(held, list) or any(stat not in STATS or stat == raw['stat'] for stat in held) \
            or len(set(held)) != len(held) or type(raw.get(DONE_FACTOR, False)) is not bool \
            or type(raw.get(ARMOR, False)) is not bool or DONE_EFFECT in raw and (
                type(raw[DONE_EFFECT]) is not int or raw[DONE_EFFECT] not in EFFECTS
                or raw.get(DONE_FACTOR) is not True):
        raise ValueError(f'hit_ratio {NAME} is {{"stat": one of {STATS}, "coefficient": above 0, "source": where the '
                         f'coefficient comes from, "held"?: other stats of {STATS} that must read the same in both '
                         f'arms, "{DONE_FACTOR}"?: bool, "{DONE_EFFECT}"?: the damage effect index 0 to 2 of a '
                         f'{DONE_FACTOR} read on the spell path, "school"?: the spell school 1 to 6 of a {SPELL_POWER} '
                         f'read, "{ARMOR}"?: bool}}, not {raw!r}')
    reads_spell_power = SPELL_POWER in (raw['stat'], *held)
    school = raw.get('school')
    if reads_spell_power != (school is not None) or school is not None and (
            isinstance(school, bool) or not isinstance(school, int) or school not in SCHOOLS):
        raise ValueError(f'hit_ratio {NAME} names a school 1 to 6 exactly when it reads {SPELL_POWER}, not '
                         f'{school!r}')
    parsed = {'stat': raw['stat'], 'coefficient': float(raw['coefficient']), 'source': raw['source'],
              'held': list(held), DONE_FACTOR: bool(raw.get(DONE_FACTOR, False)),
              **({DONE_EFFECT: raw[DONE_EFFECT]} if DONE_EFFECT in raw else {}),
              **({ARMOR: True} if raw.get(ARMOR) else {})}
    return {**parsed, 'school': school} if reads_spell_power else parsed


def check_damage_class(spell: int, option: dict, observed: int, damage_class: int) -> None:
    if option[DONE_FACTOR] and damage_class not in WEAPON_DAMAGE_CLASSES + MAGIC_DAMAGE_CLASSES:
        raise ValueError(f'{spell} hit_ratio {NAME} {DONE_FACTOR} reads the done modifiers of a magic, melee or '
                         f'ranged spell, not of {observed} (DmgClass {damage_class})')


def check_done_effect(spell: int, option: dict, observed: int, effect_kind: int | None) -> None:
    if spell_path(option) and effect_kind != SPELL_EFFECT_SCHOOL_DAMAGE:
        raise ValueError(f'{spell} hit_ratio {NAME} {DONE_EFFECT} probes Unit::SpellDamageBonusDone for a '
                         f'SPELL_EFFECT_SCHOOL_DAMAGE effect, not {observed} Effect[{option[DONE_EFFECT]}] '
                         f'{effect_kind}')


def check_armor(spell: int, option: dict, observed: int, school_mask: int) -> None:
    if option.get(ARMOR) and school_mask != PHYSICAL_SCHOOL_MASK:
        raise ValueError(f'{spell} hit_ratio {NAME} {ARMOR} scales the slope by the target\'s armor reduction, which '
                         f'only a Physical hit takes, not {observed} (SchoolMask {school_mask})')


def spell_path(option: dict) -> bool:
    return DONE_EFFECT in option


def done_metric(damage_class: int | None, option: dict | None = None) -> str:
    return MAGIC_DONE_METRIC if damage_class in MAGIC_DAMAGE_CLASSES or option and spell_path(option) else DONE_METRIC


def done_reads(option: dict) -> list[str]:
    if not option[DONE_FACTOR]:
        return []
    return list(SPELL_PATH_BASES) if spell_path(option) else [DONE_FACTOR]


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


def held_reads(option: dict) -> list[str]:
    return [*option['held'], *([DONE_FACTOR] if option[DONE_FACTOR] and not spell_path(option) else []),
            *(ARMOR_READS if option.get(ARMOR) else ())]


def reads(option: dict) -> list[str]:
    return [*stats(option), *done_reads(option), *(ARMOR_READS if option.get(ARMOR) else ())]


def read_actor(read: str, caster: str, target: str) -> str:
    return target if read == TARGET_ARMOR else caster


def read_step(option: dict, read: str, observed: int, target: str,
              damage_class: int | None = None) -> tuple[str, dict]:
    if read == DONE_FACTOR:
        return done_metric(damage_class), {'spell': observed, 'target': target}
    if read in SPELL_PATH_BASES:
        return MAGIC_DONE_METRIC, {'spell': observed, 'target': target, 'base': SPELL_PATH_BASES[read],
                                   'effect': option[DONE_EFFECT]}
    if read == TARGET_ARMOR:
        return 'armor', {}
    if read == TARGET_LEVEL:
        return 'view_level', {'target': target}
    if read in STAT_READS:
        metric, fields = STAT_READS[read]
        return metric, dict(fields)
    return (read, {'school': option['school']}) if read == SPELL_POWER else (read, {})


def model(option: dict, prefix: str, trials: int, damage_class: int | None = None,
          caster_level: int | None = None) -> dict:
    magic = ({'done_metric': MAGIC_DONE_METRIC}
             if option[DONE_FACTOR] and done_metric(damage_class, option) == MAGIC_DONE_METRIC else {})
    if option.get(ARMOR) and caster_level is None:
        raise ValueError(f'hit_ratio {NAME} {ARMOR} needs the caster level of the armor reduction')
    level = {'caster_level': caster_level} if option.get(ARMOR) else {}
    return {**option, **magic, **level,
            'reads': {arm: {stat: [label(prefix, arm, stat, trial) for trial in range(1, trials + 1)]
                            for stat in reads(option)} for arm in ARMS}}


def contract(option: dict, caster: str, damage_class: int | None = None) -> str:
    held = (f'; {", ".join(option["held"])} must read the same in both arms' if option['held'] else '')
    probed = ('Unit::SpellDamageBonusDone' if done_metric(damage_class) == MAGIC_DONE_METRIC
              else 'Unit::MeleeDamageBonusDone and the scripted taken modifiers')
    done = (f', times the damage-done factor {done_metric(damage_class)} of a {DONE_PROBE:g} probe of the observed '
            f'spell at its target over {DONE_PROBE:g} ({probed}), read before '
            f'every observed cast and the same in both arms' if option[DONE_FACTOR] else '')
    if spell_path(option):
        low, high = SPELL_PATH_BASES.values()
        done = (f', times the damage-done factor of the observed spell\'s Effect[{option[DONE_EFFECT]}] at its '
                f'target: {MAGIC_DONE_METRIC} of a {high} probe minus a {low} probe, over {high - low} '
                f'(Unit::SpellDamageBonusDone, the path of SPELL_EFFECT_SCHOOL_DAMAGE; the attack and spell power '
                f'terms and flat modifiers cancel), read before every observed cast and the same in both arms within '
                f'{SPELL_PATH_TRUNCATION:g} point of truncation')
    armor = (', times one minus the armor reduction of the target\'s armor and level, read before every observed '
             'cast and the same in both arms (a Physical hit\'s armor mitigation)' if option.get(ARMOR) else '')
    return (f'; the {caster}\'s {option["stat"]} is read before every observed cast and must hold one value per arm; '
            f'the per-hit mean of the treatment arm over the control arm must differ by {option["coefficient"]:g} '
            f'times the {option["stat"]} difference of the arms ({option["source"]}){done}{armor}{held}; the ratio of '
            f'the arms is not judged')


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
    for stat in held_reads(option):
        if found[('control', stat)] != found[('treatment', stat)]:
            return (f'the held {stat} differs between the arms: {found[("control", stat)]:g} against '
                    f'{found[("treatment", stat)]:g}')
    if spell_path(option):
        points = {arm: found[(arm, DONE_HIGH)] - found[(arm, DONE_LOW)] for arm in ARMS}
        if abs(points['control'] - points['treatment']) > SPELL_PATH_TRUNCATION:
            return (f'the held {DONE_FACTOR} differs between the arms: {points["control"]:g} against '
                    f'{points["treatment"]:g} points per {DONE_PROBE:g}')
    if found[('treatment', option['stat'])] == found[('control', option['stat'])]:
        return f'the arms read the same {option["stat"]} {found[("control", option["stat"])]:g}'
    return found


def armor_factor(option: dict, found: dict) -> float:
    if not option.get(ARMOR):
        return 1.0
    return 1.0 - armor_reduction(int(found[('control', TARGET_ARMOR)]), int(option['caster_level']),
                                 int(found[('control', TARGET_LEVEL)]))


def done_points(option: dict, found: dict) -> float:
    if spell_path(option):
        return sum(found[(arm, DONE_HIGH)] - found[(arm, DONE_LOW)] for arm in ARMS) / len(ARMS)
    return found[('control', DONE_FACTOR)]


def factor(option: dict, found: dict) -> float:
    return (done_points(option, found) / DONE_PROBE if option[DONE_FACTOR] else 1.0) * armor_factor(option, found)


def expected_delta(option: dict, found: dict) -> float:
    stat = option['stat']
    return option['coefficient'] * (found[('treatment', stat)] - found[('control', stat)]) * factor(option, found)


def text(option: dict, found: dict, bonus) -> str:
    stat = option['stat']
    low, high = found[('control', stat)], found[('treatment', stat)]
    scale = factor(option, found)
    step = (high - low) * scale
    held = ''.join(f', {name} {found[("control", name)]:g} in both arms' for name in option['held'])
    done = (f', damage-done factor {scale / armor_factor(option, found):g} ({option.get("done_metric", DONE_METRIC)} '
            f'{found[("control", DONE_FACTOR)]:g} of {DONE_PROBE:g}) '
            f'in both arms' if option[DONE_FACTOR] and not spell_path(option) else '')
    if spell_path(option):
        probes = '; '.join(f'{arm} {found[(arm, DONE_HIGH)]:g} - {found[(arm, DONE_LOW)]:g}' for arm in ARMS)
        done = (f', damage-done factor {scale / armor_factor(option, found):g} ({MAGIC_DONE_METRIC} Effect'
                f'[{option[DONE_EFFECT]}] {SPELL_PATH_BASES[DONE_HIGH]} - {SPELL_PATH_BASES[DONE_LOW]} probes: '
                f'{probes}, of {DONE_PROBE:g})')
    armor = (f', armor factor {armor_factor(option, found):.6g} (target armor {found[("control", TARGET_ARMOR)]:g} at '
             f'level {found[("control", TARGET_LEVEL)]:g}, caster level {option["caster_level"]}) in both arms'
             if option.get(ARMOR) else '')
    scaled = option[DONE_FACTOR] or option.get(ARMOR)
    stated = (f'{option["coefficient"]:g} x {high - low:g}' + (f' x {scale:g}' if scaled else '') +
              f' = {expected_delta(option, found):.6g}')
    ends = sorted((bonus.low / step, bonus.high / step)) if bonus.half < float('inf') else None
    slope = (f'measured coefficient {bonus.measured / step:.5g} per point' +
             (f' (99% interval {ends[0]:.5g} to {ends[1]:.5g})' if ends else ''))
    return (f'; {NAME}: {stat} {low:g} control and {high:g} treatment{held}{done}{armor}; the stated difference is '
            f'{stated} per hit ({option["source"]}); {slope}')
