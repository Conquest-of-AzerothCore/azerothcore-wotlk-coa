# ADR 1614 — A school lockout can add a learned-talent arm

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Runemaster mentor ruling M-16-3b (lane T item T-D1); shared tool change under O-12
- **Extends:** ADR 0171 (`school_lockout`), ADR 1617 (`lockout_from_cast_end`)

## Context

- Claim 322, 802669: "Increases the duration of Ley Lock by $/1000;S1 sec." 802669 Effect[0] is aura 107 MiscValue 1
  (SPELLMOD_DURATION), BasePoints 499 (+500), on the class mask of Ley Lock 800995 (DBC duration 2500 ms).
- `school_lockout` judges one arm at the DBC duration of `interrupt_spell` and learns the entry spell at the start;
  the clause has no lockout words for a promise (M-16-3b).

## Considered options

1. A promise word on the clause: the clause names no lockout, so nothing to promise.
2. A `talent_arm` on `school_lockout`: a base arm, then the talent learned and a second arm judged at the duration
   plus the DBC points. Chosen (M-16-3b).

## Decision

- `talent_arm: {"effect", "source"}`. The entry `spell` is the talent; it must differ from `cast_spell` and
  `interrupt_spell`, and `tamed_pet` is refused. Its `effect` must be a flat SPELLMOD_DURATION modifier of the
  interrupt spell (same family, class mask overlapping its family flags, positive points).
- Arms `without` (DBC duration) and `with` (duration + points), each with its own channel, lockout-free and channel
  reads before its cast, a cooldown reset of the cast spell, and the same anchoring as a single arm
  (`lockout_from_cast_end` and `ten_percent_shift` apply to both).

## Consequences

- Lot pass 2 can prove claim 322: 2500 ms without 802669, 3000 ms with it.
- Finished classes: byte-identical; without the key the single-arm path is unchanged (`snapshots` check).
- Test: `test_school_lockout_talent_arm.py`.
