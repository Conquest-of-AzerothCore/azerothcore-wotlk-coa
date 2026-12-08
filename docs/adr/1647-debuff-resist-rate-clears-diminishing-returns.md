# ADR 1647 — `debuff_resist_rate`: diminishing returns cleared between strikes

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 2, tool lane TL-B item T-3 (designs-2 batch C2-D, row 174, gap G-S2-5);
  shared tool change under O-12
- **Extends:** `debuff_resist_rate` (ADR 1268) and its added mode (ADR 1382)

## Context

- 706352 ("Increases your chance to resist fear and horrify effects by $s1%.", row 174): Effect[0] and Effect[1]
  aura 117 SPELL_AURA_MOD_MECHANIC_RESISTANCE, MiscValue 5 (fear) and 24 (horror), BasePoints 24 + 1 = 25. The added
  mode reads such a chance from real strikes (stock miss p plus the mechanic resist, one roll in
  `Unit::MagicSpellHitResult`).
- Every fear or horror that lands on a player raises its diminishing returns (`GetDiminishingReturnsGroupForSpell`:
  DIMINISHING_FEAR or DIMINISHING_HORROR, `GetDiminishingReturnsGroupType`: DRTYPE_PLAYER), so the player is immune
  after three landings in 15 s and a trial loop reads immunity, not the roll (ADR 1382 refuses such strikes in prose;
  Frostbite 12494 read 93% not applied in both arms). `Unit::ClearDiminishings()` empties the list.
- A fear makes the player flee from the striker (`FleeingMovementGenerator`): over a thousand trials the caster would
  leave the strike's range. The harness `relocate_to_creature` step moves a player onto a creature's position.

## Options

1. A harness step `clear_diminishing` (player actor, `Unit::ClearDiminishings`) and two kind booleans:
   `clear_diminishing` (the step after each trial's aura removals) and `return_to_striker` (`relocate_to_creature`
   of the striker after them).
2. Wait out the 15 s diminishing window between strikes: trials more than 40 times longer, far past the scenario
   limit.
3. Look for a fear and a horror of SpellFamilyName 1 (no diminishing group, the Ranger precedent): not pursued, and
   the flight from the striker would remain.

## Decision

Option 1. `CoAGameplayTest.cpp` gains one branch in the scenario step dispatcher (`clear_diminishing`:
`player->ClearDiminishings()`), validated by `run.py` (`ACTIONS`, only `actor`) and documented in the README step
table. It is test harness code reached only from a gameplay-test scenario step: the game server's behaviour is
unchanged. `kinds/debuff_resist_rate.py` adds the steps to `clear_steps` (so after every trial's removals and at the
end of each arm, in every mode) and states them in the contract; both fields are booleans, absent by default.

## Consequences

- Absent fields: `conformance.py generate` on the 18 class files (12-15, 17-21, 23, 25-31 and 19 with `--stack`) is
  byte-identical before and after (`diff -r`).
- Tests: `kinds/test_debuff_resist_rate.py` (every strike follows the removal, the clear, the return and the health
  reset; each fixture is optional; the fields are booleans), `test_runner.py` (the step takes only its actor).
- Barbarian entries `706352 behaviour_metric_delta fear_resist` (Fear 6215) and `horror_resist` (Death Coil 47860):
  p 0.0399, a 0.25, 20 parts of 1224 trials each (432 s of game time per part). A pair runs past 10 minutes, so it is
  handed to the controller as a script; the worldserver must be rebuilt for the new step.
