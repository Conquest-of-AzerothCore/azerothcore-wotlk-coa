# 0021. Decimate damage reaches its 8 yard cone

- Status: superseded by the owner design of 2026-12-27 (Decimate replaces Soul Strike and strikes a full 8 yd circle);
  accepted before (owner ruling Q-r9-1 radius_8, 2026-11-30)
- Date: 2026-11-30

## Context

Decimate `500523` (claim 177, taught by Decimation `704193`): "Smash the ground infront of you, dealing $s2% Weapon
Damage plus ${$m1+0} Physical damage in an $a1 yd frontal cone to $i enemies." Spell.dbc (set 4e4ed9): `Effect[0]` 121
NORMALIZED_WEAPON_DMG with EffectRadiusIndex 14 (8 yd, `$a1`), `Effect[1]` 31 WEAPON_PERCENT_DAMAGE with
EffectRadiusIndex 0, both TargetA 54 `TARGET_UNIT_CONE_ENEMY_54`, MaxAffectedTargets 10.

`Spell::EffectWeaponDmg` computes the damage only at the last weapon effect of a spell, so Decimate deals its damage to
`Effect[1]`'s targets. With radius 0, `Spell::SelectImplicitConeTargets` searched the leeway 2.66 plus the target's
combat reach 1.275, about 3.935 yd. Lot C prove-43 read 3 of 12 dummies struck on the facing line (2.5, 3 and 3.5 yd)
and none at 4.5 yd inside the cone (fix note `flow/lot-c/fix-notes/500523-decimate-damage-reach.md`). The 8 yd
`Effect[0]` targets beyond that took no damage. Live logs hold no Decimate event (186 logs), so they cannot decide; the
DBC radius of `Effect[0]` and the tooltip both give 8 yd. Owner ruling Q-r9-1 (radius_8): the damage reaches 8 yd
through a Reaper contract that gives `Effect[1]` the radius of `Effect[0]`.

## Options

- Keep the 3.9 yd damage reach and align the text.
- Select `Effect[1]`'s targets from `Effect[0]`'s list in a spell script.
- Give `Effect[1]` the radius of `Effect[0]` in the Reaper spell contract, with no core change.

## Decision

`reaper_spell_contracts` (`AscensionReaperSpellContracts.cpp`) sets `Effect[1].RadiusEntry` to `Effect[0].RadiusEntry`
for `500523` when the DBC still has the shape above (121 then 31, both cone 54, `Effect[1]` without a radius).

## Consequences

- Decimate's damage reaches 8 yd plus the leeway 2.66 and the target's combat reach (11.935 yd from the caster for the
  dummy `36`), within the 54-degree cone (27-degree half angle).
- Both effects now have the same targets and radius, so `Spell::SelectEffectImplicitTargets` selects one target list
  for both: the 10-target cap picks the same enemies for the damage and the per-hit Runic Power and Soul Fragment
  resource contract.
- Regressions: `scenarios/reaper-decimate-cone-reach-8-yards.json` (replaced by
  `reaper-decimate-full-circle-8-yards.json`; struck at 3, 6.5 and 6 yd +-21 degrees; spared at
  6 yd +-33 degrees and at 13 yd) and `scenarios/reaper-decimate-ten-target-cap.json` (12 dummies from 3 to 9 yd: 10
  struck).
