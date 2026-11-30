# 1380. A flat chance trial can be a creature's melee count

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 1012](1012-a-flat-chance-rate-is-counted-over-its-own-trials.md) (flat chance rate)

## Context

Ranger Pecking 570737 (claim 141) and Gutpiercer 573059 (claim 152) roll a chance per War Falcon hit: Pecking's
`spell_proc` row (`rev_20260921_40_ranger_dead_procs.sql`) procs on the falcon's done melee auto attack, HitMask 0
(the done default: normal, critical, absorb). `flat_chance_rate` trials were only the caster's spell damage, heal and
cast counts and an owned creature's spell casts, so a falcon swing could not be a trial (ranger lx). The harness
already records each creature's melee outcomes from the attacker state updates the caster sees
(`CoAGameplayTest.cpp` `meleeOutcomesByAttacker`) and reads them by entry: `pet_melee_hits` (crits, glancing and
plain hits) and `pet_melee_swings` (every swing). No harness change.

## Decision

- `flat_chance_rate` accepts `pet_melee_hits` and `pet_melee_swings` as `trial` metrics, read by `entry` alone with no
  `spell` (`ENTRY_ONLY_METRICS`, with `owned_creature_summon_count`), and treated as owned metrics, so an `unlearned`
  creature `entry` override applies to them as to `owned_creature_spell_cast_count`.
- The evidence metric stays `flat_chance_rate` (an event count): the trial read needs no evidence row.
- The procs minion route (`procs.py`) is unchanged: it summons once per part, while `flat_chance_rate` can recast a
  summon in its `setup` every cycle, which a 12-second falcon needs.

## Consequences

- Entries that do not name these trials generate as before: classes 13, 14, 15, 19 (and 19 with `--stack`), 23, 25
  and 27 regenerate byte-identically (`diff -rq`, tool15). The refusal of a summon count with a spell now names the
  metric.
- Tests (`kinds/test_flat_chance_rate.py`): both metrics read by entry without a spell at every arm read; a spell,
  a missing entry or another pet melee metric refused; the stated rate passes; mutant: a proc rolled at about twice
  the chance per hit alerts.
- Ranger tool15 prove-02 (temporary entry `flow/tool15/entries-pecking-hits.json`, pilot, two runs): Falcon Diving
  807119 in the setup every 13-second cycle, Quick Shot 572732 at the dummy, reads per cycle inside the 12000 ms falcon
  life. Unlearned 0 of 55 and 0 of 57 hits; treatment 87 of 335 (0.260) and 85 of 337 (0.252) falcon hits cast
  Pecking 570749 (`measured`, pilot size). The arm start read needs a present falcon (`owned_creature_spell_cast_count`
  refuses otherwise), hence per-cycle reads after the summon.
