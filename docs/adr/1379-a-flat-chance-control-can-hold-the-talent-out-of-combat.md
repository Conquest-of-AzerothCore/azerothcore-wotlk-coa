# 1379. A flat chance control can hold the talent out of combat

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 1012](1012-a-flat-chance-rate-is-counted-over-its-own-trials.md) (flat chance rate)

## Context

Ranger Forest Herald 800150 (claim 291): "You can only spawn Dreamflowers while in combat." `ranger_flower_casts`
(`AscensionRangerFlowers.cpp:243-259`) returns when `!player->IsInCombat()`, then rolls 20%. A zero needs about 30
out-of-combat casts, and no `flat_chance_rate` step returned the caster out of combat between trials (ranger lx).
The harness already has the means: the `command` action runs a player chat command, and `.combatstop`
(`cs_misc.cpp` `HandleCombatStopCommand`: `CombatStop` and `RemoveMeFromThreatLists`, self when no player is
selected) needs a game master account, which a player fixture's `security` gives; two catalog scenarios use it
(Whitemane door 13324, Mandokir level-up). No harness C++ change.

## Decision

- `out_of_combat_control: true` (a boolean, default off) on a `flat_chance_rate` entry:
  - `talents` are learned before the control arm instead of between the arms;
  - every control trigger cast is preceded by a player `.combatstop` and an assert that the caster's `combat`
    metric reads 0 (the scenario fails otherwise);
  - every caster, each stream's included, gets `security` 2.
- The control still alerts on any event and the treatment arm is judged at `chance_pct`. The control arm is named
  `out_of_combat` in the model and the verdict, and a held control stamps the `condition` contrast instead of
  `learned`. The contract states the option.

## Consequences

- Without the option nothing changes: classes 13, 14, 15, 19 (and 19 with `--stack`), 23, 25 and 27 regenerate
  byte-identically (`diff -rq`, tool15).
- Tests (`kinds/test_flat_chance_rate.py`): the talent before the first cast, ten control casts each preceded by the
  stop and its `combat` 0 assert and none in the treatment, `security` 2, the model and contract; no command or
  security without the option; every stream caster stopped twice; a held control is a `condition` contrast; mutant:
  events out of combat alert; a non-boolean option refused.
- Ranger tool15 prove-02 (temporary entry `flow/tool15/entries-forest-herald-combat.json`, Toxic Dart 807330, pilot,
  two runs): all 50 `combat` asserts after the stop read 0, yet 12 and 11 of the 50 control casts summoned the green
  Dreamflower 454239 (treatment 63/300 and 49/300). Code reading that fits it: a cast at a hostile unit calls
  `SetInCombatWith` in `Spell::HandleLaunchPhase` before the `OnSpellCast` hook, so the hook sees combat for the cast
  that starts it. The step works; whether a cast that starts combat may spawn a flower is an expectation question for
  the author and the mentor, not a tool question.
