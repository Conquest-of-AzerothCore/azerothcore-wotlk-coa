# ADR 1663 — Effectiveness reads armor, haste and spell crit

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer mentor ruling M-5-9 / M-5-14 item 4 (lane T item T-4b, lot C gap 7); shared tool
  change under O-12
- **Extends:** ADR 0601 (`effectiveness_delta`), ADR 0671, 1160, 1275, 1300, 1343

## Context

- Spellstorm Mastery 705659 / 705660 (claims 179, 180): "Increases the effectiveness of your Aegis spells by $s1%."
  The entry `aegis_armor` reads Whirlwind Aegis armor 644 / 728 against 560 (lot C p25), but the clause has no
  `armor` promise word, so it audits as data. The `effectiveness_of` ledger route (ADR 0268) names one buff with one
  stated value; Whirlwind Aegis states two (armor and haste) and the clause says "Aegis spells".
- The mentor route: "effectiveness" promises the state read of a named spell's own effect under a learned contrast
  (armor, haste, spell power, spell crit, resistance). `effectiveness_delta` already does this for spell power,
  stats, dodge, parry, run speed, resistance, attack power and attack time.

## Considered options

1. A new promise word "effectiveness" on the plain `armor` metric: it would reach every finished-class `armor` read
   under an "effectiveness" clause, with no opt-in.
2. Add `armor`, `cast_speed_multiplier` and `spell_crit_chance` to the `effectiveness_delta` read metrics. Chosen:
   opt-in by kind, a new metric name (`effectiveness_<metric>`) that no existing verdict carries.

## Decision

- `kinds/effectiveness_delta.READ_METRICS` adds `armor`, `cast_speed_multiplier` and `spell_crit_chance`; the
  verdict names `effectiveness_armor` etc., state evidence promised by "effectiveness" (the module's own tables).

## Consequences

- Opt-in: only an `effectiveness_delta` entry with one of the new metrics changes; such an entry was refused before.
  Runemaster and Starcaller regenerate byte-identical; the finished-class audits on their records are unchanged.
- Stormbringer: entries `705659` / `705660 aegis_effectiveness` (two real Whirlwind Aegis casts, the talent learned
  between them, past the 1500 ms global cooldown): armor gain 84 / 168, ok in both runs; claims 179 and 180 move from
  data to behaviour.
- Test: `kinds/test_effectiveness_delta.py` (armor, haste and spell crit reads).
