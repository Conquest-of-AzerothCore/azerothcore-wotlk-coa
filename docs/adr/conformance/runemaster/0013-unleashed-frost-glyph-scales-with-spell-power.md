# 0013. Unleashed Frost Glyph scales with 0.25 spell power

- Status: proposed (live-log value reported on 2026-12-19, approved by IvanU for owner review; an exception to the
  tooltip, which shows no spell power term)
- Date: 2026-12-19
- Decided by: IvanU (contributor), pending the owner's confirmation in review

## Context

Frost Glyph `520090` reads "Unleash: Deals ${$520096m1*$<scalingbp>} Frost Damage": the tooltip has no spell power
term, and `spell_bonus_data` row `520096` holds `direct_bonus` 0 (`rev_20260907_22_runemaster_glyphs.sql`). Unleashed
Power `807504` is an automatic level-40 Glyphic specialization passive (CharacterAdvancement `3829`, no essence cost,
active with no talent points spent). It adds a flat 0.10 (`SPELLMOD_BONUS_MULTIPLIER` +10, Runemaster ADR 0005
Q-rm-13), which `Unit.cpp` admits for `520096` despite its zero coefficient, so Frost scaled 0 below level 40 and 0.10
from level 40.

The class's first-pass reviewer read Ascension live combat logs from late August 2026 (reported 2026-12-19): Unleashed
Flame Glyph (0.35 direct, 0.10 per tick) and Unleashed Arcane Glyph (0.18) match this server exactly, while Unleashed
Frost Glyph scaled at about 0.25 spell power, 0.35 with Unleashed Power. At endgame spell power that left Frost
20-25% behind live. The reviewer advised fixing Frost's baseline instead of a custom 2/4/6 or 3/6/9 glyph buff.

## Options

- A: keep the tooltip value (0, 0.10 with Unleashed Power).
- B: give Unleashed Frost Glyph the live 0.25 baseline: chosen.
- C: a custom percentage buff to all three glyphs: rejected by the reviewer, it would overbuff Flame and Arcane.

## Decision

`spell_bonus_data` row `520096` gets `direct_bonus` 0.25
(`z_rev_20261219_30_runemaster_unleashed_frost_glyph_sp.sql`). Unleashed Power's flat +0.10 still applies, for
0.35. The `Unit.cpp` admission of the zero coefficient becomes inert and stays unchanged.

## Consequences

- An unleashed Frost Glyph deals `base + 0.25 x spell power` (`0.35 x` with Unleashed Power) before modifiers.
- The tooltip still shows no spell power term; the client text is not changed here.
- Checked in game on 2026-12-19 at level 60, Glyphic, with no talent points spent (Unleashed Power active as the
  automatic level-40 passive, hence 0.35): naked 685 and with 333 spell power and 437 PvE Power 1078 per non-critical
  unleash, against 685 and (431 + 0.35 x 333) x 1.11 x 1.432 x 1.2185 = 1060 expected
  (class and Glyphic tuning auras `887020` and `887088`, PvE Power +0.05% per point).
- Regression: `apps/coa-gameplay-test/scenarios/runemaster-frost-glyph-direct-sp-coefficient.json` (spell power 0,
  20000 and 20000 with Unleashed Power: 478, 6028 and 8248 against a level 60 dummy).
- Scenarios that use Unleashed Frost Glyph as a fixed damage source (`runemaster-air-engraving-native-spell-copy-6003`,
  the conformance glyph entries) run without spell power and keep their values.
