# 1426. A metric_delta striker can melee the caster after its strikes

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 7 (claims 207/208, lot B gap G-13); shared tool change under O-12
- Extends: the `metric_delta` `strike` (ADRs 0530, 0654, 0771)

## Context

Spiritual Reflexes 705436: "dodging an attack unleashes Soul Harvest on the target" below 35% health. Lot B's design 2
counts Soul Harvest 573050 hits per dodged swing of a striker at the caster (`ratio_to_metric` with
`melee_attacks_taken` victim_state 2, increments). An aggressive striker (`reaction` 2) engaged the caster at spawn, so
the weapon set equip was refused (equip error 39, in combat) and both runs were void. A defensive or passive striker does
not melee after its own spell. The harness already has `creature_attack` (CoAGameplayTest.cpp:8578-8598: react state
aggressive, AttackStart on the victim), used by `target_attack_window`.

## Options

- Spawn the striker later: no fixture spawn step exists after the setup; a harness change.
- Hold the caster's health inside the procs `avoided` trigger: that trigger sets full health before every swing
  interval (proc-rates.md), a judgement change for every avoided entry.
- Opt-in `strike.attack_after`: a `creature_attack` of the striker at the caster after its strikes in each phase.

## Decision

`strike.attack_after: true` appends one `creature_attack` (striker at the caster) after the strike casts of each phase.
The strike sets the caster's health before the casts, as before, so the caster starts every phase at the stated
health. It needs a boolean, a strike at the caster (no `owned_entry`) and a reaction other than 2; `cost_gate` refuses
it. The scenario contract says so. No harness change, no judge change.

## Consequences

- Tests: `test_behaviours.py` (strike attack_after scenario and parse tests).
- Only entries that set it generate other steps; finished-class digests do not move.
- Soul Harvest heals the caster by its damage, so the entry's health pool must keep the caster below 35% through the
  phase (lot B design 2: 300000 of 1000000, regeneration off); the option does not re-set health between swings.
