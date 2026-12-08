from dataclasses import replace

NAME = 'swing_caster_health_pct'
ORDER = 54
MOMENTS = ('before', 'after')
READ_METRIC = 'health_pct'
SWING_METRIC = 'melee_damage_count'
EDGES = ('start', 'end')
FLOAT_MARGIN = 1e-6


def parse(raw) -> int:
    if type(raw) is not int or not 0 < raw < 100:
        raise ValueError(f'swing_caster_health_pct is a whole health percent between 0 and 100, not {raw!r}')
    return raw


def check(spec, pct):
    if pct is None:
        return
    if not spec.attack_swings or not spec.disable_regeneration or spec.caster_health_pct is not None \
            or spec.caster_health is not None:
        raise ValueError(f'{spec.spell} swing_caster_health_pct sets the caster to {pct}% health before the swings of '
                         f'each attack_swings phase, with disable_regeneration and without caster_health_pct or '
                         f'caster_health')


def read_label(spec, moment: str) -> str:
    from behaviours import metric_delta_label
    return f'{metric_delta_label(spec, moment)} swing caster health_pct'


def swing_label(spec, moment: str, edge: str) -> str:
    from behaviours import metric_delta_label
    return f'{metric_delta_label(spec, moment)} swing caster hits {edge}'


def attack_phase_steps(spec, pct: int, after: bool) -> list[dict]:
    from profile import CASTER, measurement
    from values import fixture_health_step
    moment = MOMENTS[after]
    return [fixture_health_step(CASTER, pct), measurement(read_label(spec, moment), CASTER, READ_METRIC),
            measurement(swing_label(spec, moment, 'start'), CASTER, SWING_METRIC, hand=0)]


def fixtures(class_file: dict, spec, pct: int, scenario: dict):
    from behaviours import metric_delta_label
    from profile import CASTER, measurement
    ends = {metric_delta_label(spec, moment): measurement(swing_label(spec, moment, 'end'), CASTER, SWING_METRIC,
                                                          hand=0)
            for moment in MOMENTS}
    scenario['steps'] = [step for original in scenario['steps']
                         for step in ((ends[original['label']], original) if original.get('label') in ends
                                      else (original,))]
    scenario['contract'] += (f' Each attack phase first sets the caster to {pct}% health (regeneration off for the '
                             f'whole scenario) and reads its {READ_METRIC} back before it starts attacking; a read '
                             f'above {pct}% or a missing read voids the trial (unmeasured). The caster\'s landed '
                             f'main-hand hits ({SWING_METRIC}) are read before the attack and before the phase\'s '
                             f'reading; a phase without one voids the trial too.')


def model(spec, pct: int) -> dict:
    return {NAME: {'pct': pct, 'labels': {moment: read_label(spec, moment) for moment in MOMENTS},
                   'swings': {moment: [swing_label(spec, moment, edge) for edge in EDGES] for moment in MOMENTS}}}


def verdict(verdict, run, recorded: dict):
    reads = {moment: run.values.get(label) for moment, label in recorded['labels'].items()}
    missing = [recorded['labels'][moment] for moment, value in reads.items() if value is None]
    if missing:
        return replace(verdict, status='unmeasured',
                       explanation=f'{verdict.explanation}; swing_caster_health_pct: {missing[0]} was not read: the '
                                   f'trial is void')
    above = {moment: value for moment, value in reads.items() if value > recorded['pct'] + FLOAT_MARGIN}
    if above:
        text = ', '.join(f'{value:g}% in the {moment} phase' for moment, value in above.items())
        return replace(verdict, status='unmeasured',
                       explanation=f'{verdict.explanation}; swing_caster_health_pct: the caster read {text}, above '
                                   f'the {recorded["pct"]}% fixture: the trial is void')
    edges = {moment: [run.values.get(label) for label in labels] for moment, labels in recorded['swings'].items()}
    unread = [label for moment, labels in recorded['swings'].items()
              for label, value in zip(labels, edges[moment]) if value is None]
    if unread:
        return replace(verdict, status='unmeasured',
                       explanation=f'{verdict.explanation}; swing_caster_health_pct: {unread[0]} was not read: the '
                                   f'trial is void')
    landed = {moment: end - start for moment, (start, end) in edges.items()}
    idle = [moment for moment, count in landed.items() if count < 1]
    if idle:
        return replace(verdict, status='unmeasured',
                       explanation=f'{verdict.explanation}; swing_caster_health_pct: no main-hand hit landed in the '
                                   f'{" and ".join(idle)} phase: the trial is void')
    return replace(verdict, explanation=f'{verdict.explanation}; the caster read {reads["before"]:g}% and '
                                        f'{reads["after"]:g}% health before the swings and landed '
                                        f'{landed["before"]:g} and {landed["after"]:g} main-hand hits')
