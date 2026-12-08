# ADR 1648 — `metric_delta` `enemy_kill`: the caster kills an enemy player in each phase

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 2, tool lane TL-B item T-5 (designs-2 batch C2-D, row 316); shared tool
  change under O-12
- **Extends:** `metric_delta` option modules (ADR 0582)

## Context

- Clanlord's Totem 804737 ("and gain $s2% increased honor.", row 316): Effect[1] SPELL_EFFECT_PERSISTENT_AREA_AURA
  aura 281 SPELL_AURA_MOD_HONOR_GAIN_PCT, BasePoints 49 + 1 = 50, TargetA 87 DEST_DEST, TargetB 29 DEST_DYNOBJ_ALLY
  (Spell.dbc, /srv/coa/server-data/dbc). `DynObjAura::FillTargetMap` gives a DEST_DYNOBJ_ALLY effect to friendly
  units in the radius, the caster included. The row had only `effect_value` and `aura_amount` labels (data).
- The design (T-5) planned a harness metric `honor_points` and a kill flow. The metric already exists
  (`CoAGameplayTest.cpp`, `Player::GetHonorPoints`), and the battleground scenario
  `battleground-wide-bracket-combat-level.json` kills a player with `set_health` 1, `attack` and an `alive` assert.
  No C++ change is needed; the metric had no evidence class in `coverage.METRIC_EVIDENCE`.
- `Player::RewardHonor`: a kill of an enemy-faction player at the killer's level, without Honorless Target 2479 on the
  victim, gives `ceil(hk_honor_at_level_f(60))` = 93 (60 x 1.55), then `AddPct` of the highest
  MOD_HONOR_GAIN_PCT, then x `Rate.Honor` (1 in `worldserver.ram.conf`), truncated. `KillRewarder::_RewardHonor` runs
  outside battlegrounds for a living killer. The harness has no resurrect step, so a second kill needs a second
  victim.

## Options

1. An option module `enemy_kill` that adds a second enemy player and kills one victim per phase (the second enemy
   before the before reading, the enemy player after the trigger), read on the cumulative `honor_points`.
2. A new kind that snapshots honor around each kill: more code for one claim, and the `metric_delta` contrast and
   grading already fit a with/without reading.
3. A harness step that resurrects the victim: a C++ change for what a second fixture player already gives.

## Decision

Option 1 (`metric_delta_options/enemy_kill.py`). The value is the settle wait after the trigger before the after
kill (1..10000 ms), so the area aura reaches the caster first. Each kill removes 2479 from the victim, sets its dodge
and parry to 0, sets it to 1 health, starts the caster's melee and asserts the victim dead within 10000 ms, then stops
the melee. Refused without `enemy_player_race`, with `cast_in_before`, `enemy_casts`, `helper_casts`,
`attack_swings`, a trigger item, `setup_only_after` or `gate_timing` "start". `coverage.METRIC_EVIDENCE` gains
`honor_points` as a state read promised by "honor" (`STATE_PROMISES`, `honou?r`). Absent, nothing changes. The game
server's behaviour is unchanged: no C++ file changes.

Departure from the design: no harness C++ (the metric existed); the item is an option module and a coverage row.

## Consequences

- Absent field: `conformance.py generate` on the 18 class files (12-15, 17-21, 23, 25-31 and 19 with `--stack`) is
  byte-identical before and after (`diff -r`); no finished class reads `honor_points`.
- Unit tests: `metric_delta_options/test_enemy_kill.py` (run by `test_kinds.py`) and
  `test_coverage.py` `test_an_honor_gain_is_promised_by_its_honor_words`.
- Barbarian entry `804737 behaviour_metric_delta honor_gain` (row 316): 93 before, 232.5 expected after within 1
  (the server truncates 139.5 to 139, so it reads 232).
- A missed kill fails the run on its assert. Dodge and parry are set to 0 and the 10000 ms window holds several
  swings, so a run fails only if every swing in it misses.
