# 0015. Barbarian weapon strikes add their flat damage after the weapon percent

- Status: accepted
- Date: 2026-12-07
- Owner ruling: Q-bb-10, answer A (2026-12-07); mentor decision M-9-2, fix note F-bb-15
- Related: ADR 0010 (DBC effect order kept unless a class decides otherwise), Starcaller conformance ADR 0019

## Context

Eight Barbarian families read "X% Weapon Damage plus Y" (Smash: "Smash an enemy with both weapons for `$s3`% Weapon
Damage, plus `${$m1+0}` with your main-hand."; Throw Weapon: "`$s2`% Ranged Weapon Damage plus `${$m1+0}` Physical
damage."). In Spell.dbc their flat effect (121 `NORMALIZED_WEAPON_DMG`) comes before the percent effect (31
`WEAPON_PERCENT_DAMAGE`), and `Spell::EffectWeaponDmg` walks the effects in index order: the flat is added to the
roll first and multiplied with it. Smash rank 9 therefore gave 1.65 x (W + 232) instead of 1.65 x W + 232, Throw
Weapon rank 8 1.25 x (W + 161) instead of 1.25 x W + 161 (lot R1: 684 and 657, 283 and 285 on the reference
character). Crush and Barbaric Whirl, written the same way, already have the percent first in their DBC order. Live
cannot separate the two readings (no weapon or attack power in the logs).

## Options

- A: follow the text: flat after the percent for the eight families.
- B: keep the server, align the eight texts to "X% of (weapon damage plus Y)".
- C: change nothing, list the difference in the class report.

## Decision

A, class code only. `AscensionBarbarian::ApplyContracts` sets `SpellInfo::AscensionFlatAfterWeaponPercent` (the engine
then applies the percent to the roll and adds the flat after it, `SpellEffects.cpp`) on every rank of the eight
families, selected by rank id from a scan of the family 18 records of Spell.dbc:

- Smash: `801755`, `501027`-`501035`, and its off-hand ranks `570724`, `578277`-`578285`;
- Throw Weapon: `804136`, `806876`-`806881`, `572614`;
- Brutal Swing: `500913`, `500996`-`501002`;
- Decapitate: `804414`, `806905`-`806908`, `573228`;
- Headhunter's Spear: `804137`, `503402`-`503407`, `504712`;
- Barbed Spear: `560881`, `560555`-`560559`;
- Impaling Spear: `500984`, `503088`-`503093`;
- Javelin Toss: `504217`.

Records of the same names without a weapon percent effect (Javelin Toss `706822`, Barbed Spear `560879`, `560976`,
Decapitate `807116`, `570238`, `503827`) are not listed. The same ranks join `weapon_percent_before_flat` in
`classes/barbarian.json`, so the tool's weapon hit model reads them in the same order. No SQL, no client text change.

## Consequences

- The eight families hit a little less on the reference character (Smash rank 9 about 541 instead of 687, Throw Weapon
  rank 8 about 258 instead of 297); the difference is fixed, so it shrinks against raid gear. Class talents that
  multiply the whole hit (Beheader, Giant Tosser, the Ancestral Strike speed term) are not affected.
- The off-hand ranks of Smash follow the main hand. The text puts the flat on the main hand only, while the off-hand
  ranks carry the same flat in Spell.dbc (halved for the off hand): that difference stays a class-report item, not part
  of this ruling.
- Lot R1's entries are the regression: `501034 weapon_base` 541.01 +- 30.65 and `weapon_ap` 8064.08 +- 38.17,
  `572614 damage_base` 257.99 +- 19.41 and `damage_ap` 5093.75 +- 24.25 (literal order, lot R1 model); `501034
  offhand_base` 182.46 +- 5.79. Rows 253 and 281 count with them. The hit means of the six other families change
  with the class file list.
