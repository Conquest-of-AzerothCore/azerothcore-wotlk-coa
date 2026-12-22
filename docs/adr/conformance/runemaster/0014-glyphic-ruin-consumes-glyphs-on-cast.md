# 0014. Glyphic Ruin unleashes the Glyphs when its cast completes

- Status: proposed (reported in game on 2026-12-19 by IvanU; timing from archived live combat logs reported in review;
  for owner review)
- Date: 2026-12-19
- Decided by: IvanU (contributor), pending the owner's confirmation in review

## Context

Glyphic Ruin `801179` (2500 ms cast, missile speed 45) and Thaumaturgy `804550` (instant hit) unleash the active
Glyphs (Frost `520090`, Flame `520091`, Arcane `520092`) on their target. Elemental Burst, Primordial Blast and
Runic Obliteration grant the next Glyph when their cast completes. `spell_ascension_runemaster_glyph_cast`
(`src/server/coa/AscensionRunemasterGlyphs.cpp`) unleashed and removed the Glyphs only on the releaser's hit. A
Primordial Blast or Runic Obliteration (both instant) cast while the Ruin's missile was in flight saw all three
Glyphs, granted nothing new, and the impact then removed all three: the player was left with no Glyph. Reported in
game: after Glyphic Ruin with all three Glyphs up, the follow-up Primordial Blast grants no Glyph.

Archived Ascension live combat logs (late August 2026, reported in review on 2026-12-19): in 91 of 91 Glyphic Ruin
casts the unleash payloads `520096` to `520098` landed 132 to 972 ms before the Ruin's impact, none on impact; in 30 of
30 the Glyphic Overload `520099` removal came before the impact; 37 missed or resisted Thaumaturgy casts still
unleashed the active Glyphs in the same millisecond. The client's "Glyphic Ruin Snapshot Frost/Flame/Arcane" spells
(`520887` to `520889`) have no event in the 279 archived logs.

## Options

- A: keep unleashing on impact: the reported dead window stays, and the payloads land later than live.
- B: remove the Glyphs when the cast completes and unleash the recorded ones on impact: fixes the report, but a Ruin
  that never hits or a missed Thaumaturgy loses the Glyphs for nothing, and Glyphic Overload stays up while the missile
  flies, so a new Overload pressed in flight is consumed by the old Ruin.
- C: unleash and remove the Glyphs and Glyphic Overload when the cast completes, for both releasers: chosen; matches
  the live logs.

## Decision

- `UnleashGlyphs` runs in `AfterCast` for a releaser (Glyphic Ruin and Thaumaturgy, all ranks) whose explicit target is
  hostile. `AfterCast` follows the launch phase, which rolls the releaser's own critical strike with Glyphic Overload
  still up (Arcane Student `300576`).
- For each Glyph up it casts the payload, the matching Primordial Salvo and a Scroll of Magic stack, as before. The
  payloads are instant (speed 0), so they resolve while Glyphic Overload is still up and keep its native spell
  modifiers (damage on `520098`, jump targets on `520097`) and the scripted overloaded effects.
- It then removes the three Glyphs and Glyphic Overload.

## Consequences

- A Primordial Blast, Runic Obliteration or Elemental Burst completed while the Ruin is in flight grants a Glyph from
  an empty set (Frost first), and the Ruin's impact no longer touches the Glyphs.
- The payloads land when the Ruin's cast completes, before its missile; a Ruin that later misses or loses its target
  has already unleashed them.
- Thaumaturgy unleashes after its own hit is resolved, also on a miss, a resist or a reflect, as live does; before, a
  miss kept the Glyphs up.
- A Glyphic Overload pressed while a Ruin is in flight applies to the next releaser.
- Regression: `apps/coa-gameplay-test/scenarios/runemaster-glyphic-ruin-consumes-glyphs-on-cast.json` (no Glyph up and
  the Frost and Arcane payloads already landed while the missile flies; after impact, a Frost Glyph from a Primordial
  Blast cast in flight, all three Glyphs from a Runic Obliteration cast in flight, whose three missiles `807014` each
  grant one, and no second unleash).
