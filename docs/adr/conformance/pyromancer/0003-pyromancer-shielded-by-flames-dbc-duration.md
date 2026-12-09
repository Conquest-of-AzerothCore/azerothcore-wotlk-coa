# 0003. Pyromancer Shielded by Flames keeps its DBC 8 second duration

- Status: accepted
- Date: 2026-12-07
- Mentor rulings: M-1-2b (fix F-py-1, confirmed defect, G-37)

## Context

Shielded by Flames 704275 (Pyromancer claim 161): "Healing critical strikes now apply an absorption shield to allies
equal to `$s1`% of the healing done for `$704277d`." (Spell.dbc, `/srv/coa/server-data/dbc`, sha 4e4ed9ba). The
shield 704277 has DurationIndex 31: SpellDuration 31 is 8000 ms, MaxDuration 8000, no per-level growth.

`aura_ascension_pyromancer_event` (`AscensionPyromancerEvents.cpp`) accepts a critical outgoing heal for 704275 and
casts 704277 on the healed unit with `$s1`% of the effective heal. `ApplyContracts`
(`AscensionPyromancerContracts.cpp`) replaced 704277's duration entry with SpellDuration 1 (10000 ms). The C0
`spell_duration 704277` read measured 10000 against an expected 8000.

The override arrived with the class restoration commit e36bc50aad (2026-09-10, "Restore mechanics for five additional
classes"), whose message cites no live evidence, issue or owner ruling for 10 s; no issue mentions Shielded by Flames or
704277. Live logs agree with the DBC: three logs (2026-07-12 14.48.03, 2026-07-12 20.53.47, 2026-08-08 19.56.10), 256
applications removed without a refresh, 83 lasting 8.5 s and 63 lasting 8.0 s (rounded to 0.5 s), the others ending
earlier when absorbed, none above 8.5 s.

## Options

- Keep SpellDuration 1: the shield outlasts the tooltip, the DBC and live by 2 s.
- Remove the override: the shield uses DurationIndex 31 from Spell.dbc, as the tooltip's `$704277d` reads.

## Decision

`ApplyContracts` no longer sets a duration entry for 704277. No other field of the shield or of 704275 changes; the
amount, the critical-heal gate and the target stay as they were.

Regression: `scenarios/pyromancer-shielded-by-flames-duration.json`. A caster with 10000 spell critical strike rating
casts Kindle 803819 on a damaged, grouped ally (control: the heal is critical); the shield's remaining duration right
after it appears is 7000..8000 ms, it is still present about 7 s after the heal and gone about 9 s after. The former
10 s duration fails the first and the last assertion. Focused pair after the change: the heal critical, remaining
duration 7984 ms, present at about 7 s and gone at about 9 s in both runs.

## Consequences

- Claim 161 (`spell_duration 704277`) expects 8000; its generated read is rerun at the next class count.
- Only the Pyromancer's own contracts file changes; no other class casts 704277. The battleground catch-up keeps
  listing 704277 as an absorb (`AscensionBattlegroundCatchUp.cpp`), which does not depend on its duration.
