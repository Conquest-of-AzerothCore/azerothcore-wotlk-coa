# ADR 1609 — Summoned pet: auras set on the pet after the summon

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker final integration I-25 (claim 212, gap G-T9-1); shared tool change under O-12, design A of
  the controller's choice between A (`summoned_pet` `pet_auras`) and B (a caster-side miss modifier on 524903)
- **Extends:** the `metric_delta` `summoned_pet` option (ADR 1530); the same key as the `tamed_pet` option's
  `pet_auras`

## Context

- Arclight Core 704449 "The next damaging ability used on this target by your pet consumes the mark to deal ...
  Fire damage." (claim 212) is read by `704449 mark_amount`: the largest non-critical 524903 hit of Scrapmaw 50048,
  the pet summoned by `summoned_pet` (500242).
- Scrapmaw has no spell hit (`owned_creature_spell_hit_chance` 0; the caster's `spell_hit_rating` fixture is not
  inherited). 524903 (DmgClass 1, Fire) rolls `Unit::MagicSpellHitResult`: 96 - level difference, a 4% miss at equal
  levels (Unit.cpp:4101). Lane T9 read 2 of 32 copies of the consumption scenario with 524903 cast once and no damage;
  the pair read the same once. A missed 524903 leaves no hit to read, so `mark_amount` alerts about 4% of runs.
- `summoned_pet` has no way to put an aura on the pet; `phase_auras` sets auras on the caster, the dummy, a striker, an
  ally or a bound owned creature only.

## Options

1. A: an optional `pet_auras` list `[[spell, stacks], ...]` on `summoned_pet`, set on the pet once after the summon
   (`set_aura` with `pet: true`, the harness step `tamed_pet` already emits).
2. B: a caster-side `SPELLMOD_RESIST_MISS_CHANCE` modifier on 524903 (the pet's spell mod owner is the caster,
   Unit.cpp:4106-4107): needs an aura spell whose class mask matches 524903, or a new harness fixture for spell mods.
3. Read the hit amount only over runs where 524903 landed: hides a consumption that deals no damage.

## Decision

Option 1, the less invasive: Python only, no harness change. `pet_auras` (default absent) holds `[spell, stacks]`
pairs, stacks 1..255, distinct spells; after the summon, its ready assert, settle wait, passive stance and autocast,
one `set_aura` step with `pet: true` per pair. When present the contract names the auras and the expectation model
carries `pet_auras`; the judge is unchanged, so a missed hit still alerts. Tinker: `704449 mark_amount` carries
`[[43689, 1]]` (+20% Hit Chance, aura 333 `SPELL_AURA_ASCENSION_MOD_HIT_CHANCE_ALL_PCT`, which raises a creature's
`m_modSpellHitChance`, SpellAuraEffects.cpp `HandleAscensionModHitChanceAll`), the fixture aura the Cultist uses on
the dummy; with +20 the hit chance is clamped to 100% (Unit.cpp:4145-4148).

## Consequences

- Entries without the key generate unchanged (byte-identical scenarios); no finished class uses it.
- The scenario bytes of `704449 mark_amount` change (one added `set_aura` step and the contract).
- Seeded tests in `metric_delta_options/test_summoned_pet.py`: one `set_aura` on the pet after the summon and its
  autocast, before the trigger; only that step added against the entry without the key; refused shapes; a missed pet
  hit with the auras still alerts. A mutant that drops the step fails the first test.
