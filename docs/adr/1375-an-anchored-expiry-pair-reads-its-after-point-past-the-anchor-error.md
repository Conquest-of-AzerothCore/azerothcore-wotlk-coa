# 1375. An anchored expiry pair reads its after point past the anchor error

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 0880](0880-a-travelling-aura-is-read-after-it-lands.md) (a travelling aura is read after it lands)

## Context

Ranger Toxic Dart 807330 (claim 409) silences for `$807821d`, 2500 ms. The silence travels (Speed 40), so the entry sets
`read_after_ms` and the expiry arm is timed from the poll that first sees it, at the 10% shift (D-200) with one poll
period (25 ms) of anchor error added to both sides. `expiry.margins_of(2500, [], 0.10, 25)` placed the readings 126 ms
before and 49 ms after the end. Both runs of the Ranger lot C proof read the bracket (aura present up to 2474 ms,
absent from 2524 ms after the effect began) and judged it `unmeasured`: the judge needs the after reading at or past
`E + 25` (the server may keep an aura one step past its end), and the lower bound is `E + after - anchor error`, which is
2524 at an after margin of 49. The margin was capped by a conservative bound (`AFTER_SLACK_STEPS` 7, which leaves two
steps of spare room), below the floor `25 + anchor error` the judge needs, so no outcome of the run could reach `ok`.

## Decision

- When an arm states an anchor error and the conservative after margin is below `25 ms + anchor error`,
  `expiry.anchored_after` places it midway between that floor and the tight upper bound, `shift - (steps after the
  applied poll + 5) x 25 ms - anchor error - 1` (the pair's four steps and the poll slack, which is what the judge adds
  to `after_high`). No room between the two: `NotModelled`, as before.
- Toxic Dart's arm is read 126 ms before and 74 ms after the end: the after reading lies between 2549 and 2724 ms past
  the effect's start, inside the 2750 ms an end 10% off would reach.
- The judge, the 10% share, the anchor error and every arm whose conservative margin already clears the floor are
  unchanged (Chains of Darkness 680521 keeps 126 / 99).

## Consequences

- An arm with an anchor error and an after margin under 50 ms could never be judged `ok` (its lower bound was always
  below `E + 25`); it is now either placed where it can be, or refused at generation.
- Tests: `test_expiry.py` (margins 126 / 74, an unchanged 126 / 99, a refused 1000 ms end, Toxic Dart read `ok` after any
  flight and `alert` 10% off, and a mutant with the old 49 ms after read that must read `unmeasured` by one millisecond).
- Ranger tool14 prove-01 (`807330`, two runs, no flip): `807330 behaviour_expiry silence` `ok` in both runs, aura read 1
  between 2349 and 2474 ms after the effect began and 0 between 2549 and 2724 ms, so an end at or before 2349 ms or
  after 2724 ms is excluded (stated 2500 ms; an end 5% off, 2375 or 2625 ms, is not excluded).
- Generation of the finished classes 13, 14, 15, 19 (and 19 with `--stack`), 23, 25 and 27 is byte-identical before and
  after (`diff -rq`, tool14 notes): none has an anchor-error arm whose conservative after margin was under 50 ms.
