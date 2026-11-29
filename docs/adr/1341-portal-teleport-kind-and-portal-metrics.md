# 1341. `portal_teleport` kind and portal metrics prove party-gated portal spells

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: Primalist (class 31) D-4 tool plan (`pr-e2c` `809935`, `809936`, and `pr-e4` `809937`, `809938`)

## Context

Primalist's four Dreamway portal spells (`809935` Dream Bough, `809936` Bough Shadow, `809937` Twilight Grove,
`809938` Seradane) cast a 10 s `TRANS_DOOR` spell (consuming reagent `17021` Wild Berries) to place a 60 s party-only
`GAMEOBJECT_TYPE_SPELLCASTER` gameobject (`376296..376299`) that teleports grouped allies to the destination zone
(`804741..804744`) while refusing players outside the group.

The regression scenario `apps/coa-gameplay-test/scenarios/primalist-dreamway-portal-teleports-party-11514.json`
already proves all required harness primitives exist in `CoAGameplayTest.cpp` (`group`, `add_item`,
`use_nearby_gameobject`, `nearby_gameobject_count`, `owned_gameobject_count`, `gameobject_remaining_ms`, `map_id`,
`position_x`, `position_y`). Conformance tooling lacked a reusable behaviour kind for portal creation + lifetime +
outsider refusal + grouped-ally destination teleport, and lacked `coverage.METRIC_EVIDENCE` rows for
`nearby_gameobject_count`, `map_id`, and `position_y`.

## Options

1. Extend `metric_delta` with multiple ad-hoc options for 3-player portal clicks and coordinate reads: rejected,
   because portal testing is a single chronological multi-actor workflow (pre-cast clean baseline -> cast & GO check ->
   outsider refusal -> grouped ally arrival -> optional despawn) that matches the `kinds/summon_ritual.py` pattern.
2. Add a dedicated reusable kind `kinds/portal_teleport.py` (`ORDER = 65`) with chronological milestone judging and
   module-local `METRIC_EVIDENCE` / `STATE_PROMISES` rows for `nearby_gameobject_count`, `map_id`, and `position_y`.
   Chosen.

## Decision

Add `apps/coa-gameplay-test/conformance/kinds/portal_teleport.py` (`ORDER = 65`,
[doc](../../apps/coa-gameplay-test/conformance/docs/kinds/portal_teleport.md)):

- Spawn `caster`, grouped `member`, and (when `party_only: true`, default) ungrouped `outsider` at `location`, verify
  clean pre-cast baselines (0 portal objects, all players including `caster` within `10 yd` of `location`), grant DBC
  reagents via `reagent_steps`, cast `spell`, and wait `cast_wait_ms` (default `cast_time_ms + 1000`).
- Verify `cast_failure == 0`, `nearby_gameobject_count == 1`, `owned_gameobject_count == 1`, and (when `duration_ms`
  is set or derived from DBC `SpellDuration`) `gameobject_remaining_ms` within
  `[duration_ms - duration_tolerance_ms, min(duration_ms, duration_ms - cast_margin_ms + 1000)]`. Enforce
  `duration_tolerance_ms * 10 < duration_ms`, `cast_margin_ms + 1000 <= duration_tolerance_ms`, and
  `duration_ms > click_window_ms` so `±10%` duration mutants always alert and short portals do not expire mid-test.
- When `party_only: true`, have `outsider` click `portal_entry` (`use_nearby_gameobject`, `owner: caster`) first and
  assert `outsider` stays on the start map within `10 yd` of `location`.
- Have grouped `member` click `portal_entry` and assert `member` arrives at `destination` `(map, x, y)` within
  `destination_tolerance_yd` (default `10 yd`) while `caster` stays on the start map within `10 yd` of `location`
  (catching same-map self-teleport regressions).
- When `check_expiry: true`, wait past `duration_ms + expiry_margin_ms` and assert both `owned_gameobject_count == 0`
  and `nearby_gameobject_count == 0`.
- Register `nearby_gameobject_count` (`event`), `map_id` (`state`, `STATE_PROMISES: r'teleport\w*|return\w*'`), and
  `position_y` (`state`, without `STATE_PROMISES`, parallel to `position_x` in `displacement.py`) on the kind module
  without overriding any existing row.

## Consequences

- Pure Python additive kind; zero C++ harness edits, zero edits to shared `behaviours.py` or `coverage.py`, and zero
  diff on finished-class snapshots.
- Reusable for Primalist Dreamway portals, Mage portals, and other party-gated or open teleport gameobjects.
- Unit tests in `kinds/test_portal_teleport.py` validate scenario generation, pass case, per-stage and `±10%` duration
  mutants (including `cast_margin_ms`-tightened upper bounds and same-map `caster` displacement), open-portal mode,
  coverage evidence rows, and invalid-spec refusals.
