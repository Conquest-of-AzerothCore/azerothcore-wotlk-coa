# ADR 1673 — A counts arm can band the sum over its trials

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-D item 3 (mentor M-13-1, claim 371); shared tool change under O-12
- **Extends:** ADR 1262 (`taken_hit` `counts` judge)

## Context

- Stormcloak 804833, claim 371 "all attacks against you to have a $h% chance to deal half damage": each hit rolls
  once at 50% (`aura_ascension_stormcloak`). The aura lasts 15 s and `set_aura` does not renew it, so a trial holds at
  most 44 strikes and the arm `bands` judge each trial alone (K 10 to 34 of 44): a chance of 40% or 60% would pass.
- The pooled total over many trials is the sharp test: 25 trials of 44 strikes (1100 strikes) put the 99.9% band
  at about 5 points (mentor M-13-1, arithmetic).

## Considered options

1. Keep the per-trial `bands`: coarse by construction.
2. A new judge for pooled trials: duplicates the counts judge.
3. An arm `sum_bands` on the counts judge: the same shape as `bands`, applied to the sum of the delta over the arm's
   judged trials. Chosen.

## Decision

- `sum_bands: {name: [low, high]}` in a `taken_hit` arm of the counts judge. After the per-trial checks, the verdict
  sums each named delta over the judged trials of that arm (trials not judged are left out) and compares the total
  with the edges inclusive; a total outside is an alert naming the arm, read, total and judged trial count.
- Refused: a reversed band, a read the arm counts exactly, an unknown read, a state read, any other judge.

## Consequences

- Absent key: unchanged model and verdict. Runemaster and Starcaller regenerate byte-identical.
- Test: `test_taken_hit_counts.py`. Doc: `docs/behaviour-scenarios.md` (counts judge).
- The edges of a sum band are the author's; lot C pass 5 sizes them for 371 with 25 trials of 44.
