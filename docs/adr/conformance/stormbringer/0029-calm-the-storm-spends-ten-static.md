# 0029. Calm the Storm spends 10 Static

- Status: accepted
- Date: 2026-12-08
- Mentor decisions: M-7-3 (F-17), confirmed defect, no owner card; M-9 (accepted)

## Context

Calm the Storm 572303 says "Depletes 10 Static" and its DBC caster-aura gate is 706668 ("At Least 10 Static"). Every
other "Depletes N" spell of the class has a row in `ResourceCostRules` (`AscensionCustomResourceData.h`); 572303 had
none. Lot X measured Static 100 -> 100 with the enrage dispelled. Static is not in the live logs. The DBC has one rank.

## Options

- A script that removes 10 Static on cast: a second route beside the table every other spender uses.
- One `Fixed` row in the cost table.

## Decision

The row `{16, 572303, 572303, 803102, 10, ResourceConsumption::Fixed}` in `ResourceCostRules`, after the 707543 row.
Every consumer walks the array and matches the player's class, so the position does not matter and no other class
reaches it. `AscensionCustomResourceData.h` is a shared CoA file.

## Consequences

- Calm the Storm spends 10 Static and is refused with `SPELL_FAILED_NO_POWER` below 10 (the cost-row check).
- `SpendsStatic(572303)` is now true: Eye of the Tornado's refund waits for its spend, as for every spender. The
  Critical Circuit refund needs a damaging critical strike, which Calm the Storm cannot produce (its only DBC effect
  is `SPELL_EFFECT_DISPEL`). Charged Conduit keeps the Static, as for every spender.
- Scenario `stormbringer-calm-the-storm-depletes-static`: 100 -> 90 with the enrage removed; at Static 5 the cast is
  refused, Static stays 5 and the enrage stays. The class file's `572303 static_loss` proves the same. Commit
  `797050713d`.
