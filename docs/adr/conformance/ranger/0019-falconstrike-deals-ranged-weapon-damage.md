# 0019. Falconstrike deals ranged weapon damage

- Status: accepted (fix note N32, mentor decision M-r15-1)
- Date: 2026-11-27

## Context

Falconstrike `806443` (server Spell.dbc, Description[enUS], same sentence on `806345` and in the community
snapshots): "Call a cast of falcons to strike an enemy, dealing 121% Ranged Weapon Damage plus ${$m1+0} Nature
damage, calling 1 War Falcon to your aid for $520588d."

All eight ranks (`806345`, `806437`-`806443`) have DmgClass 3 (ranged), SchoolMask 8, no
SPELL_ATTR0_USES_RANGED_SLOT, EquippedItemClass -1 and EquippedItemSubClassMask 41105 (one-hand axe, mace, sword,
fist weapon and dagger). `Spell::Spell` gives a ranged spell `RANGED_ATTACK` only when
`SpellInfo::IsRangedWeaponSpell` holds (`Spell.cpp:605-606`): family Hunter, a ranged subclass mask or the
ranged-slot attribute (`SpellInfo.cpp:1447-1451`). Falconstrike has none, so it took `BASE_ATTACK` and
`Spell::EffectWeaponDmg` read the main-hand weapon. Every other family-27 "Ranged Weapon Damage" spell carries the
attribute and a ranged mask.

Measured before the change (fix lane inv9 prove-01, counted pair, build 30aed2a01abc): `573060 behaviour_hit_ratio
rap` (+1000 attack power and ranged attack power, aura 10031) read +79.09% and +81.23% against +128% for the bow
model; the main-hand dagger model gives +80.8%.

The cause is client data under a stock engine rule.
[Witch Hunter ADR 0025](../witch-hunter/0025-twilight-frenzy-shots-use-the-ranged-weapon.md) settled the same shape (a DmgClass 3 "Ranged Weapon Damage" spell without a ranged marker) with a ranged subclass
mask and class -1. The Ranger already repairs Falconstrike's malformed weapon percent in its own contract
(`ApplyFalconstrikeWeaponContract`, PR #6499).

## Options

- (A) Set SPELL_ATTR0_USES_RANGED_SLOT. Rejected: it adds the 500 ms ranged preparation (`SpellInfo.cpp:3142`) and
  a client cast-time row (`AscensionCompat.cpp:5829`).
- (B) Set EquippedItemSubClassMask 262148 (bow and crossbow, Quick Shot's mask) and keep EquippedItemClass -1.
- (B') As (B) with EquippedItemClass 2. Rejected (M-r15-1): a server-only cast failure without a ranged weapon that
  neither the client data nor the tooltip shows.
- (C) No change: the tooltip's "Ranged Weapon Damage" stays contradicted.

## Decision

Option (B). `ApplyFalconstrikeRangedWeaponContract` (`AscensionRangerDamage.cpp`) runs after the weapon percent
step over the eight ranks. A row with family 27, DmgClass 3, EquippedItemClass -1 and mask 41105 gets mask 262148;
a mask that already holds a ranged subclass is left alone; any other shape logs an error. `806345` stays out of the
percent step, whose Effect[2] is already 120. No engine file, no SQL, no client text.

## Consequences

`IsRangedWeaponSpell()` is true for every rank, so Falconstrike takes `RANGED_ATTACK`:

- Weapon part: 121% of the ranged weapon roll plus ranged attack power / 14 x 2.8 (normalized bow or crossbow),
  `UNIT_MOD_DAMAGE_RANGED` for the flat terms, instead of the main hand with melee attack power.
- Ranged crit: the crit roll reads the ranged crit chance. The class entries that force a Falconstrike crit
  (`706282 additional_falcon`, `705071 crit_stack`, `705071 stack_cap`) now force it with `"ranged"`.
- Ranged weapon skill: the attacker skill term and skill gains use the ranged weapon skill.
- Ranged-slot item procs and PPM: chance-on-hit and enchant procs come from the ranged-slot item; a PPM chance uses
  the ranged attack time.
- Ranged attacker and damage-taken auras on the victim apply instead of the melee ones.
- Without a ranged weapon the cast still succeeds (the ranged item check covers only WEAPON_DAMAGE and
  WEAPON_DAMAGE_NOSCHOOL, and class -1 skips the equipped-item block); the weapon part has no weapon roll and uses
  the unarmed normalization 2.4, and is 0 under a ranged disarm. The tooltip promises ranged weapon damage, so none
  is dealt without one. Every Ranger reference weapon set carries a ranged weapon.
- Unchanged: the Nature school (the wand override needs a wand class), ammo, range, cast time, the weapon percent
  and the flat Nature amount.
- Regression `apps/coa-gameplay-test/scenarios/ranger-falconstrike-ranged-weapon-arms.json`, judged by
  `check_ranger_falconstrike_ranged_weapon.py`: +1000 ranged attack power (300114) against +1000 melee attack power
  (619740) on the bow, and an arm without a ranged weapon. Run `20261127-224103`: ranged attack power slope 0.19392
  (99% 0.18976-0.19807) against 0.19346 (1.21 x 2.8 / 14 x m), melee attack power slope 0.00063 (-0.00377 to
  0.00502, holds 0), 24 of 24 casts without a ranged weapon hit (mean 114.00 against 115.25 modelled).
- The class entry `573060 hit_ratio rap` (claim 158) measures +1000 attack power and ranged attack power together
  against the ready-aura-only control, expected 2.28 on the bow.

## References searched

coa-history: `806345` 1429 SPELL_DAMAGE events in 7 logs (mean 2071); the logs carry no gear and cannot separate
the weapon source. Community snapshots: the same tooltip sentence, nothing on the weapon source. Nothing found
elsewhere.
