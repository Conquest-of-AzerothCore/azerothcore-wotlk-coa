# 0006. Death Spray keeps its passive when its buff lands

- Status: accepted (cause established by the fix author FX1 under mentor decision D-6, 2026-11-30)
- Date: 2026-11-30

## Context

Death Spray 706271: "Periodic damage dealt now has a $h% chance to remove the Energy cost from your next Venom Fang or
Widow's Kiss within $706272d and increase its damage by $706272s2%. Can occur only once every 2 sec." ProcChance 5.

The B4 rate entry `706271 spray_rate` read 76 and 77 buffs over 6000 periodic ticks (80 casters, 75 ticks each, ticks
2.2 s apart) against 300 at 5%. A probe with ticks 6.2 s apart read 16 buffs for 16 casters. Both fit one buff per
caster and none after it: 80 x (1 - 0.95^75) = 78.3.

Cause:

- Talent.dbc row 27289 lists `RankID[0]` 706271 and `RankID[1]` 706272, so `SpellMgr::LoadSpellTalentRanks` makes the
  buff 706272 rank 2 of the passive 706271. SpellRank.dbc does not list either spell, so the talent chain stays.
- `Aura::CanStackWith` (`SpellAuras.cpp`) refuses two auras of the same rank chain from the same caster, so the buff
  removes the passive. Only one check precedes it: an aura is kept when one of the two triggers the other through
  `EffectTriggerSpell`.
- `AscensionVenomancer::ApplyContracts` turns the passive's effect 0 (aura 42, `EffectTriggerSpell` 706272) into a
  dummy and clears its `TriggerSpell`, because the class script rolls and casts the buff itself. That removed the link
  the stock stacking check needs. The passive is gone after the first buff; a learned passive is not reapplied.

No other Venomancer event spell has a talent row that chains it to its own buff.

## Options

- Restore `TriggerSpell` 706272 on 706271 effect 0 after the dummy conversion. Chosen: one class line, the stock
  stacking rule then keeps both auras; the dummy aura casts nothing by itself.
- Drop the talent rank chain of 706271. Rejected: a shared engine change.
- Cast the buff through another spell. Rejected: changes more than the cause.

## Decision

`ApplyContracts` sets 706271 effect 0 `TriggerSpell = 706272` after the event conversion.

## Consequences

Death Spray stays learned after a buff and procs at its 5% rate with its 2 s cooldown. Regression: the class file
entry `706271 spray_rate` (flat_chance_rate, 5%).

Measured after the fix (two runs, 6000 ticks each): 5.25% and 4.65%, inside the 5% band; 0 buffs while
unlearned.
