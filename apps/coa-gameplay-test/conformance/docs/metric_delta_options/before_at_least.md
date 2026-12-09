# Before at least (`metric_delta` `before_at_least`, ADR 1698, provisional)

`before_at_least` is a number at or below `before_expected` and judges the before reading as at least that value
instead of equal to `before_expected`, the mirror of `after_at_least` (ADR 0174). It is refused with `expected_gain`
or `expected_ratio`, which already judge the before reading as a floor, and when it is above `before_expected`. The
contract states the floor and the verdict reads `expected at least N`. The after reading must lie below the floor
(ADR 1703, provisional): `expected` plus the tolerance, or `after_at_most` when `after_at_least` is set, is refused at
or above it, since one reading would then pass in both phases. Absent, the scenario and the judge are unchanged.

Chronomancer: Resynchronization 561310 `resync_no_regen` (row 95): the caster at 5000 of 10000 health regenerates
without 561388, by an amount the tooltip does not state, so the before reading is a floor of 5001; with 561388 held it
stays at 5000.
