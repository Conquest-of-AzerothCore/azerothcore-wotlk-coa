# ADR 1602 — Ranged rank hits: the cast requirement over the weapon set, and restored charges

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m9, lane T6 item T6-e (claim 76); shared tool change under O-12
- **Extends:** `rank_hit` (`hits.py`), max-rank hit scenarios

## Context

- Makeshift Dynamite 572888 "Toss dynamite at an enemy, dealing $s3% Ranged Weapon Damage plus ${$m1+0} as Fire
  damage" (claim 76): DmgClass 3, Attributes 0x2 (uses the ranged slot), Effects 121 (210) / 6 / 31 (100%),
  SchoolMask 4, EquippedItemClass 2 with EquippedItemInventoryTypeMask 2105344 (one-hand 13 | main hand 21).
- The server accepts the cast when any equipped weapon fits (`Player::HasItemFitToSpellRequirements`,
  Player.cpp:13575-13590; `Spell::CheckItems` only adds the main/off-hand checks of SPELL_ATTR3), and rolls the
  weapon of the spell's attack type, the ranged slot (`SpellInfo::IsRangedWeaponSpell`, SpellInfo.cpp:1451-1456;
  `m_weaponItem`, Spell.cpp:8094).
- `rank_hit` tested the requirement against the damage weapon alone (the gun 3025, inventory type 26), so the hit was
  unmodelled although the Tinker's main-hand Truncheon 2524 meets it.
- 572888 has two native charges with an 8 s recharge; `reset_cooldown` does not restore charges
  (`Player::RemoveSpellCooldown`), so a 60-cast hit scenario at 2.5 s per cast would run dry.
- The class file listed 572888 in `weapon_school_hits` (ADR 0741), which needs a school damage effect; 572888 has
  none, so that path refused it as well.

## Options

1. Test the cast requirement over the hands of the selected weapon set for every rank: Witch Hunter Trap Launcher
   802272 (a finished class) would change state, so finished classes would not regenerate byte-identical.
2. Test it over the weapon set only for a ranged weapon attack (DmgClass 3 and a ranged weapon spell) of a class file
   with weapon sets; keep the damage-weapon test elsewhere. The damage weapon stays the attack hand of the set.
3. A per-rank opt-in list for the requirement: one more key for a rule the server applies to every rank.

For the charges: a `restore_charges` fixture before every cast of a rank listed in a new class-file key
`charge_restored_hits`, against an automatic restore for every rank with native charges (it would change finished
scenarios whose ranks have charges).

## Decision

Option 2 (`cast_unfit_reason`: a refused rank keeps the damage-weapon reason, so its unmodelled text is
unchanged), and the opt-in `charge_restored_hits` list (distinct positive rank ids; malformed
lists are refused); the hit rule names it. In the Tinker class file, 572888 leaves `weapon_school_hits` (its plain
`weapon` kind models it), enters `unresisted_rank_hits` with `cast_auras` spell penetration 823764, and its two
`effect_value` labels are value-linked to `572888 hit_mean`.

## Consequences

- A generation probe of every class with weapon sets found the option-2 rule changes only 572888; option 1 would also
  have changed Witch Hunter 802272 and five Tinker Augmentation ranks (DmgClass 0). Returning the set's own reason
  for a refused rank changed the Witch Hunter manifest (Tormentor's unmodelled text), so the damage-weapon reason stays.
- Makeshift Dynamite proved 2026-12-06 (runs e-20261206-113732 and e-20261206-113831): 60 usable hits each, mean
  236.52 and 236.10 against the gun model 236.40 (tooltip mean 296.20 x 0.8 for 887016), ok in both runs.
- Seeded tests and mutants in `test_rank_hit_ranged_requirement.py` (run from `test_hits.py`).
