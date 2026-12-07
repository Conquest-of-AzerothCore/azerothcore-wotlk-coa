# 0013. Tinker Defibrillate fills its 5 slots with dead allies only

- Status: accepted
- Date: 2026-12-06
- Owner ruling: Q-tk-7 A (2026-12-06); mentor ruling M-10-1 (fix note F-tk-11)

## Context

Defibrillate 803631 (claim 360): "Brings up to $i dead allies within $a1 yds back to life with $s1 health".
Effect[0] is RESURRECT_NEW (113) with TargetA 22 SRC_CASTER, TargetB 30 SRC_AREA_ALLY, `Targets` 0x8000,
MaxAffectedTargets 5 and radius index 18 (15 yd). `Spell::SelectImplicitAreaTargets` gathers living and dead allies,
calls the object-area-target-select script hooks, then `RandomResize`s to the cap; the resurrection effect skips the
living units it drew. With six dead allies and the living caster among the 7 candidates, 5 of 7 are drawn and all
five are dead in only 2 casts of 7: lane T2 and the step 0 read of lane F7 (4 runs) raised 4, 5, 4, 4 allies, never
the ally 20 yd away.

All eight ranks read share these fields (SpellRank.dbc chain 802175, rank 8 is 803633 at SpellLevel 80);
`spell_ranks` chains 802175, 803627, 803628, 803629, 803630, 803631, 803632.

## Options

- A script on 803631 and 803628 only (the two ids the owner named).
- A script bound to the chain through the negative first rank, as the Ranger Skullpiercer binding
  (`rev_20260907_04_ranger_skullpiercer.sql`).

## Decision

`spell_ascension_tinker_defibrillate` (`AscensionTinkerAbilities.cpp`) hooks `OnObjectAreaTargetSelect` on `EFFECT_0`,
`TARGET_UNIT_SRC_AREA_ALLY` and removes every target that is not a dead unit, so only dead allies compete for the 5
slots. `rev_20261206_12_tinker_defibrillate_dead_only.sql` binds it to `-802175`, which covers every rank and the two
ids the owner named. The binding row is part of the ruled Tinker script and needs the maintainer's
`sql-change-authorized` label.

Regression (class file, claim 360): the existing `area_count` entry (six dead allies at the caster, the caster alive
among the candidates, one dead ally 20 yd away) now raises exactly 5 and leaves the far ally dead in every run: 5, 5,
5, 5 in four runs after the change against 4, 5, 4, 4 before. Value link `803631 effect_value #0` (`$i` = 5) is
checked by that label. The entry cannot hold living allies besides the caster: a `living_allies` field of the
`peaceful_resurrect` kind is a request for the tool lane.

## Consequences

- Defibrillate raises 5 dead allies whenever at least 5 are in range, however many living allies stand beside them.
- Observation, not in scope: other classes' area resurrections may draw living allies the same way (not checked).
