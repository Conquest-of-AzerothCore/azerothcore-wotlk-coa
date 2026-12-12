NAME = 'select_ally'
ORDER = 51


def parse(raw) -> str:
    from metric_delta_options.ally_arm import ALLY_IDS
    if raw not in ALLY_IDS:
        raise ValueError(f'select_ally is the id of an ally fixture, one of {list(ALLY_IDS)}, not {raw!r}')
    return raw


def check(spec, ally):
    if ally is not None and spec.attack_swings:
        raise ValueError(f'{spec.spell} select_ally selects the ally before a trigger cast, not before swings')


def is_trigger_cast(spec, step: dict) -> bool:
    from profile import CASTER
    return step.get('action') == 'cast' and step.get('actor') == CASTER and step.get('spell') == spec.trigger_spell


def fixtures(class_file: dict, spec, ally: str, scenario: dict):
    from profile import CASTER
    if ally not in {player.get('id') for player in scenario['players']}:
        raise ValueError(f'{spec.spell} select_ally {ally!r} is not an ally player of the scenario')
    steps = []
    for step in scenario['steps']:
        if is_trigger_cast(spec, step):
            steps.append({'action': 'select', 'actor': CASTER, 'target': ally})
        steps.append(step)
    if len(steps) == len(scenario['steps']):
        raise ValueError(f'{spec.spell} select_ally finds no cast of {spec.trigger_spell}')
    scenario['steps'] = steps
    scenario['contract'] += (f' Right before each cast of {spec.trigger_spell} the caster selects {ally} (the harness '
                             f'select step, CMSG_SET_SELECTION), for a spell that reads the caster\'s selection.')


def model(spec, ally: str) -> dict:
    return {NAME: ally}
