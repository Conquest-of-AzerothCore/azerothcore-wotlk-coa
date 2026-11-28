# 0027. Beatdown's polearm chance helper needs a polearm

- Status: accepted (mentor decision 14, M-r20-1 and M-r20-2; M-r20-3 recorded, not settled)
- Date: 2026-11-28

## Context

Beatdown `705047` (server Spell.dbc): "Auto attacks now have a $h% chance to reveal a fault in the enemy's defenses,
causing your next instance of Physical ability damage to ignore Armor. Chance increased by 15% while wielding a
polearm." `$h` is ProcChance 5. The passive's Effect[2] is a 10 s periodic trigger of `706586`, which carries the same
text, EquippedItemClass 2 with EquippedItemSubClassMask 64 (polearm), DurationIndex 38 (11 s) and one
SPELLMOD_CHANCE_OF_SUCCESS +15 on Beatdown's own family mask (8192). 706586 is not passive and has no
`SPELL_ATTR3_REQUIRES_MAIN/OFF_HAND_WEAPON`.

Measured before the change (fix lane inv11, diag-beatdown, three level 60 Rangers): 706586 was cast and applied on
every tick with a dagger set, with no weapon and with a polearm alike. The pr1 proof read the consequence: 0.2020
[0.1904, 0.2136] against a stated 5 on the Daggers set, 0.1977 to 0.2059 against 20 on the Polearm set. The live logs
show 801437 on 14.8% of the landed auto attacks of the two players who show 706586 and on 5.1% for three Beatdown
users with no 706586 event.

Cause. The roll itself is stock (`Aura::CalcProcChance` applies the chance modifier with no item test); the item test
belongs to the grant of 706586. The periodic cast reaches `Spell::CheckItems`, which asks
`Player::HasItemFitToSpellRequirements` for a cast with no item target. Its branch "keep active non-passive auras when
disarmed" (`Player.cpp:13578-13594`) answers **true** for a non-passive spell with an aura effect when no fitting
weapon sits in any slot. A dagger set holds no polearm, so the helper passes. `RemoveItemDependentAurasAndCasts`
(`Player.cpp:13655-13678`) asks the same function with the leaving item as `ignoreItem`, so the aura also survives an
unequip. The header of `rev_20260928_81` ("`Spell::CheckItems` never runs `Item::IsFitToSpellRequirements`") states
a different cause; `CheckItems` does run, and the stock answer is what lets the cast through. That merged file is not
edited.

## Options

- (A) Bind the existing Ranger polearm gate `spell_ascension_ranger_polearm_gate` to 706586.
- (B) Change the engine branch. It is the upstream rule that keeps Bladestorm when disarmed and decides every
  non-passive weapon-gated aura of every class; Q-rg-10 allows an engine change only without global risk.
- (C) Add an aura-side hook that removes 706586 when the polearm leaves: new code for a sub-second effect.

## Decision

Option (A): one `spell_script_names` row, `rev_20261127_13_ranger_beatdown_polearm_gate.sql`. The gate is a
`SpellScript` with one `OnCheckCast` (`AscensionRangerSecondary.cpp:253-269`): it takes the usable main hand weapon and
returns `SPELL_FAILED_EQUIPPED_ITEM_CLASS_MAINHAND` unless that item fits the spell being cast. It runs inside
`CheckCast` for the triggered periodic cast. The same script serves 803854 Trueshot Lodge Training, 707887 Ambuscade
and 712481 Polearm Craft (#5554); 706586 has the same shape and was missed in that batch.

A refused cast does not remove Beatdown: the engine zeroes only a non-passive triggering aura, and 705047 is passive,
so its proc and its +5% hit are untouched. The refusal is not shown to the player (`TRIGGERED_DONT_REPORT_CAST_ERROR`).
The Daggers and no-weapon arms log a refused 706586 cast every 10 s, as the Trueshot Lodge arms do.

## Consequences

- Residual (M-r20-2, accepted): after a swap from a polearm to another weapon, 706586 stays for the rest of its
  current duration (1 to 11 s), because the unequip path keeps it and the gate refuses only the next tick. After
  equipping a polearm the +15 starts at the next tick, up to 10 s later. The three sibling helpers share this residual.
  Closing it would need the engine branch or a new equipment hook; at an auto attack cadence it is under one extra
  expected proc per swap, and a polearm is a two-hand main hand weapon, so mid-combat swaps are rare.
- The engine branch stays as it is for every other class.
- Regression entries in the class file (`705047`), all at level 60 with the aura read 12 s after the learn:
  `chance_daggers` and `chance_bow` read 5% on the Daggers and a bow-only set (7776 Auto Shot trials each, 12 parts
  by 4 streams, 99% interval inside the G-19 band of 2 points; a server at 20% is rejected at more than 50 standard
  errors, a server at 5% by chance alone is flagged with probability about 1%), `chance_polearm` keeps 20% on the
  Polearm set; `chance_aura_daggers`, `chance_aura_unarmed` read 706586 absent and `chance_aura_polearm` reads one
  stack; `chance_beatdown_daggers` reads 705047 still present on the Daggers set, so the refusals do not drop Beatdown.
  The bow-only set stands for "no weapon" in the rate arm because Auto Shot needs the bow; the unarmed set carries
  the aura read.
- M-r20-3 (recorded, not settled): the live 14.8% is read as a time mixture in a per-log count (stretches without
  706586 up, holders fighting with a non-polearm set), not as a different live value. No claim depends on it.

## References searched

- Combat logs (coa-history): 801437 events per landed auto attack, 14.8% for the 706586 holders, 5.1% for the
  non-holders (fix lane inv11, aggregates only); weapons are not logged.
- Snapshots: nothing beyond the tooltip and the server DBC.
