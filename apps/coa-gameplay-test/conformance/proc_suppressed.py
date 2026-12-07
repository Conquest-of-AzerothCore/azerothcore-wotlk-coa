from profile import CASTER, base_steps

KEY = 'suppressed_rolls'
SUPPRESSED_PERCENT = -100
RELEASED_ASSERT = 'SETUP: suppressed rolls released'


def suppressed_rolls(entry: dict) -> list[int]:
    raw = entry.get(KEY)
    if raw is None:
        return []
    if not isinstance(raw, list) or not raw \
            or any(isinstance(spell, bool) or not isinstance(spell, int) or spell <= 0 or spell == entry['aura']
                   for spell in raw) or len(set(raw)) != len(raw):
        raise ValueError(f'Proc {entry["aura"]} {KEY} lists, once each, the spells other than the proc aura whose own '
                         f'native roll stops, not {raw!r}')
    if entry['trigger']['action'] != 'cast' or entry.get('volley_icd') is not None:
        raise ValueError(f'Proc {entry["aura"]} {KEY} suppresses rolls around a cast trigger without a volley')
    return raw


def fixture_steps(entry: dict) -> list[dict]:
    from behaviours import FORCED_CHANCE_OP
    return [{'action': 'spell_mod_mutant', 'actor': CASTER, 'spell': spell, 'op': FORCED_CHANCE_OP,
             'percent': SUPPRESSED_PERCENT} for spell in suppressed_rolls(entry)]


def release_steps(entry: dict) -> list[dict]:
    from behaviours import FORCED_CHANCE_OWNER_AURA
    return [{'action': 'set_aura', 'actor': CASTER, 'spell': FORCED_CHANCE_OWNER_AURA, 'stacks': 0},
            {'action': 'assert', 'label': f'{entry["aura"]} {RELEASED_ASSERT}', 'actor': CASTER,
             'metric': 'spell_mod_mutants', 'equals': 0}]


def apply(class_file: dict, entry: dict, scenario: dict) -> None:
    rolls = suppressed_rolls(entry)
    if not rolls:
        return
    steps, settled = scenario['steps'], len(base_steps(class_file))
    scenario['steps'] = steps[:settled] + fixture_steps(entry) + steps[settled:] + release_steps(entry)
    scenario['contract'] += (f' The native roll of {", ".join(map(str, rolls))} is stopped for the whole scenario (a '
                             f'SPELLMOD_CHANCE_OF_SUCCESS {SUPPRESSED_PERCENT}% spell modifier mutant on each), so '
                             f'only the rolled aura {entry["aura"]} can produce the event; the mutants are removed at '
                             f'the end and read gone.')


def rule(entry: dict) -> str:
    rolls = suppressed_rolls(entry)
    if not rolls:
        return ''
    return (f'; the own roll of {", ".join(map(str, rolls))} is stopped ({KEY}: a {SUPPRESSED_PERCENT}% chance of '
            f'success modifier on each), so a count of the event is the rolled aura alone')
