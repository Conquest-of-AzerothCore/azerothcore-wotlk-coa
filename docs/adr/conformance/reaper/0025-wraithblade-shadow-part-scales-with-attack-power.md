# 0025. Wraithblade's Shadow part scales with attack power

- Status: accepted (fix lane, mentor precedent M-r2-5..7 and M-r10-2, 2026-11-30)
- Date: 2026-11-30

## Context

Wraithblade `806823` (claim 348), rank 7 of the chain `805258` -> `806818`..`806824`: "Strike for $s3% Weapon Damage
plus ${$m2+0+$sp*0.625+$ap*0.18} Shadow damage". Every rank carries the same `$ap*0.18` term. Effects: [0]
NORMALIZED_WEAPON_DMG (fixed 0), [1] SCHOOL_DAMAGE 258..300 + 4.283 per level (266..308 at level 60), [2]
WEAPON_PERCENT_DAMAGE 150; school Shadow, melee damage class, `EffectBonusMultiplier` 0 on all effects.

The weapon part goes through `Spell::EffectWeaponDmg` and `Unit::MeleeDamageBonusDone`, which never read
`spell_bonus_data`. Effect[1] gets its attack power term only from `Unit::SpellDamageBonusDone`: the bonus row's
`ap_bonus` (looked up on the spell, then on its first rank), the Ascension flat coefficient aura and the
`SPELLMOD_AP_COEFFICIENT` modifiers. No row existed for any rank, no script is bound to the chain, and no family 36
aura modifies an attack power coefficient. Lot D data-348 (runs `20261130-163852` / `-163927`) read the Shadow base
at 287.4 against the tooltip's 358.5 at 394 attack power.

Live Ascension logs (coa-history "Wraithblade", 2026-08-10, one Reaper): in the same log, Soul Strike `500646`
(74% weapon damage + 157 Shadow, no attack power term) gives the weapon part. Log 103: Soul Strike 545 / 558 puts a
Wraithblade rank 6 hit without the term near 1036-1072; measured 1425, 1476, 1639. Log 104: Soul Strike up to 695
puts it at most near 1363; measured 1523, 1594, 1714. The excess of 340-470 is 0.18 x attack power 1,900-2,600, the
attack power that Bloodshatter and Soulrend of the same player imply. The estimate assumes equal multipliers on the
two Shadow strikes. The owner rule of 2026-11-30 puts live logs first.

## Options

- A `spell_bonus_data` row on the first rank `805258` with `ap_bonus` 0.18, the shape of Reaper ADR 0003 and 0022.
- No change and a text alignment: contradicted by the live hits.

## Decision

`rev_20261130_120_reaper_wraithblade_power.sql` adds `(805258, 0, 0, 0.18, 0)`. Ranks `806818`..`806824` inherit it
through `SpellMgr::GetSpellBonusData`. `direct_bonus` stays 0 (the `$sp*0.625` term is not part of this fix).

## Consequences

- Every Wraithblade hit gains 0.18 x attack power on its Shadow part, before the damage multipliers; the weapon part
  is unchanged.
- Catalog scenario `reaper-wraithblade-power-arms.json`, judged by `check_reaper_power_coefficients.py 806823`. The
  checker accepts a `weapon_ap_slope` term (1.5 x 3.3 / 14 for the two-handed polearm) scaled by the
  `melee_spell_damage_done` probe, because the weapon part shares the hit. Pair `20261130-165108` / `20261130-165239`
  (worldserver sha256 `7dbffebcd4f8`): base arm (attack power 394) mean 633.30 / 632.85, ap arm (5394) 3303.60 /
  3307.70, probe 1070 / 1970, slope 0.53406 / 0.53497 against 0.53342 (0.18 x 0.99914 + 0.35357). Without the row the
  slope would be 0.35357.
- Observation, not changed: the hits record resisted damage (base 1129 / 1333, ap 8257 / 9254 over 20 hits per arm)
  although the tooltip says "ignoring resistances".
