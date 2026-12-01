# Weapon set override (`metric_delta` `weapon_set`, ADR 1343, provisional)

ADR 1343 has a provisional number and is renumbered at merge (guide 14.4).

`weapon_set: "<name>"` overrides the class file's default weapon (and any `spell_weapon_sets` mapping) for a single
`metric_delta` or `effectiveness_delta` entry using a named entry from `class_file["weapon_sets"]`. When omitted (or
`null`), the entry uses the exact default `spell_weapon_sets` / `armed_for` weapon selection. Zero C++ harness changes.

## Behavior and validation

- Value must be a non-empty trimmed string naming an existing key in `class_file["weapon_sets"]`.
- `conformance.add_behaviour` bypasses class-level `for_entry` weapon-set pre-application when a `metric_delta` or
  `effectiveness_delta` entry declares a non-null `weapon_set`, so another set's `skill_lines` do not leak into the
  scenario.
- `weapon_set.class_file` applies the selected set (weapon, optional `offhand`, and `skill_lines`) and validates via
  `weapon_set_unfit_reason` that the chosen weapon satisfies the trigger spell's `EquippedItemClass` / subclass rules.
- `model` carries `'weapon_set': name` only when set; the contract notes `Per-entry weapon_set override equips <name>.`.

Named points: `class_file`, `fixtures`, `model`.

Primalist: Wildclaw `520566` (`"Mountain King"` dual-wield), Crushing Blow `704099`, Stonehammer `303014`,
Primal Roar `537218`.
