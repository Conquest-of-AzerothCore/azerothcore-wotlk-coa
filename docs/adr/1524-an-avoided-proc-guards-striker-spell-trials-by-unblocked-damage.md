# ADR 1524 — An avoided proc guards striker spell trials by their unblocked damage

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-9-A1 / M-9-E1 item 1 (tool item T8); shared tool change under O-12
- **Supersedes:** the block guard sentence of ADR 1519 (the rest of ADR 1519 stands)

## Context

- ADR 1519 required, on a `block: true` entry, that every added striker spell hit be a fully blocked damage event:
  `spell_damage_count` equal to the logs and `spell_damage_max` 0.
- The harness pushes every `SMSG_SPELLNONMELEEDAMAGELOG` into the spell logs, but into the spell damage events only
  when the damage is non-zero (`ObserveSpellDamage`, `CoAGameplayTest.cpp`). A fully blocked Fierce Blow 975011 is
  therefore a log without a damage event, so the ADR 1519 guard reads 0 events for N logs and leaves every part
  `unmeasured` (lot E5a, claim 263). The mentor's M-8-D2 wording was the error.
- A partial block is a damage event with `blocked` set. It is still a successful block (PROC_HIT_BLOCK), so it is a
  valid trial by the tooltip's words.

## Considered options

1. Count 0 and max 0 (E5a's proposal): refuses a partial block, which is a valid trial.
2. `spell_damage_count` with `blocked: false` (the harness filter) must read 0. Chosen.

## Decision

- On a `block: true` entry with `striker_spell_trials` the guard reads `spell_damage_count` of the spell from the
  strikers' entry at the caster with `blocked: false`. It must read 0: no added hit dealt unblocked damage. Full blocks
  and partial blocks both count as trials. A missing read or a read above 0 leaves the rate `unmeasured`.
- The `spell_damage_max` read is dropped: with the blocked filter it adds nothing.
- Absorb caveat: a fully absorbed unblocked hit would also log damage 0 and pass the guard. No read is added; instead
  the key is refused on a block entry whose caster fixtures (the proc aura, `attempt_auras`, the trigger's `learn`,
  `chance_modifiers`) hold `SPELL_AURA_SCHOOL_ABSORB` (69) or `SPELL_AURA_MANA_SHIELD` (97), or a spell Spell.dbc
  lacks. The 801065 block entry holds none.

## Consequences

- Lot E6c reruns `--proc 801065` (both entries) for claim 263.
- Entries without the key are unchanged; no finished class sets it, so finished classes regenerate byte-identical.
- Tests: `test_striker_spell_trials.py` (one guard read with `blocked: false` and no max read; full and partial blocks
  ok; one unblocked damaging hit and a missing read `unmeasured`; an absorb fixture refused; T7's ok, keyless and
  mutant verdicts unchanged).
