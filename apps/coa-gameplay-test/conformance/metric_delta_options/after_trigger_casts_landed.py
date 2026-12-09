from collections import Counter
from dataclasses import replace

NAME = 'after_trigger_casts_landed'
ORDER = 29
CASTS = 'after_trigger_casts'
METRIC = 'spell_go_count'


def parse(raw) -> bool:
    if raw is not True:
        raise ValueError(f'{NAME} is true or absent, not {raw!r}')
    return True


def counted_casts(spec) -> dict[tuple[int, bool], int]:
    casts = dict(spec.options).get(CASTS) or ()
    found = Counter((cast.spell, cast.pet) for cast in casts if not cast.charm)
    if (spec.trigger_spell, False) in found:
        found[(spec.trigger_spell, False)] += 1
    return dict(sorted(found.items()))


def label(spec, spell: int, pet: bool, moment: str) -> str:
    return f'{spec.spell} {NAME} {spell}{" pet" if pet else ""} {moment}'


def read(spec, spell: int, pet: bool, moment: str) -> dict:
    from profile import CASTER, measurement
    fields = {'spell': spell, **({'pet': True} if pet else {})}
    return measurement(label(spec, spell, pet, moment), CASTER, METRIC, **fields)


def check(spec, landed):
    if not landed:
        return
    casts = dict(spec.options).get(CASTS)
    if casts is None:
        raise ValueError(f'{spec.spell} {NAME} counts the casts of after_trigger_casts, which the entry lacks')
    if not counted_casts(spec):
        raise ValueError(f'{spec.spell} {NAME} counts the caster\'s and the pet\'s casts; charm casts are not counted')
    if spec.attack_swings or any(cast.in_pet_window for cast in casts):
        raise ValueError(f'{spec.spell} {NAME} marks the count before the trigger, which the attack swing flow and '
                         f'in_pet_window casts do not pass')
    shared = sorted({cast.spell for cast in casts} & set(spec.setup_casts))
    if shared:
        raise ValueError(f'{spec.spell} {NAME} cannot tell the after_trigger_casts of {shared} from the same setup '
                         f'casts')


def phase_steps(spec, landed: bool, after: bool) -> list[dict]:
    if not after:
        return []
    return [read(spec, spell, pet, 'at the trigger') for spell, pet in counted_casts(spec)]


def fixtures(class_file: dict, spec, landed: bool, scenario: dict):
    from behaviours import metric_delta_label
    steps = scenario['steps']
    after = next(index for index, step in enumerate(steps) if step.get('label') == metric_delta_label(spec, 'after'))
    reads = [read(spec, spell, pet, 'at the reading') for spell, pet in counted_casts(spec)]
    scenario['steps'] = steps[:after + 1] + reads + steps[after + 1:]
    named = ', '.join(f'{spell}{" by the pet" if pet else ""} ({count})'
                      for (spell, pet), count in counted_casts(spec).items())
    scenario['contract'] += (f' After trigger casts landed: in the after phase the SMSG_SPELL_GO packets of {named} '
                             f'are counted before the trigger and right after the after reading; fewer than the '
                             f'casts made (the trigger included when it is the same spell) means a refused or silent '
                             f'cast, so the reading is not the effect and the run is unmeasured.')


def model(spec, landed: bool) -> dict:
    return {NAME: [{'spell': spell, 'pet': pet, 'casts': count,
                    'mark': label(spec, spell, pet, 'at the trigger'),
                    'reading': label(spec, spell, pet, 'at the reading')}
                   for (spell, pet), count in counted_casts(spec).items()]}


def verdict(verdict, run, counts: list[dict]):
    if verdict.status == 'unmeasured':
        return verdict
    found, short = [], []
    for count in counts:
        mark, reading = run.values.get(count['mark']), run.values.get(count['reading'])
        name = f'{count["spell"]}{" by the pet" if count["pet"] else ""}'
        landed = None if mark is None or reading is None else reading - mark
        text = f'{name}: {"no reading" if landed is None else f"{landed:g}"} of {count["casts"]} casts'
        found.append(text)
        if landed is None or landed < count['casts']:
            short.append(text)
    if short:
        return replace(verdict, status='unmeasured',
                       explanation=f'{verdict.explanation}; after_trigger_casts sent fewer SMSG_SPELL_GO than casts '
                                   f'({"; ".join(short)}): a refused or silent cast, so the reading is not the effect')
    return replace(verdict, explanation=f'{verdict.explanation}; after_trigger_casts landed ({"; ".join(found)})')
