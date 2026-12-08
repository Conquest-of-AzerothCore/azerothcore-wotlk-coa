# ADR 1670 — A flat chance can read its event on a spare creature

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-C item 3 (T-7, mentor M-8-2); shared tool change under O-12
- **Extends:** ADR 1012 (`flat_chance_rate`)

## Context

- Lightning Rod 300609, claims 20 and 21: "Damage dealt by Forked Lightning now has a $h% chance to spread an active
  Volt on your target to each affected enemy. Chance increases based on Static level." The roll is made on each
  damaging hit of Forked Lightning; on success `SpreadVolt` copies the Volt of the hit target to one unit within the
  8 yd radius of Lightning Rod 300928 (`AscensionStormbringerTalents.cpp:175-205, 310-317`).
- `flat_chance_rate` already casts a real setup every cycle (`verify_aura`, `stop_aura`), reads per-cycle `aura`
  events and has an unlearned control, but reads an aura only on the dummy or the caster (`TARGETS`): the copy lands
  on a second enemy (lot L gap 4).

## Considered options

1. A proc entry with an aura-apply event on an extra dummy: the proc model reads cast, damage or energize events.
2. `spread_per_crit`: judges one copy per crit, not a chance.
3. An opt-in `spare` creature in `flat_chance_rate`, an `aura` event readable on it and its copy removed after each
   cycle. Chosen (mentor M-8-2).

## Decision

- `spare: {"gap_yd", "radius_yd", "source"}` adds one spare per stream, `gap_yd` from its dummy along -x (harness
  `dx`; a creature `distance` may not exceed 100 yd, the last stream's dummy stands at 100), and allows the event
  target `spare`. Each cycle ends with the event aura removed from the spare. The caster-to-spare distance is
  asserted; with streams, damage of the trigger spells on another stream's spare is asserted 0 and the spacing less
  the gap must exceed the declared reach plus both combat reaches.

## Consequences

- Absent key: unchanged. Runemaster, Starcaller, Knight of Xoroth, Witch Doctor and Guardian (the latter two hold
  most `flat_chance_rate` entries) regenerate byte-identical.
- Test: `kinds/test_flat_chance_rate.py` `FlatChanceSpareTests`. Doc: `docs/kinds/flat_chance_rate.md`.
- Lightning Rod `spread_rate_static0` (Thunder Ward held, Static 0): 15%, read 0.1499 and 0.1475;
  `spread_rate_static100` (Static 100): 90% (owner ruling Q-sb-7 A, base x (1 + 5% per Static)), read 0.9028 and
  0.8966; ok in both runs.
