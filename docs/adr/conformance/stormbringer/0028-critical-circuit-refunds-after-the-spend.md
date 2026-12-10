# 0028. Critical Circuit refunds its Static after the spender's cost

- Status: accepted
- Date: 2026-12-08
- Mentor decision: M-5-2 (F-12), confirmed defect, no owner card

## Context

Critical Circuit 807314 says "Direct critical strikes with Static spenders now refund 10 Static", with no cap
condition. Lot L measured 50 with and without the passive from Static 100, and 40 against 30 from 80. The refund
804084 was cast in `OnSpellHitResult`; the Static cost is taken later, in `AscensionResourceService::OnSpellCast`,
after `handle_immediate`. At 100 the +10 was clipped by the aura's StackAmount 100 (DBC 803102), then 50 was taken.
The class already defers Eye of the Tornado's refund 804044 by 1 ms while the current spell spends Static (#13140).

## Options

- Take the cost before the hit: changes the shared resource service for every class.
- Defer the Critical Circuit refund by 1 ms, as the Eye of the Tornado refund already is.

## Decision

The second option (`AscensionStormbringerTalents.cpp`): the refund is cast through `CastOnSelfAfterSpend`, a 1 ms
event now shared by both refunds.

## Consequences

- A forced-critical spender from Static 100 ends at 60 (50 without the passive); from 80 it ends at 40 (30 without);
  a Shock control stays at 70. Scenario `stormbringer-fix-escalating-stack-procs-critical-circuit`. Commit
  `e3681238b4`.
