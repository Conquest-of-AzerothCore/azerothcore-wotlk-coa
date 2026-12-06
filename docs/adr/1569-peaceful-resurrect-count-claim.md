# ADR 1569 — `peaceful_resurrect` counts the dead allies an area resurrection raises

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decision M-4-6 and designs-m4 (lane T2 item T2-f); shared tool change under O-12
- **Extends:** ADR 1022 (`peaceful_resurrect`)

## Context

- Tinker claim 360, Defibrillate 803631: "Brings up to $i dead allies within $a1 yds back to life with $s1 health".
  The amounts and the combat refusal are proven with one dead ally; "up to $i" (MaxAffectedTargets 5) and "within $a1
  yds" (EffectRadiusIndex 18, 15 yd; TargetA 22, TargetB 30) need several dead allies.
- `peaceful_resurrect` places one ally player; schema 1 allows eight players.

## Considered options

1. A new kind: it would repeat the dead-ally, response and alive steps of `peaceful_resurrect`.
2. `ally_heal_reach`: it reads heals, not resurrection responses.
3. A `count` claim in `peaceful_resurrect` with `dead_allies` and an optional `outside_yd`. Chosen.

## Decision

- `dead_allies` (2 to 6, above the spell's MaxAffectedTargets, which must be set) goes with the `count` claim;
  `outside_yd` (radius plus 3 yd to 20 yd) adds one ally relocated outside the radius. After the out-of-combat arm the
  allies die, one more out-of-combat cast runs, each answers and its `alive` is read. The claim is judged exactly: the
  allies at the caster alive sum to the cap and the outside ally is dead.

## Consequences

- Claim 360 gets a `count` entry (6 dead allies, one at 20 yd).
- Without the claim the steps, players, contract and model are unchanged; finished classes regenerate byte-identical.
- Tests: `kinds/test_peaceful_resurrect.py` `PeacefulResurrectCountTests`.
