# 0026. Mak'Gora challenges by the target's current health states

- Status: accepted
- Date: 2026-12-08
- Controller decision C-119, fix note F-bb-23 (no mentor round)

## Context

Mak'Gora `561360`: "Critical strikes on enemies above 80% or below 20% health now challenges them to a Mak'Gora ...
Only 1 enemy can be challenged at a time." Case `561360` of `aura_ascension_barbarian_event` gates the proc on the
target's live health (`HealthAbovePct(80) || HealthBelowPct(20)`) and casts `803908` (above 80%) or `801753`
(otherwise) on it. In `Spell.dbc` `801753` carries `TargetAuraState` 2 (`AURA_STATE_HEALTHLESS_20_PERCENT`) and
`803908` `TargetAuraState` 28 (`ASCENSION_TARGET_HEALTH_ABOVE_80_PERCENT`). `Unit::Update` refreshes both states once
per update of the unit (`Unit.cpp`, `ModifyAuraState` after `UpdateReactives`).

The class-end pair lost the challenge after a forced-crit Smash `501034` on a 15% dummy in some runs (rows 93 and 95,
`makgora_*` entries; 25 of 48 copies of a diagnostic scenario in one run). The fix note suspected the removal and
re-cast of the challenge on a second strike of the same Smash. A server log trace of the challenge cast (48 copies in
one run, diagnostic build) disproved it: every copy procs once (`Smash` `501034`, no earlier challenge, nothing
removed); the 6 copies without the aura got `SPELL_FAILED_TARGET_AURASTATE` (111) from the cast, the 42 others
`SPELL_CAST_OK`. The dummy's health is set to 15% just before the Smash, and when the map runs the player's update
before the dummy's, the dummy still holds the state of its previous health: the gate passes on live health and the
cast is refused on the stale state. In play the same refusal hits a critical strike that takes an enemy below 20%:
the gate reads the health after the hit, the state still says above 20%.

## Options

- A: in Barbarian class code, refresh both health states on a living target right before the challenge cast, from
  the same live health the gate reads.
- B: clear `TargetAuraState` on `801753` and `803908` at load, leaving the script gate as the only check.
- C: refresh health states in the engine when health changes (`Unit::SetHealth`): a shared engine file whose
  readers include every `TargetAuraState` spell.

## Decision

A. `RefreshChallengeHealthStates` sets `AURA_STATE_HEALTHLESS_20_PERCENT` and
`ASCENSION_TARGET_HEALTH_ABOVE_80_PERCENT` on the target from `HealthBelowPct(20)` and `HealthAbovePct(80)`, the
values the next `Unit::Update` would set, then the challenge is cast as before. The spell data stays untouched.

## Consequences

- Scenario `barbarian-makgora-challenge-after-health-change`: one critical Smash on a dummy set to 15% leaves `801753`
  and no `803908`, run as many copies in one run to load the map.
- A critical strike that brings an enemy from above to below 20% now challenges it, as the proc gate already decided;
  before, the stale state refused that cast.
- The `makgora_*` entries of `classes/barbarian.json` (rows 93 and 95) are unchanged.
