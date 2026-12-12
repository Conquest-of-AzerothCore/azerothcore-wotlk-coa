# ADR 1665 — A per-stack chance can scale the base chance

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** owner ruling Q-sb-7 A (2026-12-07, Stormbringer decisions O-c); Stormbringer mentor rulings M-5-5,
  M-6-5 item 3; shared tool change under O-12
- **Extends:** ADR 1527 (`per_stack_chance`)

## Context

- Electrocutioner 92096 (ProcChance 5) and Lightning Rod 300609 (ProcChance 15): "Chance increases based on Static
  level." Static 803102 Effect[1] is a percent `SPELLMOD_CHANCE_OF_SUCCESS` modifier (aura 108, misc 18, BasePoints
  4 + 1 = 5 per stack, class mask word 2 = 524288 = the `SpellFamilyFlags[2]` of both auras). The owner ruled that
  the chance follows that record: base x (1 + 5% per Static), 30% / 90% at 100 Static. Lane F item F-13 makes the
  server roll it.
- `per_stack_chance` adds a tooltip token's points per stack (Brimstone Splinters 805703); no tooltip token shows
  the Static rise, and the rise multiplies the base.

## Considered options

1. A hand-written expected rate per entry: a number outside the DBC, refused by the values rule.
2. A `percent_of_base` mode of `per_stack_chance` that reads the percent modifier from the stack aura's own DBC
   effect. Chosen.

## Decision

- `per_stack_chance: {"mode": "percent_of_base", "aura", "effect", "added", "source"}`. Generation checks the
  effect (aura 108, misc 18, one DBC value, class mask meeting the proc aura's family flags, same family) and sets
  the chance to (chance token + flat modifiers) x (1 + points x stacks / 100), capped at 100; the stacks are counted
  as in the points mode (held by the `attempt_auras` fixture plus `added`, capped at `StackAmount`). The model holds
  `{mode, aura, effect, stacks}`; `compare` re-reads the effect and refuses a drifted record.

## Consequences

- Opt-in: the points mode and entries without the key are unchanged (Knight of Xoroth Brimstone Splinters keeps its
  40 / 50 / 60%). Runemaster and Starcaller regenerate byte-identical.
- Stormbringer: the exact rates at a fixed Static wait F-13 on the server (today `StaticScaledChance` = ProcChance +
  Static / 5); the entry for the integrator is in the lane T plan folder.
- Tests: `test_per_stack_chance.py` `PercentOfBasePlanTest`, `PercentOfBaseJudgeTest`.
