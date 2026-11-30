# 0016. Rylak's Bite and Bring Me Their Bones follow the spellbook base

- Status: accepted (provisional number, numbered at merge; owner decisions OD-06 option A and OD-08 option A, owner
  ruling O-37, 2026-11-29)
- Date: 2026-11-29

## Context

Owner ruling O-37 (2026-11-23): when a tooltip borrows `$m` without a per-level term, the server follows the displayed
value.

Rylak's Bite (ranks 706342, 707910, 706490-706494): "dealing `$s2%` Weapon Damage plus `${$m1+0}`." At level 60 the
spellbook shows "120% Weapon Damage plus 138". `Spell.dbc` 706494 (BaseLevel 58, MaxLevel 66) has `Effect[0]`
`SPELL_EFFECT_NORMALIZED_WEAPON_DMG` `BasePoints` 137 + 1 = 138 with `RealPointsPerLevel` 5.0 and `Effect[1]`
`SPELL_EFFECT_WEAPON_PERCENT_DAMAGE` 119 + 1 = 120%; the six lower ranks have no per-level term. The server added
`(60 - 58) * 5` = 10 (148) and `Spell::EffectWeaponDmg` multiplied the flat bonus by the 120%: `1.20 * (W + 148)`.
Conformance `706494 flat_bonus_base` measured 1257 / 1287 against `[1072, 1217]`. Live (40 clean pairs against
Wildclaw, fix-triage section 1C) disfavours `1.20 * (W + 148)` (z = -2.24) and agrees with `1.20 * W + 138`.

Bring Me Their Bones 806552: "your pet consumes this buff to deal `310 + 50% Attack Power` damage", from
`${$806553m1+$AP*0.5}` without `$806553ppl1`. Burst 806553 (BaseLevel 24) has `Effect[0]` `BasePoints` 309 + 1 = 310
with `RealPointsPerLevel` 7.25, so the server added `(60 - 24) * 7.25` = 261. Conformance `806552 burst_damage_base`
measured 711 against `[414, 422]` and `burst_damage_ap` 11931 against `[11628, 11648]`.

## Options

- OD-06 A / OD-08 A: follow the spellbook (flat bonus after the weapon percent, base 138; burst base 310). Chosen.
- OD-06 B: flat bonus after the weapon percent with base 148 and a client text change. Rejected by the owner.
- OD-06 C / OD-08 B: keep the server values. Rejected by the owner.

## Decision

- `primalist_rylaks_bite_metadata` (`AscensionPrimalistRylaksBite.cpp`) sets `AscensionFlatAfterWeaponPercent` on the
  seven Rylak's Bite ranks (read by `Spell::EffectWeaponDmg`, as in ADR 0010 for Argent Blade) and sets
  `Effect[0].RealPointsPerLevel` to 0 on 706494.
- `primalist_bones_metadata` (`AscensionPrimalistBones.cpp`) sets `Effect[0].RealPointsPerLevel` to 0 on 806553 under
  its existing layout guard.

No shared file, DBC, SQL or client text change.

## Consequences

- Rylak's Bite deals 120% weapon damage plus the rank's flat bonus (138 at rank 7); Bring Me Their Bones bursts for
  310 + 50% attack power at every level.
- Regressions: `706494 flat_bonus_base`, `706494 weapon_damage_ap`, `806552 burst_damage_base`, `806552 burst_damage_ap`
  (prove archive `fix-wave/P3/prove-final`). Whether a generated hit check of 706494 needs
  `weapon_percent_before_flat` in the class file is left to the ledger packet.
