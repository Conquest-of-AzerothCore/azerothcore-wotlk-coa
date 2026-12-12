# 1474. A metric delta can start at a cited teleport site

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Venomancer (class 29) tool wave C-state, under the dispatch's shared tool rule (finished classes
  regenerate byte-identical, no key that closes, skips or silences a check)

## Context

Wasp Form 805141: "Shapeshift into Wasp Form, increasing movement speed by $805142s2% and allowing you to fly." The
spell carries `SPELL_ATTR4_ONLY_FLYING_AREAS`, so `SpellInfo::CheckLocation` refuses it outside a flyable area
(SpellInfo.cpp:1872-1884), and every conformance scenario starts on map 0 near Goldshire. The flight grant itself is
observable: `Unit::SetCanFly` sends `SMSG_MOVE_SET_CAN_FLY` to the player's own session (Unit.cpp:18363-18397) and the
harness already counts that opcode per actor (`server_packets`, CoAGameplayTest.cpp:1750-1774, an event metric). Only
the location is missing. The existing position options move the caster along x on the same map
(`relocate_before_trigger`, `after_trigger_casts` `relocate_dx`); the `teleport` steps of `cast_condition` and
`move_under_aura` belong to their own kinds.

## Options

- A new kind for flight forms: duplicates the metric_delta phases, reads and judge for one location step.
- Add a fixed Outland site to `cast_condition`: that kind judges a refusal code, not a granted state.
- A metric_delta option that teleports the caster once, right after the base steps, to coordinates the entry cites.

## Decision

The `metric_delta` option `teleport_site` (`{"map", "x", "y", "z", "o", "source"}`) inserts the harness `teleport`
step for the caster and a 2000 ms settle wait right after the base steps, before both phases, and extends a timed
scenario's timeout by that wait. `source` names where the coordinates come from (a `game_tele` row or a scenario that
already reads the point), never the entry's own reading. Only the caster moves. It adds no check, no metric and no
evidence row. Python only, opt-in, default off.

## Consequences

- Test: `TeleportSiteTests` (metric_delta_options/test_teleport_site.py).
- Only entries that set the option change; finished-class scenarios regenerate identical.
- Documented in `apps/coa-gameplay-test/conformance/docs/metric_delta_options/teleport_site.md`.
- Venomancer: `805141 behaviour_metric_delta fly` at Hellfire Peninsula (`game_tele` 475).
