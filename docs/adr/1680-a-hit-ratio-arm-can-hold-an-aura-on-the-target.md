# ADR 1680 — A hit ratio arm can hold an aura on the target

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-E item 4 (mentor M-14-3, gap G-P-2, claim 263); shared tool change under
  O-12
- **Extends:** ADR 0695 (`target_aura_amounts`), the entry-level `target_auras`

## Context

- Flurry 707543 "increasing their Magic damage taken by $807464s2%": the debuff 807464 must sit on the dummy in the
  treatment arm only. The arm accepted `target_aura_amounts` (an amount override) and the entry `target_auras` held
  both arms, so no contrast existed.

## Decision

- A `hit_ratio` arm takes `target_auras` (`[[spell, stacks], ...]`, 1 to 255 stacks, distinct spells): set on the cast
  or swing target by the caster before every observed cast or swing of that arm (after the entry-level `target_auras`)
  and removed after the arm. Refused on a caster target or a versus pair.

## Consequences

- Absent key: unchanged scenario and contract. Test: `test_hit_ratio_arm_target_auras.py`. Docs:
  `docs/behaviour-scenarios.md` (hit ratio arms).
- Entry `707543 debuff_damage` (Shock 504634, 2 parts of 40 trials, 20000 spell power): -2.02% and -2.01% (99% interval
  -2.07% to -1.97%) against the stated +2%, alert x2 (verdicts/te03). 807464 Effect[1] is aura 87 with BasePoints
  -3 + DieSides 1 in the DBC: fix note `lot-t/fix-notes/te04-flurry-debuff-sign.md`.
