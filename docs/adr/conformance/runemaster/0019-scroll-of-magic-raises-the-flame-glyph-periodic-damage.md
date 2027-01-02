# 0019. Scroll of Magic raises the periodic damage of Unleashed Flame Glyph

- Status: proposed (contributor ruling of 2027-01-01, for owner review)
- Date: 2027-01-01
- Decided by: IvanU (contributor), pending the owner's confirmation in review

## Context

Scroll of Magic `802204`: "Unleashing a Glyph increases the damage of your Unleashed Glyphs by 5%", stacking 3 times. Its
buff `520077` carries only `SPELLMOD_DAMAGE`, which periodic damage does not read, so the ticks of Unleashed Flame Glyph
`520097` got none of it. A player reported about 9% more damage per tick at 3 stacks; the critical strike bonuses of Glyph
Master `520015` explain that alone. Whether live Ascension raises the ticks is unknown.

## Options

- A: follow the DBC and leave the ticks unchanged: departs from the tooltip; not chosen.
- B: give the periodic part the same percentage: chosen, as the tooltip names the damage of Unleashed Glyphs.

## Decision

- `aura_ascension_runemaster_scroll_of_magic` adds a `SPELLMOD_DOT` modifier with the amount and mask of `520077`
  effect 0, and renews it when the stacks change.
- The modifier lives in `AscensionPeriodicDamageModifier.h`, shared with Sinister Litany `805185`, which already
  did the same for Reaper.
- The bonus is fixed when the Flame Glyph lands, like its critical strike chance.
- Overloaded Flame Glyph `520107` is outside the mask and stays unchanged.

## Consequences

- At 3 stacks the ticks of Unleashed Flame Glyph deal 15% more damage.
- Regression: `apps/coa-gameplay-test/scenarios/runemaster-scroll-of-magic-flame-dot.json`.
