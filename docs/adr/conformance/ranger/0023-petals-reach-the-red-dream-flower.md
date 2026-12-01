# 0023. Petals reach the red Dream Flower

- Status: accepted (fix note F2, mentor decision M-r16-3)
- Date: 2026-11-28

## Context

Petalkeeper `520925` (server Spell.dbc): "Woodland Arrow now spawns a rare red Dream Flower at a random location near
you for $521222d. Critical strikes will apply a stack of Petals to red Dream Flowers. At 10 stacks, your next Ranger
Horn will cause the flower to burst, granting a buff to allies within 20 yards ...".

The Ranger script summons the flower `454240` and, since #6177, gives it `UNIT_FLAG_NON_ATTACKABLE |
UNIT_FLAG_NOT_SELECTABLE` so that players cannot click or kill it (`AscensionRangerPetalkeeper.cpp`, `IsSummonedBy`).
On a critical hit the script casts Petals `521220` from the player at the flower. Petals targets
`TARGET_UNIT_TARGET_ALLY` on both effects with AttributesEx6 0, and `_IsValidAssistTarget` refuses a
`NOT_SELECTABLE` target without `SPELL_ATTR6_CAN_TARGET_UNTARGETABLE` and a `NON_ATTACKABLE` target without
`SPELL_ATTR6_CAN_ASSIST_IMMUNE_PC` (`Unit.cpp:12282-12291`). Measured (t11a prove-03, runs `20261127-222407` and
`20261127-222516`): every Petals cast was refused (code 27, 4/4 and 11/11), the flower kept scale 1.0 and never
burst.

## Options

- Remove the flower's flags: reverts the #6177 fix. Rejected.
- Make the flower cast Petals on itself: `CheckExplicitTarget` still tests the original caster. Rejected.
- Give Petals the two SPELL_ATTR6 bits.

## Decision

`ranger_petalkeeper_contracts` (`AscensionRangerPetalkeeper.cpp`) adds `SPELL_ATTR6_CAN_TARGET_UNTARGETABLE |
SPELL_ATTR6_CAN_ASSIST_IMMUNE_PC` to `521220` only, while the record holds family 27, AttributesEx6 0 and TargetA 21
on effects 0 and 1; any other shape logs an error. The flowers keep their flags. No engine file, no SQL, no client
text.

## Consequences

- Critical hits stack Petals on the Ranger's red flowers (+10% scale per stack), so the Horn burst can happen.
- The flowers stay unclickable and unkillable for players. The green flowers cast only on themselves and are not
  affected.
- Regression `apps/coa-gameplay-test/scenarios/ranger-petalkeeper-petals-reach-red-flower.json`. Run
  `20261127-232300`: a critical Woodland Arrow puts the Ranger's Petals on its flower (1) at scale 1.1, a critical
  Quick Shot raises it to 1.2. Control: a non-critical Woodland Arrow (dummy under Blessed Resilience `33143`) leaves
  no Petals (0) and scale 1.0.

## References searched

coa-history: 0 events for Petals, `521220`, `521222`, Red Dream and `521451` in 186 logs, with positive controls
(Woodland Arrow `806448` 1,469 casts, Dream Flower `561005` 8,820 summons): no recorded player took Petalkeeper.
Nothing found elsewhere.
