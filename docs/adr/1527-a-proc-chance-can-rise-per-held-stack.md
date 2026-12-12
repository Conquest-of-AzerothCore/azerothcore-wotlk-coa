# ADR 1527 — A proc chance can rise per held stack

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-9-A4 / M-9-E1 item 4 (tool item T8); shared tool change under O-12

## Context

- Brimstone Splinters 805703 (claims 386 / 387): "a $h% chance to generate 1 additional Demonfire when [Seeking Flame]
  deals damage. Chance to trigger is increased by $707630s2% for each Demonfire you have active." The server rolls
  `Chance(player, 805703, 0, Count(player, 500906) * 5)` in the Seeking Flame hit handler
  (`AscensionXorothAbilities.cpp`), `min(100, ProcChance + bonus)` (`AscensionXoroth.cpp`).
- The proc tool judged a rate against the tooltip chance alone (30%). Lot H4 measured about 40% at 0 Demonfire held,
  which M-9-A4 reads as the tooltip taken literally: Seeking Flame's own 2 Demonfire are active when it deals damage.
- Spell.dbc (read in T8): 805671 Effect[1] is `SPELL_EFFECT_TRIGGER_SPELL` 524955, whose Effect[0] is
  `SPELL_EFFECT_ASCENSION_MODIFY_AURA_STACKS` on 500906 with 2. That the triggered stacks land before the roll on the
  same hit is the E6c author's confirmation (M-9-A4), not traced here.

## Considered options

1. A rate-difference judge between two held counts: a new judge for one family.
2. An opt-in key that derives the expected chance from the held and added stacks. Chosen.

## Decision

- `per_stack_chance: {"token", "aura", "added", "source"}` on a proc entry: expected chance = the chance token + the
  value of `token` (a percent token of the tooltip that shows the chance) x min(held + `added`, the `StackAmount` of
  `aura`), capped at 100. `held` is the stack count of the entry's one caster `attempt_auras` fixture of `aura`;
  `added` is the whole stacks the trigger adds before the roll, with its `source`.
- Sizing and the band use the derived chance. The judge re-reads both tokens from the tooltip and compares the
  derived chance with the generated one, as it does for `chance_modifiers`.
- The label gains `held <n>`, and the held count is part of the roll's identity, so entries at two held counts get
  separate labels and an entry without the key keeps its label.
- Refused: a malformed key, no `source`, no or several caster `attempt_auras` fixtures of `aura`, a token the tooltip
  does not show, `chance_reduction`. `Unmodelled` when a caster fixture spell (the aura, `attempt_auras`, the trigger's
  `learn`, `chance_modifiers`) carries a `SPELLMOD_MAX_AURA_STACKS` modifier, since the cap would then not be the
  `StackAmount`. A modifier outside the fixture spells is not read.

## Consequences

- Lot E6c writes 386 at held 0 (expected 40) and 387 at held 2 (expected 50); 41 / 42 (302548) can take the key later.
- Entries without the key are unchanged; no finished class sets it, so finished classes regenerate byte-identical.
- Tests: `test_per_stack_chance.py` (0 held + 2 -> 40, 2 held + 2 -> 50, 5 held + 2 capped at 6 -> 60, 30 without the
  key, separate labels, refusals; an ok verdict at 40%, a mutant at 30% alerts, a changed per-stack value is not judged
  against the generated chance).
