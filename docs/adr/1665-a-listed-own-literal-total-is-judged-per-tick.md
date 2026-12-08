# 1665. A listed own literal total is judged per tick

- Status: proposed (provisional number, numbered at merge)
- Date: 2026-12-08
- Decided by: mentor ruling M-2j-1 (Pyromancer conformance)
- Builds on: ADR 1248

## Context

The corrected client text of Ignite (800791, 502020-502031) shows `${$m1*7+$spfi*0.09*7}`: a seven-tick total with
the tick count written as a literal. `period_reading` scales the duration and the amplitude; a literal does not move,
so the token reads as per tick and the `aura_amount` check compared the total with one tick (800791: 20 against 140),
25 false alerts. `per_tick_foreign_totals` (ADR 1248) covers foreign tokens whose total follows the duration.

## Options

1. Reuse an existing class-file key: none fits; each would state something false about the effect.
2. Rewrite the text with `$d` and `$T1` or `$o1`: re-opens a text the owner validated, and the own-total route is a
   hit scenario, `unmodelled` for Ignite's rolled ranks, so the checks would disappear.
3. Opt-in class-file key for an own literal total, judged per tick.

## Decision

Option 3. `per_tick_literal_totals` (`{spell, effect, reason}`) lists own effects. Their `effect_value` and
`aura_amount` expectations keep label, steps and check; the model adds `ticks` (duration over amplitude) and
`compare` expects the token divided by it, as in ADR 1248. Generation stops unless the entry is well formed and
unique, the effect is a ticking aura with at least two whole ticks, a token of the rank shows it, that token has no
periodic route of its own, and removing its `*<ticks>` factors reads its value divided by `ticks`.

## Consequences

- No check is closed or skipped: a wrong tick count or a read of the whole total still alerts.
- The general 5 % tolerance applies to the per-tick value as to any other value.
- No finished class lists the key; their generation is unchanged.
- Pyromancer lists effect 0 of the thirteen Ignite ranks.
