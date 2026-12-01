# 0010. Headshots Only stacks only from periodic damage

- Status: accepted (owner ruling Q-rg-11 `ticks_only`, 2026-11-27; no server change)
- Date: 2026-11-27

## Context

Headshots Only `680931` (server Spell.dbc): "Periodic damage dealt with Serrated Shot and Toxic Dart now increases
the damage of your next Precision Shot within $573202d by $573202s1%, stacking $573202u times." Its `spell_proc` row
(`rev_20260921_40_ranger_dead_procs.sql`) is `PROC_FLAG_DONE_PERIODIC` alone on the family 27 masks of Toxic Dart
and Serrated Shot. lot-a2f read 3 stacks of `573202` at 500, 2000 and 3500 ms after a Serrated Shot (expected 1, 1,
2) and asked whether the cast grants stacks (Q-a2f-1).

The owner ruled: stacks only from Serrated Shot's periodic damage, not at the cast.

## Findings

Serrated Shot `575836` has no direct effect: one aura 3 every 3000 ms with `SPELL_ATTR5_EXTRA_INITIAL_PERIOD`, so it
ticks on application, then at 3 and 6 s (4 s plus 4 s per Advantage stack). The lot-a2f scenarios cast a first
Serrated Shot before learning the talent and waited 8.5 s; that bleed kept ticking after the talent was learned and
its stacks (8 s buff) were still up at the second cast, which explains 3 at each reading. That was an incorrect test.

Run `20261127-211959` (scenario below, talent learned before the only cast): 1 stack after the application tick, 2
after the 3 s tick, 3 after the 6 s tick, 3 procs, 0 direct Serrated Shot hits, no stack from a Quick Shot; without
the talent 0.

## Decision

No server change. The ruling is held by `apps/coa-gameplay-test/scenarios/ranger-headshots-only-stacks-from-ticks.json`.
The application tick counts: it is periodic damage.

## Consequences

- Claim 177 can be proved with an entry whose before phase leaves no bleed running (conformance lane).
