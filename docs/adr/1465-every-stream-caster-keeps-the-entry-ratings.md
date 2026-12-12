# ADR 1465 — Every stream caster keeps the entry's ratings

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Starcaller tool lane T6 (T6-2), from lane F fix note
  `stream-scenario-drops-player-ratings`; shared tool change under O-12
- **Amends:** ADR 1048 (a flat chance rate can carry player ratings) for multi-stream entries

## Context

- `stream_scenario` (`kinds/stack_chance_rate.py`) turns a single-stream scenario into `streams` copies. It rebuilt
  every stream's player from `player_fixture` of the class file, so any field the kind had put on the single caster
  was lost. `flat_chance_rate` puts the entry's `player_ratings` there (ADR 1048); with `streams > 1` no caster carried
  them, while the contract still said "player ratings {...} on the caster for both arms".
- Evidence: Starcaller 560539 `owl_rate` (7 streams, `ranged_crit_rating` 100000) wrote casters without the crit rating.
  A lane F single-caster diagnostic run (20261202-070055) read 60/60 Moon Arrow crits with the rating and 4/60
  without it.
- `hit_ratio` streams already re-applied the single caster to every stream after the call; procs and
  `stack_chance_rate` add nothing to the caster before the call.

## Options

- A: an opt-in entry key that re-applies `player_ratings` per stream. Needed only if a finished class's scenarios would
  change.
- B: `stream_scenario` copies the scenario's own caster to every stream (new id only), for every kind.

## Decision

- Option B. `stream_scenario` no longer takes the class file: each stream's player is the scenario's first player with
  the stream's caster id. The `hit_ratio` re-application after the call is dropped as redundant.
- A generation of every multi-stream behaviour and proc entry of every class file (classes 13 14 15 20 21 25 26 30
  31; classes 19 23 27 have none) before and after the change differs only in the 12 parts of Starcaller 560539
  `owl_rate` and the class 26 manifest. No finished class changes, so no opt-in key.

## Consequences

- Test (`kinds/test_flat_chance_rate.py`, `test_streams_keep_the_class_and_entry_ratings_on_every_caster`): an
  8-stream entry with `player_ratings` and a class file with `ratings` writes every stream caster with both ratings,
  each caster equal to the single-stream caster but for its id.
- Finished classes keep their snapshot digests. The Starcaller `owl_rate` parts change (players only) and need a new
  run if the entry stays in the class file.
- Documented in `apps/coa-gameplay-test/conformance/docs/kinds/flat_chance_rate.md`.
