# ADR 1448 — Cooldown trials may stop the auto attack

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- Astral Blessing 801145 (Starcaller): "Damaging critical strikes now reduce the cooldown of Warden's Blade by 1 sec."
  The server reduces Warden's Blade 805508 by 1000 ms on every damaging critical strike
  (`AscensionStarcallerEvents.cpp`, case 801145), as 680778 Effect[0] states (BasePoints -1001 + 1).
- A `cooldown_delta` trigger with `force_crit` sets the player's crit rating, so the auto attack that a melee cast
  starts also crits. Lot C read -2000 ms per trial: the trigger crit and one auto-swing crit. The server is right to
  reduce on an auto-swing crit (mentor ruling M4-3); the trial has to keep the auto attack out of its window.
- The harness already has the `stop_attack` action (`CMSG_ATTACKSTOP`), used by procs, stack and expiry scenarios.
- Rejected: forcing crit on one spell only (no harness support); forcing only spell crit (auto swings keep a base
  melee crit chance, a coin flip).

## Decision

- A `kind: "cooldown_delta"` entry with a `cast` trigger takes an opt-in boolean `stop_attack`. `cooldown_trial_steps`
  then adds `stop_attack` right after the observed cast (before the "before" read) and right after the trigger cast
  (before the "after" read), in the baseline and measured phases. The rule names it.
- Waits, plan, labels, model and timeout are unchanged. A non-boolean value or a non-cast trigger is refused.

## Consequences

- No harness change. Entries without the key generate unchanged; the source stage regenerates the finished classes
  against their digests.
- The expected delta stays 1000 ms per trigger crit for 801145. Whether a swing can land between the cast and the
  stop step is a runtime question the entry's pair answers.
- Tests: `test_cooldown_trial_stop_attack.CooldownTrialStopAttackTests` (registered in `test_behaviours.py`).
