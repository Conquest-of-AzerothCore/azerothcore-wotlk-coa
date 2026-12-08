# ADR 1664 — A token can multiply points by another spell's tick count

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer mentor ruling M-5-14 item 4 (lane T, lot C gap 5); shared tool change under O-12
- **Extends:** ADR 1248 (`per_tick_foreign_totals`)

## Context

- Shock 504634 (claim 337): "plus an additional ${($560336d*1000/$560336T1)*($707058m1)}% of the initial damage over
  $560336d." The token is the 10% per tick of 707058 effect 0 (aura 354, BasePoints 9) times the 2 ticks of the Shock
  DoT 560336 effect 0 (amplitude 500 ms). The value probe reads 707058 effect 0 (10) against the token (20) and the
  C0 verdict alerts. `per_tick_foreign_totals` does not apply: 707058 effect 0 is not a periodic effect, the ticks
  belong to another spell. The behaviour is proven separately (`504634 dot_share`, 0.2023 / 0.2026, lot C p20).

## Considered options

1. Drop the data label (proposed by lot C, held by the mentor for lane T).
2. A class-file key that names the spell whose ticks multiply the points. Chosen.

## Decision

- `per_tick_count_products`: `{spell, effect, ticks_spell, ticks_effect, reason}`. For a listed foreign token, the
  value scenario reads `spell_effect_value` of `spell` effect `effect` once; the expectation's model carries
  `ticks` = duration / amplitude of `ticks_spell` effect `ticks_effect` (`per_tick_ticks`), and `compare` judges it
  with the existing per-tick path (token divided by the ticks, band divided too). Generation stops when the token
  does not name `$<ticks_spell>d`, `$<ticks_spell>T<ticks_effect + 1>` and `$<spell>m|s<effect + 1>`, when the token
  has a periodic probe reason, or when a listing repeats.

## Consequences

- Opt-in: a class file without the key generates the same scenarios and models. Runemaster and Starcaller regenerate
  byte-identical.
- Stormbringer: `504634 effect_value 707058e0 #1` reads 10 against 20 / 2 ticks, ok in both runs (lane T tb04).
- Lot C gap 6 (Overload Mechanical 707365, `aura_duration_ms #0` read before its Speed 33 missile lands) needs no
  tool change: the existing class-file flag `missile_wait_at_dummy` (ADR 1333) adds the 652 ms `missile travel` wait;
  in Stormbringer it changes only the 707365 value scenario (read 39438 against 40000, ok in both runs).
- Test: `test_values.py` `PerTickCountProductTest`. Doc: `docs/value-scenarios.md`.
