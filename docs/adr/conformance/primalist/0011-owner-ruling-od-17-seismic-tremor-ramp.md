# 0011. Owner ruling OD-17: Seismic Tremor periodic damage ramps up, total preserved

- Status: accepted (owner ruling OD-17 A, 2026-11-29; controller ruling OQ-6; provisional number, numbered at merge)
- Date: 2026-11-29

## Context

Seismic Tremor (680442 chain, rank 681114), "plus an additional $o2 over $d. Damage is dealt slowly at first, and
builds up over time": effect 1 is `SPELL_AURA_PERIODIC_DAMAGE`, amplitude 3000 ms, eight ticks over 24 s, every tick
equal (alert `681114 dot_ramp`). The tooltip gives no curve, and the combat-log archive has no Seismic Tremor event.
The owner chose a linear ramp that keeps the total (8 ticks: 0.30x to 1.70x). The controller generalised it to N
ticks (OQ-6) for a tick count changed by haste.

## Options

- Linear, total-preserving ramp. Chosen by the owner.
- Flat ticks and a text change. Rejected by the owner.

## Decision

New AuraScript `aura_ascension_seismic_tremor_ramp` (`AscensionPrimalistTremor.cpp`), bound to -680442 by
`rev_20261129_22_primalist_seismic_tremor_ramp.sql` next to `aura_ascension_earthshaker_periodic`. It keeps the flat
amount computed by `AuraEffect::CalculateAmount` and sets each tick's amount to flat x (0.30 + 1.40 x i / (N - 1)),
i the 0-based tick and N `AuraEffect::GetTotalTicks()`; N = 1 keeps 1.0x. The multipliers average 1.0, so `$o2` is
kept up to the rounding of each tick.

## Consequences

- Eight ticks deal 0.30, 0.50, ... 1.70 times the flat tick. A refresh restarts the ramp with the new amount.
- Tightening the `dot_ramp` conformance entry to the ruled curve is left to the class-end packet.
