# ADR 1468 — A peaceful resurrect aura claim judges its remaining duration

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Starcaller tool lane T8 (T8-1, row 378); shared tool change under O-12
- **Amends:** ADR 1446 (peaceful resurrect reads the aura on the revived ally)

## Context

- Celestial Awakening 803617, row 378: "The target gains $s2% increased Mana regeneration for $d." The `aura` claim
  (ADR 1446) proves the aura and its amount (200 against 200, lot X pass 3, pair k1) but not `$d`, 10000 ms
  (`DurationIndex` 1). The value label `803617 aura_duration_ms #2` reads a dead ally that never accepted the offer
  and is `unmodelled`, so the row stays unproven.
- The aura may start at the cast's hit or at the acceptance; no run has separated the two. The cast lasts 8000 ms
  and the acceptance settles for 1000 ms, so a window from the cast step alone would be wider than the duration.
- Only Starcaller lists the `aura` claim; no finished class uses it.

## Options

- A: a presence pair (aura present before `$d`, gone after) in the kind. Its reads must bracket an unknown start
  between the cast's end and the acceptance, and it makes every aura entry wait the whole duration.
- B: read `aura_duration_ms` on the ally right after the amount and judge it within the elapsed-time window the
  value scenarios use (`compare.elapsed_bound`), measured from the end of the cast.

## Decision

- Option B. With the `aura` claim the scenario adds the read `<spell> peaceful_resurrect <suffix>
  aura_duration_peaceful` (`aura_duration_ms` of the spell on the ally, from the caster) right after
  `aura_amount_peaceful`. The claim's model carries `duration_check` {`label`, `duration_ms` (SpellDuration.dbc),
  `cast_time_ms` (the spell's cast time)}.
- The claim passes only when every exact reading holds and
  `duration_ms - (elapsed_bound - cast_time_ms) <= measured <= duration_ms`; `elapsed_bound` sums each step's
  `elapsed_ms` plus `max_step_ms` from the cast step to the read. Without step timing the claim stays alert.
- A spell without a fixed SpellDuration.dbc duration (per-level, none, permanent) is refused at generation.

## Consequences

- Excluded interval for 803617 at a 50 ms step (seeded): remaining durations above 10000 ms or below 10000 ms less
  about 2 s (the 500 ms gate, the 1000 ms settle and the per-step bound) alert; 5000 ms, 0 (aura gone) and -1
  (permanent) alert. A server whose duration is off by less than that window passes: the bound is the one the value
  scenarios' `aura_duration_ms` checks use, not the 5% expiry pair.
- A cast shortened by haste starts the aura earlier than the DBC cast time says and reads below the window: it
  alerts, it cannot pass falsely.
- Entries without the claim generate byte-identical (all finished classes); 803617's scenario gains one read and its
  contract one sentence.
- The ledger can drop the `unmodelled` `803617 aura_duration_ms #2` label of row 378 with this claim as its reason.
- Tests: `kinds/test_peaceful_resurrect.PeacefulResurrectAuraTests`.
