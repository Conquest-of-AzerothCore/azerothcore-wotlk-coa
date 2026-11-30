# 1405. A cost gate can start at a stated location

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 3 item 1 (lot B gap G-6, claims 376 and 88); shared tool change under O-12
- Extends: ADR 1395 (`cost_gate` `target_auras`)

## Context

Reaver 807419's Soul Shear arm (claim 376) and the Soul Shear purge `metric_delta` (claim 88) read 86
`SPELL_FAILED_NOTHING_TO_DISPEL` in every arm, even with `target_auras` on the dummy. `Spell::CheckCast`
(Spell.cpp:6331-6340) refuses an untriggered dispel at a non-friendly target with 86 when the caster or the target is
in a sanctuary, outside a duel, before it lists the dispellable auras. The class 30 / race 1 start lies in Northshire
Valley, AreaTable 9, flags 0x4840, which carry `AREA_FLAG_SANCTUARY` 0x800 in the server DBC set
(`/srv/coa/server-data/dbc`). `metric_delta` already takes a `location` module (Witch Hunter); `cost_gate` had none.

## Options

- A harness read of the caster's sanctuary flag first: it confirms the cause and still leaves the arms refused.
- Opt-in `location` on `cost_gate`, parsed and applied by the existing `metric_delta_options/location.py` module.

## Decision

`cost_gate` takes `location` (`{"map", "x", "y", "z", "o"[, "ignore_access"]}`, refused when malformed). The scenario's
`location` is set to it and the contract names the start; the steps, arms, readings, expected results and judge are
unchanged. The non-sanctuary start already used by the harness is `TAKEN_HIT_PVP_LOCATION` (behaviours.py), also the
`location` of Witch Hunter Purge Evil 572306's dispel entries (map 0, -9617.06, -288.949, 57.3053; Elwynn Forest,
AreaTable 12, flags 0x40, no sanctuary bit). Claim 88 is a `metric_delta` entry and takes the existing `location`
field.

## Consequences

- Tests (test_behaviours.py, `CostGateLocationTests`): the stated start and contract sentence, unchanged steps and
  expectations without it, malformed locations refused.
- Finished-class entries do not set the field; their generation and snapshot digests do not move.
- Not runtime-confirmed in this change: no exploratory run (the tool worktree has no build).
- Documented in `apps/coa-gameplay-test/conformance/docs/behaviour-scenarios.md` (cost-gate scenarios).
