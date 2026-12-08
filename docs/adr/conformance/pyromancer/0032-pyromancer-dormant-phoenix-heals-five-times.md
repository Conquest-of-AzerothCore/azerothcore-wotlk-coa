# 0032. Pyromancer dormant Phoenix heals five times

- Status: accepted
- Date: 2026-12-07
- Mentor record: M-2g-8 (lot W2 fix note 800816, claim 282)

## Context

Kael's Command 707060 reads "go dormant for `$d` ... radiates healing ... every `$t2` sec." In Spell.dbc
(`/srv/coa/server-data/dbc`, sha 4e4ed9ba) it lasts 10 s (DurationIndex 1) and effect 1 triggers 706856 every 2000 ms:
5 heals.

The Phoenix AI lowered its dormancy before it served its timer. At the fifth event (10 s) the dormancy had ended, so
the AI cast the Phoenix Egg heal 707110 instead of 706856. Lot W2 measured 4 dormant heals, twice. Live (95 dormant
windows): 71 show 5 heal instants at 1.96, 3.97, 5.97, 7.97 and 9.98 s (medians), none shows 6.

## Options

- Count the dormant heals from the DBC (duration / amplitude) and serve them on the DBC period; resume 707110 after
  the last one.
- Serve the timer before lowering the dormancy. The fifth event would still race the end of the dormancy by one world
  update.

## Decision

Kael's Command sets the number of dormant heals to 707060's duration divided by its effect 1 amplitude (5) and
schedules them on that amplitude (2000 ms). Each served event casts 706856 while heals remain; after the fifth the AI
casts 707110 again on its Phoenix Egg period.

Regression: `scenarios/pyromancer-kaels-command-dormant-heals.json`: a grouped ally at 1000 of 100000 health; no 706856
by 1.5 s, one by 2.7 s, five by 11 s with no 707110 since the command, still five at 13.5 s, and a 707110 within the
following 5 s.

## Consequences

- Claim 282 is judged against 5 heals; lot G1 re-proves `800816 dormant_five_at_13s`.
- The first Phoenix Egg heal after the dormancy comes one Phoenix Egg period after the fifth dormant heal, not at 10 s.
- No engine file and no other class.
