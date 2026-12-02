# ADR 1457 — Cast time cut reads the cast end by polls

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- Lunar Swiftness 503779 (Starcaller row 39): "Moon Arrow now reduces the cast time of the next Hand of Elune within
  $503780d by $503780s%, stacking $503780u times." 503780 is SPELLMOD_CASTING_TIME -20%; Hand of Elune 801990 casts
  in 2000 ms.
- Lot P read `event_first_ms` of the Hand of Elune heal `since_spell` 801990 and got 0 ms in both arms. The harness
  stamps a spell cast when it sees `SMSG_SPELL_GO` (`CoAGameplayTest.cpp` `ObserveSpellCasts`), so that stamp is the
  cast end and cannot show a cast time. A `SMSG_SPELL_START` stamp would be harness C++ (G-39).
- `pushback_reduction` (ADR 0543) already brackets a cast end with a game-time stamp before the cast and
  millisecond polls of the caster's `casting` state.

## Decision

- A new kind `cast_time_cut` casts `cast_spell` `repeats` times in a control arm and in a treatment arm (learns,
  real prior casts and auras, at least one), stamps each start and polls `casting` with game time over a window per
  arm. The judge takes the mean bracket middles and the cut `(1 - treatment / control) x 100` with its 99% interval
  against `expected_pct` within the G-19 band. A cast that leaves its window open on one side bounds its arm mean;
  the cut range is `alert` when wholly outside the band, else `unmeasured`, so a server with no cut alerts instead of
  reading unmeasured.
- It reuses `pushback_end_bracket`. The metric `cast_time_casting` is state evidence; the contrast is `learned` with
  `treatment_learn`, else `condition`.
- Refused: an instant cast spell, a cut outside (0, 100), one repeat, an empty treatment, a target other than the
  caster or the dummy, a window that misses the expected end.

## Consequences

- No harness change. A new kind adds nothing to existing entries; the source stage regenerates the finished classes
  against their digests.
- The polls cost about three steps per millisecond of window, so windows stay a few hundred ms wide.
- Tests: `kinds/test_cast_time_cut.CastTimeCutTests`.
