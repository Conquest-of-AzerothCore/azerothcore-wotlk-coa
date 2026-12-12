# 0008. Imprison and Hellbound Leash use their tooltip durations on players

- Status: accepted (mentor M-5-A1, 2026-12-02)
- Date: 2026-12-02

## Context

Imprison `801067` (claim 264) reads "Imprison a Demon for $d (6 sec vs players)"; Hellbound Leash `804168` (claim 309)
reads "forcing it to do your bidding for $d (8 sec vs players)". Spell.dbc (`/srv/coa/server-data/dbc`, sha256
`4e4ed9ba`) has no player duration field: DurationIndex 9 (30000 ms) and 5 (300000 ms) are the creature durations,
proven on creatures in pass 1. On an enemy Warlock player in Metamorphosis (a Demon) both auras started at about
10000 ms (lot K prove p16, two runs): `Spell.cpp` clamps the duration to `GetDiminishingReturnsLimitDuration`, the
10 s default of the group, because neither spell has a row in the shared `SpellMgr.cpp` list. Combat logs: 0 events
for either spell in 186 logs, so no live read.

## Options

- Two rows in `SpellMgr.cpp` `GetDiminishingReturnsLimitDuration` (the precedent for other CoA spells). It is a shared
  engine file: the long rerun of every finished class becomes mandatory for two spells no other class casts.
- Set the player durations in the class's own `OnCalcMaxDuration` hook, which `Aura::CalcMaxDuration` calls before the
  diminishing-returns clamp.

## Decision

The class hook sets 6000 ms for `801067` and 8000 ms for `804168` when the aura's owner is a player-controlled unit.
Creatures keep the DBC duration. The 10 s limit no longer shortens either aura, and diminishing returns still halve
later applications. Only the class code changes.

## Consequences

- Imprison lasts 6 sec and Hellbound Leash 8 sec on players and their pets; creatures keep 30 sec and 5 min.
- Regression: catalog scenario `knight-of-xoroth-imprison-hellbound-leash-player-duration` reads 5197 ms and 7697 ms
  remaining after each cast time (bounds 4000-6000 and 6000-8000; before the fix about 9200 and 9694 ms). The class
  file behaviours `801067 duration_player` and `804168 duration_player` read 5216/5204 and 7697/7694 ms against
  6000/8000 (tolerance 1500), and the creature arms `duration` 29192/29175 and 299691/299690 ms, both runs of lane F3
  prove f3a.
