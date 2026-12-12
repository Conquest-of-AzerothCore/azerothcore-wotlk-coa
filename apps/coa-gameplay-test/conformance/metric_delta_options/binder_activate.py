from dataclasses import dataclass, replace

NAME = 'binder_activate'
ORDER = 14
INNKEEPER = 'innkeeper'
SITE_SETTLE_MS = 2000
BIND_SETTLE_MS = 1000
RELOCATE_STEP_YD = 20
AWAY_STEPS = 2
KEYS = frozenset({'entry', 'source'})
SPELL_EFFECT_TELEPORT_UNITS = 5
TARGET_DEST_HOME = 9
SETTLE_LABEL = 'teleport site settle'
MOMENTS = ('before', 'after')


@dataclass(frozen=True)
class BinderActivate:
    entry: int
    source: str


def parse(raw) -> BinderActivate:
    if not isinstance(raw, dict) or set(raw) != KEYS or type(raw['entry']) is not int or raw['entry'] < 1 \
            or not isinstance(raw['source'], str) or not raw['source'].strip():
        raise ValueError(f'{NAME} is {{"entry": innkeeper creature, "source": text citing it}}, not {raw!r}')
    return BinderActivate(raw['entry'], raw['source'].strip())


def check(spec, value: BinderActivate | None):
    if value is None:
        return
    from profile import CASTER
    if dict(spec.options).get('teleport_site') is None or spec.target != CASTER or not spec.cast_in_before \
            or spec.metric != 'position_x' or spec.fields or spec.setup_casts or spec.attack_swings:
        raise ValueError(f'{spec.spell} {NAME} needs a teleport_site, a self-cast trigger cast in both phases, no '
                         f'setup casts or swings, and reads position_x without fields')


def teleports_home(class_file: dict, spell: int) -> bool:
    from pathlib import Path
    from profile import DBC_DIR
    from tooltip import Records
    from values import dataset
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    return any(records.field('Spell', spell, f'Effect[{index}]') == SPELL_EFFECT_TELEPORT_UNITS
               and TARGET_DEST_HOME in (records.field('Spell', spell, f'EffectImplicitTargetA[{index}]'),
                                        records.field('Spell', spell, f'EffectImplicitTargetB[{index}]'))
               for index in range(3))


def start_label(spec, moment: str) -> str:
    return f'{spec.spell} {NAME} start x {moment}'


def phase_steps(spec, value: BinderActivate, after: bool) -> list[dict]:
    from profile import CASTER, measurement
    site = dict(spec.options)['teleport_site']
    bind = ([{'action': 'binder_activate', 'actor': CASTER, 'target': INNKEEPER},
             {'action': 'wait', 'label': 'bind settle', 'ms': BIND_SETTLE_MS}] if after else [])
    return ([{'action': 'teleport', 'actor': CASTER, 'map': site.map, 'x': site.x, 'y': site.y, 'z': site.z,
              'o': site.o},
             {'action': 'wait', 'label': 'binder site settle', 'ms': SITE_SETTLE_MS}]
            + bind
            + [{'action': 'relocate', 'actor': CASTER, 'dx': -RELOCATE_STEP_YD} for _ in range(AWAY_STEPS)]
            + [measurement(start_label(spec, MOMENTS[after]), CASTER, 'position_x')])


def fixtures(class_file: dict, spec, value: BinderActivate, scenario: dict):
    from profile import CASTER
    if not teleports_home(class_file, spec.trigger_spell):
        raise ValueError(f'{spec.spell} {NAME} needs a trigger that teleports the caster to its home bind '
                         f'(SPELL_EFFECT_TELEPORT_UNITS at TARGET_DEST_HOME)')
    steps = scenario['steps']
    settle = next(index for index, step in enumerate(steps) if step.get('label') == SETTLE_LABEL)
    steps.insert(settle + 1, {'action': 'summon', 'actor': CASTER, 'as': INNKEEPER, 'entry': value.entry})
    away = RELOCATE_STEP_YD * AWAY_STEPS
    scenario['contract'] += (
        f' At the site the caster summons innkeeper {value.entry} ({value.source}) beside it. Each phase starts '
        f'with a teleport back to the site; in the after phase only, the caster makes that inn its home (native '
        f'CMSG_BINDER_ACTIVATE at the innkeeper, the harness walks it up first) and waits {BIND_SETTLE_MS} ms. Then '
        f'the caster is moved {away} yd along -x before its cast, so the cast reads the old home bind before and '
        f'the inn after. The caster\'s x is read right before each cast: a reading less than {away - 1} yd from it '
        f'(a cast that did not move the caster) alerts.')


def model(spec, value: BinderActivate) -> dict:
    from behaviours import metric_delta_label
    return {NAME: {'entry': value.entry, 'away_yd': RELOCATE_STEP_YD * AWAY_STEPS,
                   'reads': {moment: [start_label(spec, moment), metric_delta_label(spec, moment)]
                             for moment in MOMENTS}}}


def verdict(verdict, run, value: dict):
    if verdict.status == 'unmeasured':
        return verdict
    least = value['away_yd'] - 1
    moved = []
    for moment, (start, reading) in value['reads'].items():
        if run.values.get(start) is None or run.values.get(reading) is None:
            return replace(verdict, status='unmeasured', explanation=f'{verdict.explanation}; {start} not read')
        moved.append((moment, abs(float(run.values[reading]) - float(run.values[start]))))
    text = ', '.join(f'{moment} cast moved the caster {distance:.1f} yd' for moment, distance in moved)
    held = all(distance >= least for _, distance in moved)
    return replace(verdict, status=verdict.status if held else 'alert',
                   explanation=f'{verdict.explanation}; {text} (at least {least:g} required)')
