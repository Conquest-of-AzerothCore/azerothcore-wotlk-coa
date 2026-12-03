# ADR 1525 — A taken-hit proc can make every strike a blocked trial

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-9-E1 item 2 (tool item T8); shared tool change under O-12
- **Extends:** ADR 0710 (`taken_hit` trigger), ADR 1517 (`attempt_auras` on `taken_hit`), ADR 1524 (unblocked guard)

## Context

- Claims 4 / 5 (Defiance 92104, internal cooldown 3 s) and 135 / 136 (704971, 5 s) roll on a successful block. The
  avoided trigger refuses any internal cooldown (`attempt_interval` raises `Unmodelled`), so ADR 1519 left them open.
- The `taken_hit` trigger already spaces its strikes beyond the internal cooldown (`cast_interval(..., cooldown)`),
  and its striker is passive (reaction 0), so it neither swings nor casts Fierce Blow 975011 on its own.
- A fully blocked spell hit is logged (`SMSG_SPELLNONMELEEDAMAGELOG`) but is no harness damage event, so the stock
  `taken_hit` trials (`spell_damage_count`) would miss every full block (ADR 1524).

## Considered options

1. An internal cooldown model on the avoided trigger: spacing swings of several aggressive strikers is not modelled.
2. An opt-in `block: true` on the `taken_hit` trigger. Chosen.

## Decision

- `"block": true` in a `taken_hit` trigger adds `set_combat_avoidance` (dodge 0, parry 0, block 100, the step shape of
  the avoided trigger) before every strike of both arms, after the health and `attempt_auras` fixtures.
- The trials (and the baseline arm's) are the striker's `spell_log_count` of the trigger spell at the caster: full and
  partial blocks both count.
- Guards, read at the end of every part and judged before the rate: the striker's `spell_damage_count` of the trigger
  spell at the caster with `blocked: false` (ADR 1524's guard on the trigger spell), its `melee_attacks_taken` at the
  caster, and its `spell_log_count` of 975011 at the caster. Each must read 0; a missing or non-zero read leaves the
  rate `unmeasured`.
- The label gains `blocked`, and a block entry is its own roll, so an unblocked entry of the same aura keeps its label.
- Refused: `block` other than `true`, `block` off a `taken_hit` or `avoided` trigger, with stack events, or with an
  absorb aura (69, 97) or a spell Spell.dbc lacks among the caster fixtures (ADR 1524).
- The trigger spell (a physical melee-class spell the striker can cast, blockable, not a next-swing spell) and the
  effective ProcFlags of the aura that admit it are the entry author's to choose and cite.

## Consequences

- Lot E6c can write the 4 / 5 and 135 / 136 block entries.
- Entries without the key are unchanged; no finished class sets it, so finished classes regenerate byte-identical.
- Tests: `test_taken_hit_block.py` (the avoidance step before every strike, log trials, the three guards and their
  fields, an unchanged scenario without the key, the label, the refusals; an ok verdict, a mutant that procs more
  often alerts, each guard non-zero or missing is `unmeasured`).
