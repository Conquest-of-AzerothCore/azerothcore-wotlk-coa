# ADR 1452 — Dispel count groups the ally for a party or raid dispel

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- Prayer of Elune 575334 (Starcaller): "...and dispel $s2 harmful magic effect from them." Its heal (Effect[0]) and
  dispel (Effect[1], SPELL_EFFECT_DISPEL 38) both target TARGET_UNIT_CASTER_AREA_RAID 56, whose TARGET_CHECK_RAID keeps
  only units in the caster's raid or party (`Spell.cpp` `IsInRaidWith`).
- The `dispel_count` scenario never grouped the ally, so the Prayer never reached it. Its `cast` and `without` /
  `learned` arms still read one removal per cast: Hammer of Justice 853 (SpellDuration 3000 ms) expired inside the
  cast arms' window (3600 ms cast waits plus 2600 ms), while the `no_cast` arm waited only 2600 ms and read 0. The
  `575334 prayer_dispel` verdict was a false pass (mentor decision M8-4).

## Decision

- When an effect 38 of `cast_spell` has a party or raid implicit target (4, 20, 33, 34, 35, 37, 56, 57, 58, 61), the
  scenario groups the ally with the caster (the existing harness `group` action) before any fixture is set. An
  optional `group: true` groups for a dispel the tool cannot see (a triggered one); `group: false` is refused for a
  party or raid dispel.
- Opt-in `matched_wait: true` makes a no-cast arm wait the cast arm's cast waits plus `wait_ms`.
- Every entry is refused when a fixture's SpellDuration is not longer than the longest arm's read window plus 500 ms;
  an unlimited duration passes.
- The contract states the grouping and the matched wait. Labels, readings and the judge are unchanged.

## Consequences

- No harness change. No finished class casts a party or raid dispel in a `dispel_count` entry (all cast spells use
  TARGET_UNIT_TARGET_ALLY 21 or reach the dispel through another spell), and none carries a fixture inside its window,
  so the finished classes generate unchanged; the source stage regenerates them against their digests.
- Lot P rebuilds `575334 prayer_dispel` and `704745 extra_dispel` with a magic fixture that outlasts the window.
- Tests: `test_dispel_count_group.DispelCountGroupTests` (the group step before the fixtures, a single-target dispel
  ungrouped unless asked, the 853 fixture refused, matched waits, refusals, a cast arm that removed nothing alerts).
