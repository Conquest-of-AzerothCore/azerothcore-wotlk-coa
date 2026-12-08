# ADR 1632 — `aura_amount` only on aura-applying effects, and an Energy fill for percentage costs in hit scenarios

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 1, lot T-1 (plan item T-1); shared tool change under O-12
- **Extends:** `base_mana` fill of hit scenarios (`hits.base_mana_steps`), `base_energy` of percentage power costs
  (`values.base_energy_for_power_cost`)

## Context

- `values.py` emitted an `aura_amount` read for every effect whose `EffectApplyAuraName` is non-zero. A DBC row can
  keep an aura name on an effect that applies no aura (Maiming Spear 804139 effect 1 is Effect 121 with aura name 4;
  the harness answers "Aura effect does not exist" at `CoAGameplayTest.cpp:4990`). `SpellEffectInfo::IsAura()` needs
  both an aura-applying effect and a non-zero aura name (`SpellInfo.cpp:433-436`).
- Hit scenarios of a spell whose cost is `ManaCostPercentage` on Energy (power 3) were cast with the Energy of the
  fixture: `hits.cast_steps` pays only a plain `ManaCost`, and `base_mana_steps` fills Mana only. Energy-costed spells
  of a class with percentage costs (Barbarian 520523/520710/520711 at 20%, 560543 at 50%) ended NO_POWER.

## Options

1. (a) Test the effect type against the aura-applying effects of `IsUnitOwnedAuraEffect()` plus
   `SPELL_EFFECT_PERSISTENT_AREA_AURA` (6, 27, 35, 65, 119, 128, 129, 143, 190). (b) A new `base_energy_steps`
   beside `base_mana_steps`, keyed on the `base_energy` class-file key that value scenarios already read.
2. (a) Keep the aura name test and list stale effects per class. (b) Pay the percentage cost in `cast_steps`: it
   would change every class that casts a percentage-cost spell, whatever its power.
3. (b) Raise the fixture's Energy for every hit scenario: changes classes that do not need it.

## Decision

Option 1. (a) `values.AURA_APPLYING_EFFECTS` gates the `aura_amount` read (and the cast and `aura_present` read that
only it asked for) only under the class-file opt-in `"aura_amount_requires_aura_effect": true` (Barbarian only); it is
not a default, so finished classes generate byte-identically (controller decision C-16). (b) `hits.base_energy_steps` adds one `set_power` Energy step to the fixtures before each cast of
a hit scenario when the class file has `base_energy` and the rank costs a percentage of Energy; it refuses a cost
above the base. Without the key, or for another power, a flat cost or no percentage, nothing is added.

## Consequences

- Measured on 17 class files, before and after, with `conformance.py generate`: no scenario of any finished class
  changes, because the gate is opt-in (C-16) and only `classes/barbarian.json` sets it. No hit scenario of any class
  changes either (Felsworn has `base_energy` and no percentage-Energy hit).
- Under the opt-in the read of a stale aura name is removed: Barbarian value-804139 loses `aura_amount` e1. Without
  it Venomancer value-803570 and ranks 803641-803644 and Reaper value-503286 to 503289, 503324 and 503531 still read
  an aura effect the spell does not carry ("Aura effect does not exist", `CoAGameplayTest.cpp:4990`); a class opts in
  when it is next reworked.
- Unit tests: `test_tool_items_stale_aura_and_energy_fill.py`.
- `snapshots/*.json` of finished classes are unchanged.
