# 0004. Ranger dagger bonus with a dagger in either hand: Assault and Flank

- Status: accepted for Assault; Flank's script is built but waits for its `spell_script_names` binding (owner
  question Q-r2-1). Mentor decisions M-r2-6, M-r2-7, M-r2-8; owner ruling Q-r1-3.
- Date: 2026-11-27

## Context

- Assault `803108` (rank `503103` measured): "$s3% Weapon Damage (${$m3*1.75}% with a dagger equipped)".
  `spell_ascension_ranger_assault` raised Effect[2] to 175% only for a dagger in the main hand
  (`GetWeaponForAttack(BASE_ATTACK, true)`).
- Flank `804940` (rank `582530` measured): "$s2% Weapon Damage (${$m2*2}% if a dagger is equipped)". No script binds
  Flank. The only Spell.dbc record that encodes the rule, `582754` "Flank Dagger Damage Setter" (aura 108
  `SPELLMOD_EFFECT2` +100% on Flank's word1 `0x20000`, dagger item mask), is not passive (11 s duration), has no
  incoming reference in DBC, C++ or SQL, and is never granted.
- Owner ruling Q-r1-3: "with a dagger equipped" counts a dagger in either hand.
- Counted pair `20261127-163802` / `20261127-163841` (rev `1c5cf3880b1b`, binary sha256 `d02bb3dc3b403da6`, level 60,
  Daggers set, Polearm set, Mixed set of sword `886` main hand and dagger `2534` off hand; fixture Elude `801345` by
  harness `set_aura` before Flank). Model hit = k x (S + W x f) for Assault and k x (W + F) x f for Flank:
  - Flank Daggers/Polearm factor ratio 0.981 [0.941, 1.022] against 2.0: the dagger bonus is absent.
  - Assault Daggers/Polearm 1.736 [1.650, 1.822] against 1.75 (positive control); Assault Mixed factor 1.191
    [1.143, 1.239] against 1.75: the off-hand dagger does not count.

## Options

- Flank A: grant `582754` as a passive. It needs Ranger C++ that rewrites its SpellInfo (passive, permanent) and
  manages learning, specializations, login and equipment; the engine re-applies item-gated auras on equipment changes
  only for passives, and the data shows no grant path.
- Flank B: a Flank SpellScript mirroring Assault, doubling Effect[1] at launch when a dagger is in either hand.
- Assault: keep the main-hand check (contradicts Q-r1-3) or check both hands.

## Decision

`AscensionRangerAssault.cpp` holds one helper, `HasDaggerInEitherHand` (main hand or off hand,
`GetWeaponForAttack(..., true)`, subclass dagger), used by both scripts:

- `spell_ascension_ranger_assault` sets Effect[2] to (base points + 1) x 7/4 at `OnEffectLaunch` when a dagger is in
  either hand. The scaled effect stays the spell's own main-hand weapon damage (M-r2-7).
- `spell_ascension_ranger_flank` (option B, M-r2-6) sets Effect[1] to (base points + 1) x 2 at `OnEffectLaunch` on
  `SPELL_EFFECT_WEAPON_PERCENT_DAMAGE` when a dagger is in either hand. `Validate` accepts `804940`, `805082`-`805088`
  and `582530` (`582531` is above level 60, M-r1-9). `582754` stays ungranted, so Flank keeps one channel.

Flank's binding is a `spell_script_names` row per accepted id, outside the coefficient scope of Q-r1-1. Until the owner
answers Q-r2-1 the script is registered but bound to no spell, and the worldserver logs "Script named
'spell_ascension_ranger_flank' is not assigned in the database." at startup.

## Consequences

- Assault deals 175% weapon damage with a dagger in either hand. Regression
  `scenarios/ranger-assault-dagger-either-hand.json`, judged by `check_ranger_dagger_factor.py assault` (M-r2-8):
  Daggers, Polearm (control), Mixed and Sword + Sword (sword `886` in both hands, control). The Polearm and Sword +
  Sword factors sit in the band around 1.0, the Daggers/Polearm factor ratio and the Mixed/Sword + Sword factor ratio
  in the band around 1.75 with the interval excluding 1.0.
- The sword `886` carries PvE Power +48 (equip spell `101648`), and the dagger `2534`, the polearm `15811` and the bow
  `3027` carry none. PvE Power raises damage against creatures by 5 basis points per point
  (`AscensionPvePowerPolicy.h`, `PvePower::Damage` through `UnitScript::ModifySpellDamageTaken`, which
  `Unit::CalculateSpellDamageTaken` runs), so +2.4% with one sword (Mixed) and +4.8% with two (Sword + Sword). The
  unscripted melee probe misses it: with it, Sword + Sword read factor 1.43 and Mixed 1.19 before the fix, an
  off-hand effect that was the PvE Power of the second sword (M-r4-3). The checker's k therefore uses
  `melee_spell_damage_done_scripted`, which runs that hook, and W is read as the main hand's (minimum + maximum) / 2;
  both hands' minimum and maximum are read in every arm.
- Assault's Effect[0] is `SPELL_EFFECT_SCHOOL_DAMAGE`: its damage S = Effect[0] mean 179 (BasePoints 169, level term
  2, roll mean 8) + attack power x 1 (`spell_bonus_data` 803108) adds to the weapon part and is not scaled by Effect[2].
  The Mixed/Sword + Sword hit ratio is therefore (S + 1.75 W) / (S + W), not 1.75 as M-r2-8 states. The checker
  judges the ratio of (hit / k - S) instead, where the main-hand weapon term W cancels and S comes from the model the
  Daggers/Polearm control validated. Flank's Effect[0] is `SPELL_EFFECT_NORMALIZED_WEAPON_DMG`, scaled by Effect[1]
  with the weapon roll, so every Flank arm is divided by its own (W + F).
- Flank stays at 150% until the binding rows are applied. Its regression,
  `scenarios/exploratory/ranger/ranger-flank-dagger-either-hand.json` with `check_ranger_dagger_factor.py flank`, moves
  into the catalog and `checks.json` with those rows. The flank mode uses the same scripted probe (M-r5-4), so the
  PvE Power of the swords sits in k. Flank's weapon term is normalized and cannot be read directly: the checker derives
  the main hand's base damage from the read minimum and maximum less attack power / 14 x the read attack time,
  requires it to match the item table, adds attack power / 14 x the normalized speed and truncates each edge as the
  roll does; F is Effect[0]'s mean 165.5. Expected values: Polearm and Sword + Sword factors 1.5 (controls),
  Daggers/Polearm and Mixed/Sword + Sword factor ratios 2.0 with the 99% interval excluding 1.0 and a half-width of at
  most 0.8 of the half band (60 casts per arm).
- The c0 value labels of Flank Effect[1] (150 against 300) are an incorrect test of the value read: the script acts at
  launch, and the hit is the behaviour proof (M-r2-6, Assault precedent M-r1-8).
