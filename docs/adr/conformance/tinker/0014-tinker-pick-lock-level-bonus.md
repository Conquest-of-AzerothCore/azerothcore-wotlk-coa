# 0014. Tinker Pick Lock keeps its level bonus like Smash Lock and Melt Lock

- Status: accepted
- Date: 2026-12-06
- Mentor rulings: M-10-1 (fix note F-tk-12); owner ruling Q-tk-10 A, with the owner's exception to guard 14.5

## Context

Pick Lock 804154 (Tinker claim 377): "Allows opening of locked chests and doors." Effect[0] is OPEN_LOCK
(MiscValue 1, TargetA GAMEOBJECT_ITEM_TARGET) with BasePoints 4, DieSides 1, RealPointsPerLevel 5.0, BaseLevel and
SpellLevel 14 (Spell.dbc, `/srv/coa/server-data/dbc`, sha 4e4ed9ba): 4 + 1 + (60 - 14) x 5 = 235 at level 60.

Live data (ascension-data `skill_line_ability.csv`, row 88835) puts 804154 on skill line 99, not Lockpicking 633, so
the stock rule in `Spell::CanOpenLock` (the effect value is added unless the spell is a Lockpicking ability) gave it
the level bonus. The fork moved the row to 633 (#4635, `rev_20260928_40_tinker_pick_lock_skill_line.sql`) so that
learning the spell grants the skill; a new Tinker holds 633 at 1. The same move for Smash Lock 570122 and Melt Lock
804662 was compensated by #6808 through `hasClassLockBonus`; 804154 was not.

Measured on the unchanged build (route 377, then lane F8 step 0, two runs each): Steel Lockbox 4637 (Lock.dbc 61,
pick-lock skill 175), no skill fixture, cast refused with SPELL_FAILED_LOW_CASTLEVEL (49), loot_count 0 before and
after. Control: with 633 fixed at 300, Eternium Lockbox 5760 (skill 225) opens.

## Options

- Move 804154 back to skill line 99 (SQL): reverts #4635, the Tinker would no longer gain Lockpicking.
- Add 804154 to the `hasClassLockBonus` exception of `Spell::CanOpenLock`, as #6808 did for 570122 and 804662.
- Leave it: a level-60 Tinker could open only locks of skill 1 until the skill is ground up by use.

## Decision

`hasClassLockBonus` in `Spell::CanOpenLock` (`Spell.cpp`) also names 804154. Nothing else changes; every other spell
evaluates the same expression to the same value as before.

Regression (class file, claim 377): `pick_lock_level` (Steel Lockbox 4637, skill 175, no skill fixture: loot_count 0
before, at least 1 after) and the control `pick_lock_ceiling` (Reinforced Locked Chest 13918, Lock.dbc 599, skill
250: refused, loot_count 0 before and after). Together they bound the bonus to [174, 249) on top of the skill of 1
(236 by the DBC). Measured: `pick_lock_level` 0 -> 0 before the change and 0 -> 1 or 2 after, both runs; the control
0 -> 0 both before and after; `pick_lock` (633 at 300, Eternium Lockbox 5760) ok before and after. Doors are not
exercised.

## Rerun scope (owner exception to guard 14.5)

The `source` stage prints the engine-file rerun of every finished class (`conformance.py rerun --records <map>`).
The owner replaced it, for this change only, by a short targeted rerun of the affected classes (Q-tk-10).

- Affected finished classes: none. 259 Spell.dbc rows carry SPELL_EFFECT_OPEN_LOCK; none appears in the class file,
  the ledger or the progression rows of the 13 finished classes (`snapshots.py` FINISHED_CLASSES); only Tinker (28)
  holds 804154. The changed expression differs only for spell 804154.
- The classes that own the exception's other members are Barbarian (570122) and Pyromancer (804662), not finished
  classes. Their catalog scenarios of #6808 were run through `verify_all.py`: `barbarian-smash-lock-level-scaling-6730`
  and `class-smash-melt-lockpicking-6689-6734`, 2 passed, 0 failed.
- No `conformance.py rerun` was run.

## Consequences

- A level-60 Tinker opens locks up to its level bonus (236) as soon as it learns Pick Lock, as live.
- One line in a shared engine file; Smash Lock, Melt Lock and every other spell behave as before.
- Claim 377 gains two entries; the door half of the tooltip stays unmeasured.
