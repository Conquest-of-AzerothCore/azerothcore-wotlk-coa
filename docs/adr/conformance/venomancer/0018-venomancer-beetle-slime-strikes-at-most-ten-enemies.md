# 0018. Beetle Slime strikes at most ten enemies

- Status: accepted (mentor decision D-19, 2026-12-01; derived from D-18)
- Date: 2026-12-01

## Context

Beetle Slime 704347: "Deals 49 Nature Damage to up to $i enemies within $a1 yds every $t1 sec for $d." `$i` is
MaxAffectedTargets 10. Slimy 705998 and Slimy Stingers 706001 both cast it (`AscensionVenomancerEvents.cpp`, cases
705998 and 706001). The c5-B7 pair read 12 dummies struck by one pool (Slimy `slime_targets`), the c5-B8b pair 11 of
11 (Slimy Stingers `cap`).

Cause: `DynObjAura::FillTargetMap` applies no MaxAffectedTargets, the case of Miasma (ADR 0015, D-18). 704347 had no
`spell_script_names` row.

## Options

- Bind 704347 to the Miasma AuraScript of ADR 0015, which reads MaxAffectedTargets from the spell and holds no Miasma
  constant, and rename it `aura_ascension_venomancer_target_cap`. Chosen: one Venomancer check for both ground auras;
  each pool is its own aura, so the Slimy Stingers pool under each enemy struck is capped on its own.
- A second copy of the script for 704347. Rejected: duplicate class code.
- A helper shared with Primalist and Necromancer. Rejected: no cross-class links; they keep their own checks.

## Decision

- `aura_ascension_venomancer_miasma` is renamed `aura_ascension_venomancer_target_cap` (`AscensionVenomancerAuras.cpp`).
  ADR 0015 keeps its text; this ADR records the new name.
- `rev_20261201_29_venomancer_miasma_target_cap.sql` (pending, unpublished) binds the script to 570208 and 704347, and
  drops a 570208 row with the old name (standing SQL authorization O-3 for binding rows).

## Consequences

- Regressions: `704347 behaviour_metric_delta cap` (one Hivebreak pool among 11 dummies: 10 ticks summed) turns
  from alert to ok. The Slimy `fixed_count` entry read the cap held (10 of 12 extra dummies) but left the primary
  out, as Miasma did (ADR 0015), so it could not judge; it becomes `705998 behaviour_metric_delta slime_targets`
  (one Beetle Slime cast at the dummy among 11 dummies: 10 first ticks summed, 0 before the cast), ok in both runs.
- Reruns: every 704347 entry of Slimy and Slimy Stingers, and the Miasma cap entries of ADR 0015 (renamed script).
