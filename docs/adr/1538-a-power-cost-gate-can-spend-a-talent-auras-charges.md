# 1538. A power cost gate can spend a talent aura's charges

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04
- Extends: ADR 0211 (cost gate charges)

## Context

`cost_gate` `charges` (ADR 0211) chains casts after the `with` arm of a cooldown gate only. Guardian Heroism 705323
("your next 2 Pulverizes or Broad Sweeps within $707822d are free of cost") grants 707822
(`SPELLMOD_COST` -101%, `ProcCharges` 2). The power gates of Pulverize 800311 and Broad Sweep 504182 proved one free
cast; a server that made every cast free while 707822 lasts would have passed.

## Options

- A new kind counting free casts: duplicates the power gate's arms.
- `charges` on a power gate. Chosen.

## Decision

- A power `cost_gate` takes `charges` when it sets the talent aura before each arm (`talent_aura_each_arm`) and has
  no next, unset or duration arm, setup or after casts.
- The `with` arm's attempt is cast 1. Casts 2 to `charges + 1` follow, each after a global cooldown wait, with the
  gated spell's cooldown reset when it has one, at the arm's reduced power and without a fresh aura. Casts up to
  `charges` must go through; the talent aura is read absent after cast `charges` (`... cast_<charges> aura`); cast
  `charges + 1` must be refused 85 (SPELL_FAILED_NO_POWER).
- The cooldown chain of ADR 0211 is unchanged.

## Consequences

- Entries without `charges`, and cooldown gates with it, regenerate byte-identical.
- Guardian claim 211: both gates read casts 1 and 2 through, 707822 absent after cast 2 and cast 3 refused; a
  `charges: 3` mutant alerts on cast 3.
