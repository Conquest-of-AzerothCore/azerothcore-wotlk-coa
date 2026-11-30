# 1372. hit_ratio: a pilot pooled over parts and treatment aura amount reads

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 0125](0125-percent-bonus-band-and-hit-ratio-with-power.md) (the 20-trial pilot) and
  [ADR 0195](0195-pool-hit-ratio-parts-and-judge-rates-in-points.md) (pooled parts)

## Context

Ranger Guidance 532261 (claim 97) gives +1% Physical damage per live War Falcon or Dragonhawk. Its valid design casts
a real Horn of War 800086 before every Quick Shot 572732 and waits until the previous Dragonhawk 52393 (15 s) is gone,
so a trial lasts about 14 s. The judged runs pool parts (ADR 0195), but the prove pilot generates every `hit_ratio`
label at 20 trials in one scenario, and 20 such trials per arm exceed one scenario's 600 s: the pilot refused at
generate (`NotModelled`, "at most 19 trials fit", Ranger s4a prove-10 and prove-13). Mentor decision M-r17-1 calls the
refusal a tool gap and asks for the pilot to pool its 20 trials over parts, keeping ADR 0125's 20 trials, and for a
read showing that exactly one Dragonhawk is counted at the treatment trials (the earlier warmup design measured an arm
whose cause was absent from about 94% of the trials).

## Decision

- `conformance.pooled_pilot_sizes` sizes each pilot label with `behaviours.pooled_pilot_size`: the label's one-trial
  scenario gives its `trial_limit`; 20 trials that fit stay one scenario of 20 (unchanged); otherwise the pilot takes
  ceil(20 / limit) parts of ceil(20 / parts) trials, pooled by the existing hit_ratio judge. `sized_behaviour` takes a
  `{trials, parts}` size for such a label. The judged runs keep the entry's own parts, with the pilot's size capped at
  `trial_limit` per part as before.
- Opt-in `treatment_amounts: [[spell, effect, amount], ...]` on `hit_ratio`: the caster's `aura_amount` of each is read
  before every treatment observed cast (after the arm's casts and lead wait). The judge requires every read of every
  part to equal its amount; otherwise the verdict is `unmeasured` ("the treatment cause was absent"), never ok or
  alert. When they hold, the explanation says so with the read count. Refused with swings or a rate.

## Consequences

- Ranger tool13 prove-03 (Guidance, a Horn before every Quick Shot, 4 parts, two runs): the pilot ran 2 parts of 10
  trials (20 per arm, the cause held at all 20 reads) and sized 18 trials per part (capped); the judged runs read
  +0.76% and +1.39% (72 trials per arm, the cause held at all 72 reads), `insufficient_trials` at that size
  (116 and 156 trials per arm needed), so claim 97 needs about nine parts or more.
- No generation without `--behaviour` or without the field changes: every finished class regenerates byte-identical
  (generation before and after, `diff -rq`, tool13 notes). A pilot that fitted before keeps its 20 trials in one
  scenario.
- Tests: `test_hit_ratio_pooled_pilot.py` (a fitting pilot unchanged, a long-trial pilot split into fitting parts of at
  least 20 trials in all, the prove sizing per label, the reads before each treatment cast and none in the control,
  the field refused outside its shape, pooled parts judged with the cause held, a mutant stated at +5% alerting on the
  same hits, seeded absent or missing amounts not judged).
