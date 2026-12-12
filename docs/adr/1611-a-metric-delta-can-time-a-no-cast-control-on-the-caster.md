# ADR 1611 — A metric delta can time a no-cast control on the caster

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Runemaster mentor ruling M-16-3e (lane T item T-D1); shared tool change under O-12
- **Extends:** ADR 0870 (`phase_power_in_uncast_before`); sibling of `ally_arm` `control_wait`

## Context

- Claim 308, Runic Tattoos: Water 803785 "restoring $m1 mana every 5 seconds": the lot R read (power, tattoo cast in
  the after phase only, 10000 ms) held 40 mana of the caster's own regeneration, because the uncast before phase reads
  at once. The same control is needed for claim 85 (M-16-1h).
- `control_wait` existed only inside `ally_arm`, whose zero-ally form needs at least one extra arm.

## Considered options

1. `ally_arm` with zero allies and a filler arm: works, but adds an arm that is not part of the claim.
2. A top-level `metric_delta` option `control_wait: true` that waits the treatment's interval in the uncast before
   phase, refused with an `ally_arm`. Chosen (M-16-3e).

## Decision

- Option module `metric_delta_options/control_wait.py` (ORDER 60, after every phase fixture): the uncast before phase
  waits `wait_ms` before its reading. Refused unless `cast_in_before` is false, the gate timing is `between` and the
  entry has no `trigger_only_after`, `setup_only_after`, `setup_in_before`, swings, strike, target casts before, enemy
  casts in before, `caster_health`, after-phase-only acts or `ally_arm`. At generation the control and treatment
  intervals are compared, so another option's wait after the trigger is refused. The model carries `control_wait`.

## Consequences

- Lot pass 2 can read claim 308 (and the corrected claim 85 design) with a measured baseline.
- Finished classes: byte-identical; without the key nothing changes (`snapshots` check).
- Test: `metric_delta_options/test_control_wait.py`.

## Known limits (mentor M-17-3e, 2026-12-07)

- On a caster power metric, `control_wait` cannot cancel the caster's own regeneration when only the after phase
  casts: the uncast control regenerated more than the cast arm (lot D-1 pass 2: +80 mana over 10 s uncast against
  +41 in the cast arm); the five second rule is the likely cause (hypothesis, not checked). A treatment-only cast
  needs an equal mana-spending cast in the control, or the entry compares two arms that both cast (what claims 85
  and 308 do). No code was changed for this limit.
