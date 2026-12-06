# 1550. A metric delta can swing at the dummy after the trigger

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

Reverberations 520650: "Casting Ram now causes your next 3 melee attacks to deal an additional
${$520651s1+$AP*0.1} Magic damage for $520651d." The claim was read only as the aura's charges (3) after Ram. A
behaviour entry counting Reverberations 520651 damage events after Ram read 0 twice (Guardian lot C): a cast does not
start auto attack, and a probe read `melee_damage_count` 0 over 9 s. `attack_swings` replaces the trigger cast with
swings, so it cannot follow a cast; `ally_arm` `ally_swings` swings with the ally, not the caster.

## Options

- Reuse `attack_swings` with a cast before the swings: it would change the shape of a mode every finished class uses.
- A new opt-in `metric_delta` option on the `after_trigger_steps` point that has the caster melee the dummy for a set
  time after the trigger of both phases, with a swing-count witness like `ally_swings`. Chosen.

## Decision

- `after_trigger_swings: {"ms": 100..30000, "min_swings": n, "delay_ms"?: n}`: in both phases, after the trigger cast
  (and `delay_ms`), the caster runs the harness `attack` at the dummy, waits `ms`, then `stop_attack`.
- The caster's `melee_attack_count` is read before and after the swings of each phase; a phase with fewer than
  `min_swings` swings, or an unread witness, voids the trial (`unmeasured`).
- Refused unless the trigger is cast at the dummy in both phases with the default gate timing, and with
  `attack_swings`. No harness change (`attack` and `stop_attack` exist).
- Opt-in: without the key the steps, contract and model are unchanged.

## Consequences

- Every finished class regenerates byte-identical.
- Guardian Reverberations 520650 `swing_charges`: Ram, then 11500 ms of swings (at least 4): 3 damage events of 520651
  with the passive, 0 without.
- Test: `metric_delta_options/test_after_trigger_swings.py`.
