# 0023. Toxic Expulsion strikes five enemies in all

- Status: accepted (mentor decision D-22, 2026-12-01; the D-18 derivation applied to a spell)
- Date: 2026-12-01

## Context

Toxic Expulsion 705959: "... dealing ${$803202m1} Nature damage to $803202i enemies within $803202a1 yds."
`$803202i` is MaxAffectedTargets 5. 803202 Effect[0] SPELL_EFFECT_SCHOOL_DAMAGE strikes TARGET_UNIT_TARGET_ENEMY
(TargetA) and TARGET_UNIT_DEST_AREA_ENEMY (TargetB, 5 yd) around it; Effect[1] is zeroed by the contract
(`AscensionVenomancerContracts.cpp:246-250`). Venomancer ADR 0017 casts it at the target unit.

Cause (rootcause c8 item 1): `Spell::SelectImplicitAreaTargets` gathers the area list, which holds the explicit target,
runs the script hook, then keeps MaxAffectedTargets random units (`RandomResize`); `AddUnitTarget` merges a unit
already struck by TargetA. A cast struck 5 enemies when the random cap kept the target, 6 when it left it out (c5-B7:
5 and 4 extras between runs).

## Options

- Exclude the explicit target in the engine before the cap. Rejected: 231 Spell.dbc records combine TargetA 6 with
  TargetB 16 and a cap; a shared engine change moves every class (guide 5, G-31).
- `SPELLVALUE_MAX_TARGETS` 4 on the cast. Rejected: the union stays (4 or 5).
- A Venomancer SpellScript hook on 803202 that takes the target out of the area list and caps the rest at
  MaxAffectedTargets - 1 plus the caster's SPELL_AURA_MOD_MAX_AFFECTED_TARGETS term, the term the engine adds. Chosen:
  the pattern of Templar ADR 0294, written as Venomancer code (no cross-class link).

## Decision

- `spell_ascension_venomancer_target_cap` (`AscensionVenomancerAbilities.cpp`), `OnObjectAreaTargetSelect` on
  EFFECT_0 / TARGET_UNIT_DEST_AREA_ENEMY. The engine's later cap to 5 is then a no-op: the target plus 4 others,
  exactly 5 whenever 5 or more enemies stand in range; below the cap nothing changes.
- No family-35 SPELLMOD_MAX_TARGETS or SPELL_AURA_MOD_MAX_AFFECTED_TARGETS modifier reaches 803202 (Spell.dbc scan:
  Fang Venom: Lifeblood 630882, Good Venom 680797, Lifemender 706477 and Prophetic Speaker 706956 carry non-empty class
  masks, and 803202's SpellFamilyFlags are 0), so the hook's base cap matches the engine's.
- `rev_20261201_31_venomancer_toxic_expulsion_target_cap.sql` binds it to 803202 in `spell_script_names` (standing SQL
  authorization O-3 for binding rows).

## Consequences

- Regression: `705959 slime_cap behaviour_fixed_count` (ten dummies within 2.5 yd of the primary, ten casts of
  803202 at it: every cast strikes the primary and exactly 4 others) and its control `705959 slime_cap_control
  behaviour_fixed_count` (three dummies: every cast strikes all three, the far dummy none). With the old union ten
  casts read 4 extras only with probability (5/10)^10, about 0.1%.
- Reruns: every 705959 entry (slime_damage, slime_edge, consumes_expiry).
- Gameplay change: the slime strikes 5 enemies in all, never 6.
