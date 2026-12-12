# ADR 1456 — Hit ratio forces weapon crits

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- Tyrande's Guidance 706572: "Increases the critical damage dealt by Starfire Shot and Lunar Lance by $s1%." Lot S
  built two `hit_ratio` entries with `force_crit: "spell"` and `critical: true`; prove d05 counted 0 critical hits in
  both arms (416 Lunar Lance and 256 Starfire Shot casts), while the same fixture counts Scattered Star 804995 crits.
- Lunar Lance 801132 and Starfire Shot 804469 are DmgClass 3. `Unit::SpellDoneCritChance` gives a DmgClass 2 or 3
  spell the player crit of its attack type (`PLAYER_CRIT_PERCENTAGE` or `PLAYER_RANGED_CRIT_PERCENTAGE`), not the
  spell crit. `Spell::Spell` sets `RANGED_ATTACK` only when `IsRangedWeaponSpell()` (Starfire Shot: ranged slot), else
  `BASE_ATTACK` (Lunar Lance: no ranged slot, no ranged item mask); a script may still change it.
- Why 0 crits rather than a few natural ones was not measured (no game run in this lane).

## Decision

- `hit_ratio` accepts `force_crit: "weapon"`, which sets `melee_crit_rating` and `ranged_crit_rating` to the forced
  rating, so a DmgClass 2 or 3 spell crits whichever attack type it rolls. The other values are unchanged.
- No validation of a `force_crit` against the damage class: a finished Ranger entry forces `ranged` for a DmgClass 3
  spell without the ranged slot and passes, so a static rule would refuse a working entry.
- The contract states the two ratings. Labels, readings and the judge are unchanged.

## Consequences

- No harness change. Entries with the existing values generate unchanged; the source stage regenerates the finished
  classes against their digests.
- The first run of the redrafted 706572 entries confirms whether the crits are now counted.
- Tests: `test_hit_ratio_weapon_crit.HitRatioWeaponCritTests`.
