# ADR 1667 — A phase-since reading can follow a setup cast that repeats the trigger

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-B item 5 (lot X gap 3); shared tool change under O-12
- **Extends:** ADR 1130 (`phase_since`)

## Context

- Predictable Weather 807233 (claim 408): "Every 30 sec, your next Storm Alert or Torrential Wrath is instant cast."
  Lot X proved the first instant Storm Alert 707905 and held `second_not_instant`: `spell_go_count` is cumulative
  over the scenario, so the after reading carried the before phase's cast (lot X gap 3, held entry e14b).
- `phase_since` (ADR 1130) already judges each reading from a snapshot taken right before its phase's trigger cast,
  but refused a setup cast that repeats the trigger, because the first trigger cast marked the phase.

## Considered options

1. A new per-arm baseline option: duplicates `phase_since`.
2. Let `phase_since` accept a setup cast that repeats the trigger and anchor each phase at its last trigger cast
   before its judged reading. Chosen.

## Decision

- With a setup cast equal to the trigger, the snapshot of each phase sits right before the last trigger cast that
  precedes that phase's judged reading; the contract says so. Without one, the first trigger cast still marks each
  phase, as before.

## Consequences

- Only entries the tool refused before change; Runemaster, Starcaller and Knight of Xoroth regenerate byte-identical.
- Test: `metric_delta_options/test_phase_since.py`. Doc: `docs/metric_delta_options/phase_since.md`.
- Predictable Weather `807233 second_not_instant`: Storm Alert goes off within 600 ms with the talent known (+1); after
  a setup Storm Alert cast to its end, the judged one has not gone off 600 ms later (+0). Ok in both runs. The 30 sec
  return of the instant cast is not proven by this entry.
