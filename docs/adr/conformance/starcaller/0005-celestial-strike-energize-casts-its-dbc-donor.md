# 0005. Celestial Strike energizes through its DBC donor 562714

- Status: accepted (mentor M4-1, 2026-12-02)
- Date: 2026-12-02

## Context

Celestial Strike `502292` (claim "and regenerate $562714s1% of your maximum mana plus $562714m2."). In Spell.dbc
(`/srv/coa/server-data/dbc`) `562714` has Effect[0] 137 ENERGIZE_PCT mana, BasePoints 9 + 1 = 10%, and Effect[1] 30
ENERGIZE mana, BasePoints 19 + DieSides 1 with RealPointsPerLevel 1.0, BaseLevel = SpellLevel 1, MaxLevel 0, both
TargetA 1 (caster). `SpellEffectInfo::CalcValue` gives 20 + (60 - 1) = 79 at level 60.

Live Ascension logs (coa-history) show two `562714` SPELL_ENERGIZE events per Celestial Strike, the percent part and a
flat part that follows the caster's level (Skzz, `502292` at level 60, 2026-08-23: 1173 + 79; lower ranks 39 to 57).

`AscensionStarcallerAbilities.cpp` energized the caster once with `max mana / 10 + 20` under the `562714` id: one event
and a fixed 20 that drops the per-level term. A lane F run on the pre-fix build read one event of 276 at level 60
(256 + 20) where live and the DBC give two events totalling 335.

## Options

- Change the constant to the level formula in code.
- Cast `562714` on the caster and let the stock ENERGIZE_PCT and ENERGIZE handlers apply both DBC effects.

## Decision

The hit handler casts `562714` on the caster (triggered). Both DBC effects apply, as two energize events, with the
engine's per-level value.

## Consequences

- At level 60 with 2564 maximum mana one strike restores 256 + 79 = 335 mana instead of 276; the flat part tracks the
  level on lower ranks, as live does.
- Spell modifiers matching `562714` now apply to it as to any other cast; none was looked for.
- The tooltip text probably renders `$562714m2` as 20 (no `ppl`); not checked in a client. Under the DBC-before-text
  rule the server keeps 79 and the text is a text-align item.
- Regression: class-file behaviours `502292 behaviour_metric_delta mana_regen` (energize total 0 before, 335 after one
  real cast) and `mana_regen_events` (0 before, 2 after).
