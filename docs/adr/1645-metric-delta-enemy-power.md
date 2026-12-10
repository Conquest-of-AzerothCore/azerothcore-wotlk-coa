# ADR 1645 — `metric_delta` `enemy_power`: the enemy player's power is set before its casts

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 2, tool lane TL-B item T-4 (designs-2 batch C2-D, row 205); shared tool
  change under O-12
- **Extends:** `metric_delta` option modules (ADR 0582), `enemy_regeneration_off` (ADR 1578)

## Context

- Spirit of Conflict 707764 ("increasing the resource costs of nearby enemies by $s1%", row 205): Effect[0] aura 72
  SPELL_AURA_MOD_POWER_COST_SCHOOL_PCT, MiscValue 127, BasePoints 14 + 1 = 15, an area aura on enemies. The `enemy_cost`
  entry reads `spell_power_cost` of Fireball 25306 on an enemy mage (230 then 264.5, `ok`), a readback that grades
  data. A real spend read on `power` is a state read promised by "costs" (`coverage.STATE_PROMISES['power']`), but no
  entry option sets the enemy player's power, and a `power` reading is only a spend against a known start.
- The harness `set_power` step takes any player `actor` (README, `set_health`, `set_power`).
- `enemy_casts` casts each spell from the enemy player at itself, after the trigger and the entry's wait, and with
  `enemy_casts_in_before` also in the uncast before phase.

## Options

1. An option module `enemy_power` (`[power type, value]`) whose `phase_steps` set the enemy's power at the start of
   each phase; it needs `enemy_casts` and `enemy_regeneration_off`.
2. A `MetricDeltaSpec` field read in `cast_steps`: more code in the shared builder for one entry.
3. Read the spend through `enemy_shooter` `power`: that option is a shooter (weapons, distance and aura guards,
   expected gain against a control window), not a single cast.

## Decision

Option 1 (`metric_delta_options/enemy_power.py`). The fixture comes before the trigger in the treatment phase and
before the enemy's cast in the uncast before phase. Refused without `enemy_player_race`, `enemy_casts` or
`enemy_regeneration_off`, or with a power type outside 0..6 or a value not above 0. Absent, nothing changes.

Departure from the design: the design read Fireball 25306. `enemy_casts` casts at the enemy itself, and a Fireball
(TARGET_UNIT_TARGET_ENEMY) at oneself is refused, so the entry casts Arcane Explosion 10202 (an instant area spell
around the caster, ManaCostPercentage 22, Arcane, inside MiscValue 127). Cost: 22% of the level 60 mage base mana 1213
(`player_class_stats` row (8, 60); 19% of it is the 230 the `enemy_cost` entry read for Fireball) = 266
(`SpellInfo::CalcPowerCost` truncates), then `int32(266 x 1.15)` = 305 under the Spirit. At 1000 mana: 734 before,
694.1 expected after (1000 - 266 x 1.15) within 1.

## Consequences

- Absent field: `conformance.py generate` on the 18 class files (12-15, 17-21, 23, 25-31 and 19 with `--stack`) is
  byte-identical before and after (`diff -r`).
- Unit tests: `metric_delta_options/test_enemy_power.py` (run by `test_kinds.py`).
- Barbarian entry `707764 behaviour_metric_delta enemy_spend` (row 205).
