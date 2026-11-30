# 0040. Falconstrike is ready after the fifth Quick Shot, not the fourth

- Status: accepted (mentor decision M-r39, claim 156, fix N156)
- Date: 2026-11-29

## Context

Falconstrike's talent `573060` reads "Every 5th Quick Shot within $573248d transforms into Falconstrike." and "Requires
a Ranger's Horn or 5 Quick Shots". A Quick Shot applies the counter `573248` (StackAmount 5, 15 000 ms) through
`ranger_falconstrike_casts::OnSpellCast` in `AscensionRangerFalconstrike.cpp`; the ready aura `573338` replaces Quick
Shot by Falconstrike.

The server readied Falconstrike after the fourth Quick Shot. `OnSpellCast` casts the counter, which adds its stack, and
then tested `GetStackAmount() + 1 >= CalcMaxAuraStacks`, so the fourth cast (stack 4, plus one) already reached 5. The
earlier proof of claim 154, a `counter_transform` entry with `transforms: "itself"`, read the replacement after 4 casts
and so measured this behaviour as the expected one. That reading was a mentor reading of the word "Every 5th Quick Shot
... transforms" with no live check.

Live evidence (Ascension combat logs, 186 deduplicated logs, 2026-05-16 to 08-31; method in appendix A of mentor
decision M-r39: the player's Quick Shot, Falconstrike and Horn casts and the auras `573248` and `573338`, in order). The
counter takes doses 1 to 4 on Quick Shots 1 to 4. The fifth Quick Shot is still cast as Quick Shot `572732`; it removes
the counter and applies `573338`, and the next press casts Falconstrike `806345`. Counted per player and log, 865 of 868
runs of Quick Shots before `573338` are exactly 5, and no Quick Shot falls between `573338` and the Falconstrike cast in
any of the 1 377 sequences read (logs 179, 184, 164, 64, 17 and 49; five players; logs 164 and 184 may record the same
session). A Horn applies `573338` directly.

## Options

- A. Ready the ability when the stack count, after this cast's dose, has reached the maximum: `GetStackAmount() >=
  CalcMaxAuraStacks`. The fifth Quick Shot readies it.
- B. Keep the test and raise the counter's StackAmount to 6 in SQL. Rejected: it changes shared spell data and the
  counter would show six doses where live shows at most four on the fourth cast.
- C. Keep the server and treat "5th" as the fifth cast that is itself replaced. Rejected: live readies Falconstrike
  after the fifth Quick Shot, not on it.

## Decision

Option A: the test in `AscensionRangerFalconstrike.cpp` becomes `uint32(counter->GetStackAmount()) >=
counter->GetSpellInfo()->CalcMaxAuraStacks(player)`. On the fifth Quick Shot the stack goes from 4 to 5, the ready aura
takes the counter's remaining duration, and the counter is removed, as live does. A Horn still readies Falconstrike at
once. No SQL and no shared engine file change.

## Consequences

- Four Quick Shots leave Quick Shot unreplaced; the fifth readies Falconstrike and the next cast is `806443` at level
  60.
- Regression scenario `ranger-falconstrike-ready-after-five-quick-shots`: four Quick Shots leave the counter at four
  doses, no ready aura and Quick Shot unreplaced; the fifth readies Falconstrike and consumes the counter; a
  Falconstrike cast restores Quick Shot; a Horn readies it at once.
- The mock harness `apps/coa-tests/ranger_falconstrike` casts five Quick Shots instead of four before it expects the
  ready aura.
- Class file entry `573060 counter_transform` is now a `metric_delta` entry (four setup Quick Shots read Quick Shot
  itself, the fifth reads `806443`). Claim 154 and claim 156 share its label.
- Accepted residual: the 3 of 868 live runs that are not exactly 5 (runs of 6 or 7 in log 179) are not modelled.

## References searched

- Combat logs (`coa-history`, mentor read in M-r39): the sequences above; the Horn path (`H r F`) reads the same ready
  aura.
- Related: [ADR 0036](0036-falconstrike-redirects-active-summons.md) (Falconstrike's redirect, same file).
