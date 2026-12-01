# 0030. Lethargy also applies from Miasma

- Status: accepted (tooltip, no owner card; rootcause c12 Q3)
- Date: 2026-12-02

## Context

Miasma 570208, the cloud Serpent Lord 805104 makes Withering Venom create: "... causing ... Nature Damage to $i
enemies within it every $t1 sec$?s573307[ and applying Lethargy to them][]." The Lethargy passive 573307 (aura 42,
trigger 804979) says "Damage dealt by your Wilt now applies Lethargy". The Venomancer proc check passed only damage
from the Wilt chain 804982 (`AscensionVenomancerEvents.cpp`, shared with 503919), so Miasma ticks never applied
Lethargy. Live logs hold no Miasma event (coa-history spell 570208: 0 events in 186 logs).

## Options

- Accept damage from the Wilt chain or Miasma 570208 in the 573307 check. Chosen: the Miasma tooltip names the
  effect when 573307 is known.
- Leave the check on Wilt only. Rejected: the Miasma tooltip would promise an effect the server never delivers.

## Decision

The 573307 proc check accepts damage from 804982 or 570208; 503919 keeps its Wilt-only check. Proc still casts
804979 at the damaged enemy.

## Consequences

- Regression (spell 570208): `lethargy` (804979 from the caster on the dummy after one Miasma with 573307, 0 without).
- Gameplay change: with Serpent Lord and Lethargy, every enemy a Miasma tick strikes receives Lethargy.
