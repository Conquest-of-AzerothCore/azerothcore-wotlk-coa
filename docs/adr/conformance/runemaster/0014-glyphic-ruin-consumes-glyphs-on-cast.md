# 0014. Glyphic Ruin consumes the Glyphs when its cast completes

- Status: proposed (reported in game on 2026-12-19 by IvanU, for owner review)
- Date: 2026-12-19
- Decided by: IvanU (contributor), pending the owner's confirmation in review

## Context

Glyphic Ruin `801179` (2500 ms cast, missile speed 45) and Thaumaturgy `804550` (instant hit) unleash the active
Glyphs (Frost `520090`, Flame `520091`, Arcane `520092`) on their target. Elemental Burst, Primordial Blast and
Runic Obliteration grant the next Glyph when their cast completes. `spell_ascension_runemaster_glyph_cast`
(`src/server/coa/AscensionRunemasterGlyphs.cpp`) removed the Glyphs only on the Ruin's hit. A Primordial Blast or
Runic Obliteration (both instant) cast while the Ruin's missile was in flight saw all three Glyphs, granted nothing
new, and the impact then removed all three: the player was left with no Glyph. Reported in game: after Glyphic Ruin
with all three Glyphs up, the follow-up Primordial Blast grants no Glyph.

The client data carries "Glyphic Ruin Snapshot Frost/Flame/Arcane" (`520887` to `520889`), copies of the unleash
payloads that this repository does not use; they suggest the live Ruin records its Glyphs when the cast completes
and delivers them on impact.

## Options

- A: keep consuming on impact: the reported dead window stays.
- B: consume on cast completion and unleash the recorded Glyphs on impact: chosen.
- C: B through the Snapshot spells `520887` to `520889`: new payload ids without `spell_bonus_data` rows or the payload
  script; no measured gain over B.

## Decision

- `ConsumeGlyphs` (`OnCast`, which the engine runs before both the immediate and the delayed hit phase) records which
  Glyphs a releaser (Glyphic Ruin and Thaumaturgy, all ranks) finds and removes them.
- `AfterSuccessfulHit` unleashes the recorded Glyphs on the first hit target, as before: payloads, Primordial Salvos
  and Scroll of Magic stacks. Glyphic Overload is still removed on impact, so the payloads keep its overloaded effect.

## Consequences

- A Primordial Blast, Runic Obliteration or Elemental Burst completed while the Ruin is in flight grants a Glyph from
  an empty set (Frost first).
- A Ruin that never hits (a miss, an evade, a target that dies or leaves before impact) now loses the consumed Glyphs
  without unleashing them; before, they stayed up.
- Thaumaturgy hits immediately and keeps its behaviour.
- Regression: `apps/coa-gameplay-test/scenarios/runemaster-glyphic-ruin-consumes-glyphs-on-cast.json` (no Glyph up
  while the missile flies, a Frost Glyph after impact from a Primordial Blast cast in flight, all three Glyphs after
  impact from a Runic Obliteration cast in flight, whose three missiles `807014` each grant one, and the Frost and
  Arcane payloads on impact).
