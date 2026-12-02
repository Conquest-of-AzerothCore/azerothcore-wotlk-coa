# ADR 1459 — Spell extremum reads are event evidence

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- Aspect of the Stars 803888 (Starcaller) has two `metric_delta` entries, `strike_damage` and `strike_damage_ap`, that
  swing once with `attack_swings: 1` and read the `spell_damage_total` of the strike 800507. The generator stops the
  attack after one reference swing interval, which is also when the second swing falls due, so a loaded or accelerated
  server lands one, two or three strikes and the total reads 162 against 108.49 (mentor decision M9-6).
- Each strike is deterministic in these entries (no die after the base value, crits held off, resists removed), so
  the largest strike is the value the tooltip states, however many strikes land.
- The harness already reads `spell_damage_min`, `spell_damage_max`, `spell_heal_min` and `spell_heal_max` (0 before
  any event), but `coverage.METRIC_EVIDENCE` had no class for them, so a verdict on them could not prove a clause.

## Decision

- The four extremum metrics join the `EVENT` class: like the totals and counts, they are reads of landed hits.
- No generator or judge change: a `metric_delta` entry may already name them as its metric. The harness still refuses
  them against a snapshot (`relative_to` / `ratio_to`).

## Consequences

- An entry whose hits are deterministic can judge one hit by its maximum instead of the sum of an uncertain number of
  hits. A hit with a die roll still needs a mean (the maximum of several rolls is biased high).
- No finished class names these metrics, so their scenarios, verdicts and coverage are unchanged.
- Tests: `test_spell_extremum_evidence` (registered in `test_behaviours.py`): the class of the four metrics, a judged
  803888 strike that stays `ok` for one to three strikes, the same strikes alerting under `spell_damage_total`, and a
  missing or weaker strike alerting.
