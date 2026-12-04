# 1551. A power cost gate can force its setup cast to crit

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

Valiant Knight 582937: "Melee ability critical strikes now cause your next Pulverize within $583027d to be free of
cost". The claim was read only as Valiant Knight 583027's duration after a forced-critical Ram. A `cost_gate` power gate
opened by a setup cast is the behaviour shape (refused at 0 Energy without the passive, through with it, through and
refused around the stated end), but `cost_gate` accepted `force_crit` only on a cooldown gate cut by `after_casts`
(ADR 1483), so the Ram could not be made to crit (Guardian lot B, claim 146).

## Options

- Set the crit rating with `cast_auras` or a mutant: indirect, and the crit would still be random without the rating.
- Accept `force_crit` on a power gate opened by `setup_casts`. Chosen; the player fixture gets the same rating.

## Decision

- `cost_gate` `force_crit` is also accepted on a power gate with `setup_casts`, without `after_casts`, `next_arm`,
  `unset_arm` or `charges`: the gated cast also crits, and a crit of it could grant the reduction again, so an arm
  that relies on the reduction being spent is refused.
- The contract says every setup cast strikes critically. The steps and the judge are unchanged.
- Opt-in: an entry without `force_crit` is unchanged, and the cooldown-gate contract text is unchanged.

## Consequences

- Every finished class regenerates byte-identical.
- Guardian Valiant Knight 582937 `crit_free`: arms without, with, held and expired around 583027's 6000 ms.
- Test: `test_cost_gate_power_force_crit.py`.
