# 0036. Pyromancer's dormant Phoenix heal is never critical

- Status: accepted
- Date: 2026-12-07
- Mentor record: M-2h-2 (lot G1 fix note 800816, no claim, fix F36)

## Context

Kael's Command 800816 reads "While dormant, it radiates healing to nearby allies for
`${$706856m1*$<scalingbp>+($BH*0.728)}` every `$707060t2` sec." The text is silent on critical heals.

Live logs hold 3,362 heals of 706856 in 25 logs, none critical, cast by the Phoenix. In the same index minion heals
as a whole do crit (5,726 of 650,525) and the players' Cleansing Flames 681141 crits 34,703 times in 156,900, so the
zero belongs to this heal. In Spell.dbc (`/srv/coa/server-data/dbc`, sha 4e4ed9ba) the Phoenix Egg heal 707110 and
its siblings 806743 and 712482 carry `SPELL_ATTR2_CANT_CRIT`; 706856 does not.

The class casts 706856 from the player (the summon AI of the Phoenix), so the heal took the player's critical chance.
Lot G1 measured it twice: under Cruelty 705109 at +100 critical chance the dormant heal landed critical. Fueling the
Fire 806749, measured the same way, was not critical.

## Options

- Cast 706856 from the Phoenix: the heal would lose the player's healing power, which the text's `$BH` term reads,
  and the mentor record M-2g-10 keeps the player as the caster.
- Give 706856 `SPELL_ATTR2_CANT_CRIT` in the class contract, the attribute its Phoenix siblings carry in the DBC.

## Decision

The second option. `ApplyContracts` sets `SPELL_ATTR2_CANT_CRIT` on 706856. The caster stays the player. 806749 and
806742 are not changed.

Regression: `scenarios/pyromancer-kaels-command-dormant-heal-never-critical.json`: with Cruelty 705109 at +100 and a
grouped damaged ally, the five dormant heals of one window land, none is critical and each lies in the non-critical
range [988, 1010] (1001..1022 x 0.98743 at 0 healing power; a critical heal would be at least 1,482); Ember Touch on
the ally is critical under the same fixture.

## Consequences

- Lot G2 re-proves `800816 crit_roll_none` (0 critical) and replays the entries whose trigger is a Phoenix heal.
- The class events that listen for a critical heal can no longer fire from a dormant heal.
- No engine file, no shared CoA file and no other class.
