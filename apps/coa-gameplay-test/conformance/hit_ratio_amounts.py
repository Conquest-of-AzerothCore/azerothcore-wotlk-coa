NAME = 'treatment_amounts'


def parse(raw) -> tuple[tuple[int, int, int], ...]:
    if raw is None:
        return ()
    if not isinstance(raw, list) or not raw or any(
            not isinstance(item, list) or len(item) != 3 or any(type(value) is not int for value in item)
            or item[0] < 1 or not 0 <= item[1] <= 2 for item in raw):
        raise ValueError(f'hit_ratio {NAME} is a list of [spell, effect 0..2, amount] whole numbers, not {raw!r}')
    return tuple(tuple(item) for item in raw)


def label(prefix: str, spell: int, effect: int, trial: int) -> str:
    return f'{prefix} treatment amount {spell} e{effect} {trial}'


def model(amounts, prefix: str, trials: int) -> dict:
    return {'reads': [[label(prefix, spell, effect, trial), amount] for trial in range(1, trials + 1)
                      for spell, effect, amount in amounts]}


def contract(amounts, caster: str) -> str:
    stated = ', '.join(f'{spell} effect {effect} = {amount}' for spell, effect, amount in amounts)
    return (f'; the {caster}\'s aura amounts {stated} are read before every treatment observed cast and must hold at '
            f'every trial, else the treatment cause was absent and the run is not judged')


def absent(runs, option: dict) -> str | None:
    for number, run in enumerate(runs, start=1):
        for read, amount in option['reads']:
            value = run.values.get(read)
            if value is None or value != amount:
                part = f' (part {number})' if len(runs) > 1 else ''
                return (f'the treatment cause was absent: "{read}"{part} reads '
                        f'{"nothing" if value is None else f"{value:g}"}, not the stated {amount}')
    return None


def held(option: dict, parts: int) -> str:
    return f'; the treatment aura amounts held at all {len(option["reads"]) * parts} reads'
