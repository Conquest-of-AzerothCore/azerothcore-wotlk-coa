# 0008. Spell crit reads prove "critically strike" and "critically struck" wording

- Status: accepted (mentor M-7-1b, 2026-12-04)
- Date: 2026-12-04

## Context

`coverage.py` labels a `behaviour_metric_delta` as behaviour for a readback metric only when the claim words match
`STATE_PROMISES[metric]`. The entries of `spell_done_crit_chance`, `spell_done_crit_chance_scripted` and
`spell_taken_crit_chance` matched `CRIT_WORDS` (`critical strike chance|chance to critically`) alone. Two Guardian
claims state the same quantity in other words: Legion Commander `704535` "guarantees them to critically strike"
(claim 194, `lc_crit`) and Field Commander `705320` "to be critically struck by $s1%" (claim 208, `supremacy_crit`).
Both labels are ok in the learned contrast, and both were counted as data only because of the wording.
`melee_crit_chance_refreshed` and `melee_crit_taken_chance` already add `|critically strike`.

## Options

- Extend `CRIT_WORDS`: reaches the other metrics that use it (`melee_crit_chance`, `ranged_taken_crit_chance`, `spell_crit_chance`, the owned creature and `melee_crit_chance_against` reads), more than the two claims need.
- Extend the three spell crit metrics only, with the wording the two claims use.

## Decision

The three spell crit metrics (`spell_done_crit_chance`, `spell_done_crit_chance_scripted`,
`spell_taken_crit_chance`) match `CRIT_WORDS|critically str(?:ike|uck)`. The scripted metric is kept equal to the done
metric, as `test_coverage.py` asserts. `CRIT_WORDS` is unchanged.

## Consequences

- Re-audit of the finished classes: `clause_coverage` of the 11 count-of-record generations of
  `coa-conformance-records/records.json` (cultist, felsworn, necromancer, primalist, ranger, reaper, sun_cleric,
  templar all and stack, witch_doctor, witch_hunter) with the old and the new words: 0 claims change evidence (the
  behaviour counts are identical). Venomancer and Knight of Xoroth have no count of record and were not re-audited.
- Guardian: claims 194 and 208 move from data to behaviour through their existing ok labels. Claim 194 keeps
  `lc_damage` as a readback: the crit part is measured, the damage part is not.
- Regression: `test_coverage.py` `test_a_crit_read_proves_a_critically_strike_or_struck_wording`.
