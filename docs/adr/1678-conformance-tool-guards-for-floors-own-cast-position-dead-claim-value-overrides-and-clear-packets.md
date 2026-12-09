# 1678. Conformance tool guards for floors, own-cast position, the dead claim, value overrides and clear packets; a ratio band for taken_hit

- Status: accepted (provisional, renumbered by the integrator)
- Date: 2026-12-09
- Decided by: Chronomancer cycle 2 tool lane TG (mentor M-7-3 and M-7-4; review findings R4 I-1 to I-4, row 67)
- Builds on: ADR 1664, ADR 1672, ADR 1673, ADR 1674, ADR 1675

## Context

The delta review of the Chronomancer tool lanes found four latent holes in options added by this branch, none of which
changes a verdict today, and one tool limit that does reach a verdict:

- `before_at_least` (ADR 1673) replaces the before window by a floor, and nothing required the after window to end
  below it: `before_expected 5000, before_at_least 5000, expected 5500` passes an unchanged 5500 / 5500.
  `own_cast_position` (ADR 1664) checks that `expected` and `before_expected` are more than twice the tolerance apart
  but accepts options that widen a phase (`before_at_least`, `after_at_least`, `after_at_most`) or add a difference
  besides the own cast (`after_auras`, `phase_power`, `setup_only_before`).
- The `dead` claim of `peaceful_resurrect` (ADR 1672) relies on the ally still being dead after the in-combat arm and
  never read it; every other claim reads its own precondition.
- `script_hit` `value_overrides` (ADR 1675) is allowed outside `normalized_value`, where `rolled_values` reads the raw
  base points and silently drops the overrides.
- `cooldown_reset_rate` `clear_packets_per_reset` (ADR 1674) accepts any integer of at least 2, with no check of the
  DBC fact its justification rests on.
- `taken_hit` `damage_ratio` ignores `band_points`, so Hands of Time 524856 (`hands_decel_taken` -1.05%,
  `hands_accel_taken` +1.53%) is judged inside the default two-point band, which covers a bonus of 0.

## Decision

Each guard is a refusal at generation, with its own message. An entry valid today is unchanged.

- `before_at_least`: the after range must end below the floor, that is `expected` plus the tolerance, or
  `after_at_most` when `after_at_least` is set (no `after_at_most` leaves the range open and is refused).
- `own_cast_position`: refused with `before_at_least`, `after_at_least`, `after_at_most`, `after_auras`,
  `phase_power` and `setup_only_before`; later also `before_auras` (mirror of `after_auras`) and `expected_ratio`
  (the ratio judge reads its tolerance relatively, so the separation check is void there).
- `peaceful_resurrect`: `alive_fighting` 0 joins the readings of the `dead` claim (first in the list, so the claim's
  displayed value stays `alive_dead`); a raised ally alerts the claim.
- `script_hit`: `value_overrides` is refused without `normalized_value`.
- `cooldown_reset_rate`: `clear_packets_per_reset` is refused unless `reset_spell` has a non-zero Category in
  `Spell.dbc` and some `SPELL_EFFECT_ASCENSION_RESET_COOLDOWN` effect (195) of the DBC names `reset_spell` in its
  MiscValue with MiscValueB 1. An engine correction that sets MiscValueB (Pulverize Reset 802895) is not read: such an
  entry is refused until a key names it.
- `taken_hit`: an opt-in `ratio_band_points` (a number above 0 and below 2, `damage_ratio` only), passed to the model
  as the `band_points` of a `hit_ratio` entry. `band_points` on a `taken_hit` entry stays ignored.

## Consequences

- Hands of Time 524856 `hands_decel_taken` and `hands_accel_taken` rename their `band_points` 0.5 to
  `ratio_band_points` 0.5: the band no longer covers 0, so a no-op talent alerts. Their scenarios are unchanged; the
  manifest model of both gains `band_points`.
- Tinker 510176 `strength_taken` carries a `band_points` the tool ignores; it is not touched (observation for the
  owner).
- Class 22: the manifest model of Resynchronize 807949 `dead` gains the reading `alive_fighting`.
- No finished class uses any of the touched keys (`before_at_least`, `own_cast_position`, the `dead` claim,
  `value_overrides`, `clear_packets_per_reset`, `ratio_band_points`): their generated scenarios and manifests are
  byte-identical to origin/main.
- Not added: a refusal of any `event_interval_*` `metric_delta` whose after window overlaps its before window. It
  would refuse Chronomancer `gift_unmake_interval` and `gift_timerend_interval` before lot V2a corrects them, and the
  window of Bloodmage 704652 `channel_speed_1stack` touches the before window at one point.
