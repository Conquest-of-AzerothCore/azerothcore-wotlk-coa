# 1433. A value scenario can wait for a ground aura to settle

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1 (claims 195/196, mentor M-r13-3, G-39 mentor-approved); shared tool change under O-12
- Extends: ADR 1335 (`value_reagents` `destination_unit` `dummy` for a persistent area aura)

## Context

Harvesting Grounds 705413 has `Effect[0]` 27 `SPELL_EFFECT_PERSISTENT_AREA_AURA` (aura 192, `TARGET_DEST_DYNOBJ_ENEMY`
28), `Speed` 0 and no cast time (server DBC set). Its value scenario read `aura_amount e0 #1` and `aura_duration_ms #0`
as 0 against -20 and 15000 in c0 and in the pair: the reads follow the cast within one step (75 ms), before the
dynamic object's aura reaches a target. The aura fills its target map on its first update in a later map update
(`m_updateTargetMapInterval` starts at 0, `SpellAuras.cpp:364`, `Aura::UpdateOwner` `:746`) and refreshes it every
`UPDATE_TARGET_MAP_INTERVAL` 500 ms (`:46`, `:545`).
ADR 1335 routes a ground aura's reads to the dummy and waits for a missile, but `values.missile_wait_ms` returns 0
for `Speed` 0, so nothing waits. The behaviour entries (ground_duration, slow, melee_haste, ranged_haste) already read
the aura on the dummy after a wait.

## Options

- A fixed wait for every persistent area aura: moves every finished class's value scenario that casts one.
- An opt-in `settle_ms` on the rank's `value_reagents` entry, default 0, accepted only where no missile wait exists.

## Decision

`value_reagents` entries take `settle_ms`, a whole number of ms in [0, 5000] (default 0: no step). A non-zero value adds
`{"action": "wait", "label": "area aura settle", "ms": settle_ms}` right after the cast, cast time and missile waits,
before the `cast_failure` read and every aura read. It is refused on a rank without effect 27, on one with `Speed` > 0
(missile travel already covers it) and when no cast is generated. The harness needs no change: `destination_unit` and
`wait` already exist, and a `wait` step records `elapsed_ms`, which `compare.elapsed_bound` adds to the
`aura_duration_ms` window. Expectations and judges are unchanged.

## Consequences

- Entries without the key, or with 0, generate byte-identical scenarios; finished-class digests do not move.
- Tests: `test_values.py` `AreaAuraSettleTest` (bounds, opt-in identity, step position, refusals).
- Entry shape for Reaper (`classes/reaper.json` `value_reagents`):
  `{"spell": 705413, "destination_unit": "dummy", "settle_ms": 1000}` (the first update plus two 500 ms refreshes).
