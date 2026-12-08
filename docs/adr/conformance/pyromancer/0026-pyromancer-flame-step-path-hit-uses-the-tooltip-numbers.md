# 0026. Pyromancer Flame Step's path hit uses the tooltip's numbers

- Status: accepted
- Date: 2026-12-07
- Mentor approval: M-2g-4 (lot C1 fix note 801911, claim 289)

## Context

Flame Step 801911 reads "Dash `$801929a1` yds in the direction you're moving, dealing
`${$801929m2+$801929ppl2+$spfi*.4}` Fire Damage to enemies in your path". The numbers are those of 801929 effect 1:
in Spell.dbc (`/srv/coa/server-data/dbc`, sha 4e4ed9ba) BasePoints 10, DieSides 1, 2.52 per level, SpellLevel 1,
which gives 159.68 at level 60 (127 after the class aura's x0.8).

The dash code (`AscensionPyromancer.cpp`, `UpdateDash`) casts 803459 on each enemy in the path. 803459 effect 0 has
BasePoints 10, DieSides 1 and 1.8 per level (117.2 at level 60). Lot C1 measured 93 at 0 spell power and 413 at 1000,
against 127 and 447, twice. Both spells have SpellLevel 1, BaseLevel 1, MaxLevel 0 and the same 0.4 Fire spell power
row in `PyromancerCoefficients`. Live logs record the Flame Step damage under 801929 (987 hits by 24 players); their
amounts do not separate the two formulas under unknown spell power.

## Options

- Cast 801929 for the hit: its effect 0 is a charge to a destination and its effect 1 targets a cone, so the path
  hit would need both changed in the contract.
- Keep 803459 as the carrier and copy 801929 effect 1's points to 803459 effect 0 at contract load (no literal).

## Decision

The second option. `ApplyContracts` copies BasePoints, DieSides and RealPointsPerLevel of 801929 effect 1 to 803459
effect 0. The dash code and the hit's spell id are unchanged.

803459 effect 0 also targets a cone of enemies (`TARGET_UNIT_CONE_ENEMY_24`), while the dash code already picks each
enemy in the path and casts 803459 on it: an enemy further along the path took one hit from its own cast and one from
the cone of the nearer enemy's cast (the first run of the regression measured 2 hits on the far dummy). The contract
gives 803459 effect 0 `TARGET_UNIT_TARGET_ENEMY`, so each enemy in the path takes one hit per dash, as the text's
"enemies in your path" and the dash code's one-hit-per-target set intend.

Regression: `scenarios/pyromancer-flame-step-path-damage.json`, level 60, crits off. Two dummies 5 and 12 yd ahead
take one 803459 hit each per dash, 127 at 0 spell power (band 126 to 129; the old numbers give 93) and 447 after
QA Test +1000 SP 10030 (band 446 to 449; the old numbers give 413); a dummy 6 yd off the path takes none.
`scenarios/pyromancer-hasty-incantation-flame-step.json` (the radius of the three Flame Step ids) is unchanged.

## Consequences

- Claim 289 is judged against 127 + 0.4 x Fire spell power (x0.8); lot G1 re-proves `path_damage` and
  `path_damage_sp`.
- Observations, not changed: live logs the hit under id 801929, ours under 803459; no critical Flame Step hit in 987
  on live (ours not measured).
- No text change; no engine file and no other class.
