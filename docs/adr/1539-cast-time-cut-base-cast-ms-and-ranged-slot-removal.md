# 1539. Cast time cut base_cast_ms and removal of ranged-slot preparation offset

- Status: accepted
- Date: 2026-12-05

## Context

ADR `1453` added `ranged_slot_cast: true` to `cast_applies_aura` (`RANGED_SLOT_CAST_MS = 500`) and `cast_time_cut.py` carried
`ranged_slot_cast_ms` because `SpellInfo::CalcCastTime` previously added `+500 ms` preparation to `SPELL_ATTR0_USES_RANGED_SLOT`
spells. After removing `+500 ms` ranged-slot preparation and restoring live cast times for 39 `patch-ZG.MPQ`-inflated spells in
`SpellInfoCorrections.cpp` (ADR `1538`), client `Spell.dbc` read by the conformance offline tools still holds `patch-ZG.MPQ`
cast times on disk while the live worldserver uses the restored shorter cast times and streams them over the wire.

## Decision

- Supersede `docs/adr/1453-cast-applies-aura-reads-after-a-ranged-slot-cast.md`: set `RANGED_SLOT_CAST_MS = 0` in
  `apps/coa-gameplay-test/conformance/behaviours.py`, remove `ranged_note`, and raise an explicit `ValueError` if an entry
  still passes the obsolete `ranged_slot_cast` option.
- Remove `ranged_slot_cast_ms` from `apps/coa-gameplay-test/conformance/kinds/cast_time_cut.py` and add an optional validated
  positive integer `base_cast_ms: int | None` so `cast_time_cut` entries whose server cast time is corrected in
  `SpellInfoCorrections.cpp` state their restored live cast time directly instead of reading the stale local DBC row.
- Add an optional validated positive integer `cast_time_ms: int` (`(0, 30000]`) to `value_reagents` in
  `apps/coa-gameplay-test/conformance/values.py` (`value_cast_time_ms`, documented in `docs/value-scenarios.md`, tested
  in `test_values.py`) to override the `cast time` wait in `value_scenario` when baseline passives (such as Auto Shot `75`
  `+33%` ranged haste) shorten a cast below its DBC base time (`Ranger` `524870, 570014, 806342`; `Starcaller` `563725`).
- Update conformance documentation (`behaviour-scenarios.md`, `kinds/cast_time_cut.md`, `value-scenarios.md`) and unit
  tests (`test_values.py`, `test_cast_applies_aura_ranged_slot.py`, `test_cast_applies_aura_target_auras.py`,
  `kinds/test_cast_time_cut.py`, `test_behaviours.py`).

## Consequences

- `cast_applies_aura`, `cast_time_cut`, and `value_scenario` validate and judge Starcaller (`680589, 804469, 803925, 504006, 563725`)
  and Witch Doctor/`Ranger` (`524870, 570014, 806342`) spells against actual unhasted/hasted server cast times (`1879`,
  `1503`, `1353`, `1278`, `2255 ms`) without touching `/srv/coa/server-data/dbc/`.
- Class JSON entries for affected spells specify exact live windows, `read_after_ms`, `base_cast_ms`, and
  `value_reagents.cast_time_ms` values.
