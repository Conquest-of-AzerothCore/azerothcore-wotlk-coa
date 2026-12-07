# 0007. Tinker Heavy Spider Bomb slow is instant like its explosion

- Status: accepted
- Date: 2026-12-06
- Mentor rulings: M-8-2 (fix note F-tk-5, confirmed defect, mechanism read in the code)

## Context

Explosive Inventor 300636 (Tinker claim 17): "and slow their movement speed by $802779s1% for $802779d." 802779
Effect[0] is APPLY_AURA 33 MOD_DECREASE_SPEED, BasePoints -71 + DieSides 1 = -70%, DurationIndex 39 = 2000 ms
(Spell.dbc, `/srv/coa/server-data/dbc`, sha 4e4ed9ba). Live combat logs hold 290 SPELL_AURA_APPLIED of 802779 by
minions in 7 logs (coa-history), so the slow lands live.

Lot V2 measured (F-v2-17, two runs, two creature entries): 802779 SPELL_GO four times by the bomb 840028, never
applied, while 802477's damage landed. The Heavy Spider Bomb's `Explode` casts 802477 then 802779 at each target and
despawns the bomb 100 ms later (`AscensionTinkerSummons.cpp:409-426`). `AscensionTinkerContracts.cpp` sets `Speed = 0`
on the explosion spells (801982, 802477, 500601, 806074, 706648, 802336) but not on 802779, whose DBC Speed is 40:
its missile needs at least 125 ms (`Spell.cpp:2478-2489`), the unsummon aborts every pending event of the bomb
(`Unit::CleanupBeforeRemoveFromMap` kills `m_Events`, `SpellEvent::Abort` cancels the in-flight spell) and the slow
never reaches its target. Target immunity was ruled out: Freeze Bomb 707266 carries the same EffectMechanic and
applies on the same dummy.

## Options

- Delay the bomb's despawn until the missile lands: changes the summon script for one spell.
- Cast the slow from the player: changes the caster the tooltip and the live logs show (the bomb).
- Add 802779 to the contract that makes the explosion spells instant (`Speed = 0`, allowed while the caster is
  dead): the slow lands at the cast like the damage it accompanies.

## Decision

802779 joins the first id list of `AscensionTinkerContracts.cpp` (the `Speed = 0` and
`SPELL_ATTR0_ALLOW_CAST_WHILE_DEAD` block). Not the second list: 802779 already targets the enemy. Nothing else
changes.

Regression (class file, claim 17): `heavy_slow_speed` (run speed rate of the dummy 6 yd ahead, Scrap Shot 500549
first to set the bomb's focus, 1200 ms after the factory cast: 1.142857 in the uncast before phase, 0.342857 =
x0.3 after) and `heavy_slow_lasts` (same read, then 1.142857 again 2000 ms later). Both ok in both runs after the
change (1.14286 -> 0.342858). `aura_apply_count == 1` is not asserted: the explicit cast and 802477's TRIGGER_SPELL
effect both cast 802779. Value links `300636 effect_value 802779e0 #1` and `300636 spell_duration 802779 #2` go to
the new labels.

## Consequences

- The Heavy Spider Bomb's slow applies at the explosion, as live.
- Only Tinker's own contracts file changes.
- The older entries `heavy_slow` and `heavy_diag` (no Scrap Shot, so the bomb never moves) read 0 before and after;
  they are unchanged and not part of this fix.
