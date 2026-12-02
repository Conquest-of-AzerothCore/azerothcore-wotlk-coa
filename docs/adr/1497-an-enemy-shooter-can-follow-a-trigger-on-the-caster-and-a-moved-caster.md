# 1497. An enemy shooter can follow a trigger on the caster and a moved caster

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Rulings: ADR 1209 (enemy shooter), guide 9.7 (smallest extension)

## Context

Shadra's Lair 804978: "Designate the area around you as your Lair. Enemies are unable to target into or out of the
Lair". The Lair is a persistent area around the caster (EffectRadiusIndex 14, 8 yd); AscensionVenomancer.cpp:185-199
`CrossesLair` and AscensionVenomancerAbilities.cpp:63-64 refuse a single-target spell with
SPELL_FAILED_LINE_OF_SIGHT when its caster and target stand on both sides of the Lair edge (wave C-state returned it
with this design). `enemy_shooter` (`ability` mode) reads an enemy player's refused cast, but its trigger is cast at
the enemy and its aura read on the enemy: an enemy outside the Lair holds no Lair aura, and "out of" needs the caster
to leave the Lair after casting it.

## Decision

Opt-in `enemy_shooter` keys:

- `trigger_on: "caster"`: the entry's `target` is the caster;
- `applied_on: "caster"`: the trigger aura is read on the caster instead of the enemy;
- `caster_relocate` `[dx, dy]` with `relocated_yd` `[least, most]`: after the trigger lands the caster moves, and the
  enemy's distance to it must lie in the range, else the trial is void.

## Consequences

- An entry without the keys generates byte-identically; finished classes do not move.
- Venomancer `lair_into`, `lair_out`, `lair_inside` (Serpent's Fang 800946 of an enemy Venomancer).
- Tests: `metric_delta_options/test_enemy_shooter.py`.
