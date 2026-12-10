# 0021. Stormbringer owner rulings Q-sb-1 to Q-sb-13 and owner rules O-a to O-g

- Status: accepted (owner answers of 2026-12-07 and 2026-12-08 on the Stormbringer question page)
- Date: 2026-12-08
- Decided by: the owner, during the Stormbringer (class 16) conformance pass

## Context

The Stormbringer pass met thirteen points that the rules in `docs/coa/class-conformance.md` and
`docs/coa/class-conformance-rulings.md` do not decide: a rank outside its chain, spell-power coefficients the data
lacks, a cast time and damage scaling that no field carries, two-school terms, modifier masks the text widens, three
signs or values where the DBC and the tooltip disagree, an engine clamp against the text, and two live-log reads. Each
was put to the owner as a card (tooltip, server measurement, live evidence, options, recommendation) on an artifact
page. The cards and answers are plan files (`.agents/plans/stormbringer-conformance/questions/cards-m*.json`,
`decisions.md` entries O-a to O-g), which are gitignored; this ADR is their durable record. The expected-value order
applied throughout is the owner rule of 2026-11-30: live logs, then DBC values, then tooltip text
([Reaper ADR 0029](../reaper/0029-trust-order-live-logs-then-dbc-then-tooltip.md)).

## Decision

### Cards

| Card | Question | Answer | Effect | Fix, ADR |
|---|---|---|---|---|
| Q-sb-1 | Storm Alert Rank 3 `707906` is learned at level 56 but not chained to ranks 1 and 2 | A, chain it | progression row `{16, 707044, 707906, 56}` and a `spell_ranks` row; `audit-extra` `unchained=0` | F-10 |
| Q-sb-2 | Volt: 2 or 5 Static per tick? | A, keep 2 | none | none |
| Q-sb-3 | SQL giving the class spells their spell-power share? | A, authorized, tooltip coefficients | `spell_bonus_data` rows in `rev_20261207_05` | F-2, F-19, F-24, F-27, F-28 |
| Q-sb-4 | Arm of Thorim: how much does Static lengthen the cast and raise the damage? | B, set from the logs (hypothesis) | cast 1.0 s at Static 0 to 3.0 s at 100 (+0.02 s per Static), damage up to +12% at 100, linear | F-4, F-4b, [ADR 0003](0003-arm-of-thorim-static-scaling.md) |
| Q-sb-5 | Brine, Torrential Wrath, Deluge: how do they get their two-school spell power? | A, the text formula in class C++ | Frost coefficient when Frost spell power is strictly higher, else Nature | F-7, F-20, [ADR 0004](0004-water-spells-higher-school-spell-power.md), [ADR 0008](0008-two-school-term-for-triggered-hits.md) |
| Q-sb-6 | Does Brine take the talents that modify Shock? | A, follow the text | the seven Shock-only talents also mask Brine | F-8, [ADR 0005](0005-brine-takes-shock-modifiers.md) |
| Q-sb-7 | Electrocutioner and Lightning Rod: how does the chance rise with Static? | A, follow the DBC modifier | base chance x (1 + 5% per Static) | F-13, [ADR 0006](0006-static-scales-talent-chances-by-its-modifier.md) |
| Q-sb-8 | Shocking Aegis: is the holder crit less or more often? | A, follow the text: -5 points | Effect[1] sign inverted | F-14, [ADR 0007](0007-shocking-aegis-lowers-crit-taken.md) |
| Q-sb-9 | Tome of Lightning: do interrupts last 20% or 25% less? | B, keep -20% for silences and interrupts | none (the merged #6803 state, like the text) | F-16 cancelled |
| Q-sb-10 | Never Strikes Twice?: does the second strike fire above 35% health? | A, always, identical to the first | second strike also after Electrocutioner, with Fast as Lightning's +20% | F-15, [ADR 0015](0015-never-strikes-twice-after-electrocutioner.md) |
| Q-sb-11 | Thunder Fist: which spell-power share? | B, 0.3 now (log read of one player) | `spell_bonus_data` row for `800020` | F-23 |
| Q-sb-12 | Flurry: does the curse raise or lower the Magic damage its target takes? | A, follow the text: +2% | Effect[1] of `807464` reads +2 | F-34, [ADR 0018](0018-flurry-curse-raises-magic-damage-taken.md) |
| Q-sb-13 | Storm Barrier: do all ranged attacks miss during Lightning Cage, or 60% of them? | A, follow the text and the DBC: all miss | the 60% miss clamp no longer limits Lightning Cage's aura at -100 | F-35, [ADR 0017](0017-storm-barrier-makes-ranged-attacks-miss.md) |

### Owner exceptions to the DBC-before-text rule

The owner chose the tooltip over the DBC in four cases. Each is recorded as an exception, not a precedent for other
classes:

- Q-sb-6 A: Brine takes seven modifiers whose DBC class masks name Shock only.
- Q-sb-8 A: Shocking Aegis `680316` Effect[1] is +5 crit taken in the DBC; the server applies -5.
- Q-sb-9 B: Tome of Lightning keeps -20% for interrupts where its DBC Effect[2] holds -25%.
- Q-sb-12 A: the Flurry curse `807464` Effect[1] is -2% Magic damage taken in the DBC; the server applies +2%.

### Values read from live logs

Q-sb-4 B and Q-sb-11 B set amounts that no DBC field or tooltip number carries. They come from reads of archived live
combat logs and are hypotheses chosen by the owner; ADR 0003 and the PR say so.

### Owner rules of the pass

- O-a (2026-12-07): the class ends with no unproven claim and no claim proven by data alone; a status 3 candidate
  needs two failed designs shown to the owner.
- O-b, O-c, O-d, O-f: the card answers above (2026-12-07 21:25, 22:11; 2026-12-08 06:45, 09:05 UTC).
- O-e (2026-12-08): at class end, no complete rerun of the finished classes. Only targeted reruns of what the branch
  reaches (the Witch Doctor Slither entries for the `Unit.cpp` change of F-35). One complete run is kept for the
  Stormbringer, the class-end pair, in the `coa-conformance-records` repository. The owner runs the all-class rerun
  himself once the 21 classes are done.
- O-g (2026-12-08): before the PR, an independent review of the whole class work; its Important findings are fixed and
  re-reviewed before the owner's go.

## Consequences

- Every card is settled; no owner question on a claim is open.
- The four exceptions make the server differ from the installed DBC for those spells; the PR lists them.
- Q-sb-4 B and Q-sb-11 B can move when a better live read appears; a new card would supersede this ADR's row.
- F-16 (Tome of Lightning) was cancelled by Q-sb-9 B; claim 19 stays proven as measured (-20%).
