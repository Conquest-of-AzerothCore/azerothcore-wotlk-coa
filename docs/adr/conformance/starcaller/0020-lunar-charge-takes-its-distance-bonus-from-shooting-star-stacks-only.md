# 0020. Lunar Charge takes its distance bonus from Shooting Star stacks only

- Status: accepted (owner ruling Starcaller Q-sc-6, 2026-12-02)
- Date: 2026-12-02

## Context

Lunar Charge `680215` reads "... to deal ... Arcane damage, increased based on distance travelled." The DBC carries
the distance clause: Shooting Star `502297` triggers `804996` every 200 ms, and each `804996` stack adds 15% to the
damage of `805006` (Effect[1] ADD_PCT_MODIFIER, StackAmount 120). The class code also multiplied `805006` Effect[0]
by 1 + the 2D distance moved during the sprint / 100 (at most 50 yd), a factor with no DBC or text source.

A lane F pair on the pre-fix build (Warden, 20000 spell power, 100 stacks of `804996`, a 20 yd move before the
releasing Starsunder) read 117600 and 117808, about x1.185 over the distance 0 value of lot W (99344 / 99520).

## Options

- Keep both bonuses.
- Keep the DBC stacks only (owner card Q-sc-6, option A).

## Decision

The owner chose A on 2026-12-02. The distance multiplier and its state (`chargeDistance`, `chargeX`, `chargeY`) are
removed; the charge keeps `chargeAura` and `chargeReady`.

## Consequences

- `805006` grows with the `804996` stacks only: 1 + 0.15 per stack.
- Regression: class-file behaviours `680215 behaviour_metric_delta charge_distance_20` (the distance 0 value after a
  20 yd move) and `charge_distance_20_stacks` (100 stacks after the hit), with the existing `charge_stacks_*`
  entries.
