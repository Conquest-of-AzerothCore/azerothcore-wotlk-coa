NAME = 'target_reaction'
ORDER = 31
REACTIONS = {1: 'defensive', 2: 'aggressive'}


def parse(raw) -> int:
    if type(raw) is not int or raw not in REACTIONS:
        raise ValueError(f'target_reaction is a ReactStates value, 1 (defensive) or 2 (aggressive), not {raw!r}')
    return raw


def fixtures(class_file: dict, spec, reaction: int, scenario: dict):
    from behaviours import TARGET
    dummy = next((creature for creature in scenario.get('creatures', []) if creature['id'] == TARGET), None)
    if dummy is None:
        raise ValueError(f'{spec.spell} target_reaction sets the dummy\'s react state, but its scenario has no dummy')
    dummy['reaction'] = reaction
    scenario['contract'] += (f' The dummy is {REACTIONS[reaction]} (react state {reaction}) instead of passive, so it '
                             f'can take a threat list and aggro on its own.')


def model(spec, reaction: int) -> dict:
    return {NAME: reaction}
