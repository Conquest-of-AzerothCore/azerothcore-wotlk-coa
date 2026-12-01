# 1352. group_stack_cap reads per-level values at the class level

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-39; Ranger flow a2 gap G1; extends ADR 0420

## Context

`group_stack_cap_scenario` read its own, partner and personal values with `Records.single_value` without a level,
which raises `Unreadable` for an effect with `EffectRealPointsPerLevel`. `generate` therefore stopped on Defense of
the Ancients 705094 (prove-02 of the a2 author crashed at generate), whose raid armor aura is 390 + 25 per level
above 30, as is its partner Blood-Cursed Armor 685028. The a2 author fell back to a `metric_delta` no-stack read.

## Decision

- The three reads pass the class file's `level`, the convention the value scenarios already use
  (`Records.levels_above_base`, counted from `BaseLevel`; at level 60 the engine's `SpellEffectInfo::CalcValue`
  gives the same 30 levels for these spells, BaseLevel and SpellLevel 30).
- When one of the read effects has a per-level term, the contract says so and names the level. Otherwise the
  contract is unchanged.

## Consequences

- No flag: an entry with a per-level term could not be generated before, so no existing scenario changes; the seven
  finished classes regenerate byte-identical.
- Run 20261127-175023 (a temporary class-file entry, `relation: "additive"`, `wait_ms` 1500, compare in the tool
  lane's plan folder): armor 276, 1416 with 705094, 1416 with 685028 as well, ok (claim 234's "does not stack" as a
  group_stack_cap).
- Mutant: the summed reading (baseline + 2280) alerts (seeded).
- The verdict text prints the flat value with a percent sign, as for every additive entry; not changed here, since
  the text is the judge's for every class.
- Tests: `test_behaviours.GroupStackCapPerLevelTests`.
