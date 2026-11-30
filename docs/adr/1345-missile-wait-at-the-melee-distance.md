# 1345. The value scenario waits for a missile at the melee distance when `missile_wait_at_melee_distance` is set

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-39 (tool extensions); Ranger c1 triage group K; extends ADR 0680

## Context

ADR 0680 added the `missile travel` wait only at a ranged distance; at the 3 yd melee distance
(`values.DUMMY_DISTANCE`) `missile_wait_ms` returns 0. The engine still delays a missile there:
`Spell::AddUnitTarget` sets `timeDelay = floor(max(dist, 5) / Speed x 1000)` for any `Speed > 0` and a target other
than the caster. Ranger Crippling Shot 804725 (Speed 55, RangeIndex 4, `Flags` 0, so 3 yd) read
`aura_present 0` in the cast tick and alerted on `aura_amount e2 #0` and `aura_duration_ms #1` (triage group K).

## Options

- Wait at every distance for every class: rejected, finished classes have hostile missiles at 3 yd and their
  scenarios would change.
- Move the dummy to a ranged distance: rejected, the range is not ranged-flagged, and the placement rule is ADR 0680's.
- Opt-in class-file boolean `missile_wait_at_melee_distance`. Chosen.

## Decision

- `values.missile_wait_ms(records, spell, distance, at_melee_distance=False)`: with `at_melee_distance` it returns
  `ceil(max(distance, 5) / Speed x 1000) + CAST_MARGIN_MS` at the melee distance too.
- `value_scenario` passes `values.missile_wait_at_melee_distance(class_file)`.
- `compare.elapsed_bound` already counts the wait in the duration and cooldown windows.

## Consequences

- Crippling Shot waits 591 ms. Run 20261127-163456 (WT feat/ranger-conformance-tool, one run, build of
  1c5cf3880b): `804725 aura_amount e2 #0` ok (-50), `aura_duration_ms #1` ok (4472, window 5000 - W),
  `effect_value e2 #0` ok, `cooldown_ms` ok. Ledger claims 382 and 383 (spell 804725) get measured labels.
- Finished classes regenerate byte-identical (no flag).
- Tests: `test_values.RangerToolFlagsTest` (the wait at 3 yd with and without the flag, the wait sits right after
  the cast and before every aura read, the scenario is otherwise unchanged).
- No new check or metric: no evidence row. Mutant: the pre-extension alerts of the baseline run 20261127-161254 (Ranger
  c0b, build 1c5cf3880b, Spell.dbc 4e4ed9ba): `804725 aura_amount e2 #0` read 0 against -50 and `aura_duration_ms #1`
  read 0 against 5000, the aura read in the cast tick before the missile landed.
