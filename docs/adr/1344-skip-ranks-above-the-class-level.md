# 1344. Value scenarios skip ranks learned above the class level when `skip_ranks_above_level` is set

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-32 (level policy), G-33 (realm cap 60); Ranger c1 triage group J

## Context

`conformance.add_values` writes a value scenario for every rank of a spell's progression chain
(`ClassSpell.ranks`), including ranks whose `AscensionSpellProgressionData.h` `required_level` exceeds the class
file's `level` (60). A level-60 player never learns them (G-32, G-33). For an aura cast on the caster's raid, the
engine downranks at application: `Spell.cpp` calls `SpellInfo::GetAuraRankForLevel`, which keeps the highest rank
with `SpellLevel <= target level + 10`. Ranger Battle Screech 567235 and 567236 (learned at 76 and 80) therefore
read `aura_present 0` (4 alerts, triage group J). 20 Ranger ranks are above 60; every finished class has some too
(13: 12, 14: 5, 15: 9, 19: 4, 23: 10, 25: 9, 27: 4), so an unconditional change rewrites their snapshot digests.

## Options

- Skip above-level ranks for every class: rejected, it changes the scenarios of the seven finished classes.
- An `unmodelled` row per above-level rank: rejected, the rank is not a gap, it is out of the level policy.
- Opt-in class-file boolean `skip_ranks_above_level`. Chosen, following ADR 1316's `honour_min_range`.

## Decision

- `classes.ranks_above_level(dbc_dir, class_id, header, level)` returns the progression ranks (header and
  triggered chains, as `class_spells`) whose `required_level` exceeds `level`.
- `generate` passes that set to `add_values` when the class file sets `"skip_ranks_above_level": true`
  (`values.skip_ranks_above_level`, shared boolean reader `values.class_flag`); `add_values` skips those ranks. The
  first rank of a chain always stays. Hit, passive, proc, trigger and behaviour scenarios already use the
  level-capped `max_rank` and are unchanged.

## Consequences

- Ranger sets the flag: 20 above-60 ranks leave the value set (the 4 J alerts on 567235/567236 and the other
  above-60 alerting ranks the triage lists under J: 501722, 501723, 503104, 503105, 572579, 575837, 582531, 802398,
  806925). No ledger label names an above-60 rank (checked on `ranger_clauses.json`).
- Finished classes regenerate byte-identical (no flag).
- Tests: `test_classes.py`
  `FixtureClassSpellTest.test_ranks_above_level_are_the_progression_ranks_learned_past_the_character_level`,
  `test_values.RangerToolFlagsTest` (non-boolean refused; Templar fixture generation with and without the flag).
- No new check or metric, so no evidence row. Mutant: the pre-extension alerts of the baseline run 20261127-161254
  (Ranger c0b, build 1c5cf3880b, Spell.dbc 4e4ed9ba): `567235` and `567236 aura_amount e0 #1` / `aura_duration_ms #2`
  read `aura_present 0` (4 alerts), which the flag removes from the generated set.
