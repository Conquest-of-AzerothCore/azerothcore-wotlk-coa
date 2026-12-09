# 0022. Pyromancer Inferno keeps its DBC periods

- Status: accepted
- Date: 2026-12-07
- Mentor record: M-2f-4 (lot W3 fix note 807944, claim 371)

## Context

Inferno 807944 reads "... for `$d`, healing up to `$806743i` party and raid members ... every `$t2` sec." In Spell.dbc
(`/srv/coa/server-data/dbc`, sha 4e4ed9ba) it lasts 5 s (10 s with Scepter of Fire 706860); effect 0 has a 4900 ms
period (trigger 806742, the explosion) and effect 1 a 1001 ms period (trigger 806743). That gives 4 heals in 5 s and 9
in 10 s.

The class contract turns both effects into periodic dummies, so the lifecycle script casts the heals itself, and it
also set the periods to 5000 and 1000 ms. Lot W3 measured 5 heals in 5 s, twice. Live (24 logs, 2 casters,
unrefreshed 10 s Infernos) shows 9 ticks in 311 windows, the last at 8.99 s (median), and explosions with Scepter of
Fire at 4.92 s and 9.82 s (medians of 107 windows): the DBC periods. No Pyromancer regression or ADR states a reason
for 5000 or 1000 ms.

## Options

- Drop the period override and keep both DBC periods.
- Change effect 1 only and keep effect 0 at 5000 ms. Nothing needs 5000, and DBC and live agree on 4900.

## Decision

The contract keeps turning both effects into periodic dummies without trigger spell and no longer sets their periods:
effect 1 ticks every 1001 ms and effect 0 every 4900 ms.

Regression: `scenarios/pyromancer-inferno-tick-count.json`, Inferno set by fixture on a damaged grouped ally, the
talent not known so nothing renews it. Without Scepter of Fire: 4 heals of 806743 by 4.5 s and still 4 after the end,
one 806742 at expiry and none before. With Scepter of Fire: no explosion by 4.5 s, one by 5.5 s, 9 heals of 806743
and two 806742 by 11 s.

## Consequences

- Claim 371 is judged against 4 heals in 5 s; lot W3b re-proves `807944 tick_count` and replays the other entries of
  claims 369-373 and 216, 217, 244.
- The explosions with Scepter of Fire come 0.1 s and 0.2 s earlier; their number does not change.
- No engine file and no other class.
