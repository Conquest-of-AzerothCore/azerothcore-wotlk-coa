# 1366. A behaviour entry can name its weapon set

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: follows ADR 0681 (a specialization wears its own weapon set) and Ranger ADR 0002 (Daggers and Polearm sets)

## Context

A behaviour entry starts from the weapon set of its own spell (`profile.for_entry`, `spell_weapon_sets`), so every
entry of one spell wears the same set. Several Ranger claims contrast weapons on one spell: Skewer Training 705053
"plus an additional $707887s1% if you have a polearm equipped" and the Trueshot Lodge Training bleed bonus "while
wielding a polearm" (803113, 803855) need an arm without the polearm, and Wild Strike 501732 "If dual wielding" needs
a single-weapon control (Ranger claims 206, 207, 355, 362, 268; tool9 group T7, s3a report). The class file maps
these spells to Polearm, and no entry could choose another set.

## Decision

- A behaviour entry may carry `weapon_set`, the name of one of the class file's `weapon_sets`. `add_behaviour` arms
  that entry with this set instead of its spell's (`for_entry(class_file, spell, weapon_set)`); a spell the scenario
  casts keeps the set when it fits, as before.
- The contract ends with "The entry starts from the <set> weapon set (its weapon_set field), not its spell's set."
  The entry's expiry scenario (`behaviour_expiry`), built from the same armed class file, ends with the same sentence
  (mentor M-r14-1 Minor).
- An unknown name, or a class file without `weapon_sets`, is refused when the scenario is generated.

## Consequences

- Opt-in: entries without the field generate as before; the finished classes regenerate byte-identical
  (`snapshots.py check`).
- Tests in `test_profile.py` (`EntryWeaponSetTest`): the chosen set replaces the spell's set, the refusals, and a
  generated Witch Hunter entry wears the chosen set's weapons and names it in its contract while the same entry
  without the field keeps its own.
