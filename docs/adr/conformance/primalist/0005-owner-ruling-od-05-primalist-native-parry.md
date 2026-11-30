# 0005. Owner ruling OD-05: grant native Parry (3127) to the Primalist

- Status: accepted (owner ruling OD-05 A, 2026-11-29; provisional number, numbered at merge)
- Date: 2026-11-29

## Context

Stone Skin 806583, "Geode Barrage, Geode, and Seismic ability damage scales with your parry rating", adds
`PLAYER_PARRY_PERCENTAGE` to that damage in `Unit::SpellDamageBonusDone`. The parry percentage stays 0 unless
`Player::CanParry()`, and the Primalist had no Parry spell in any grant source, so the talent gave nothing (alert
`806583 behaviour_hit_ratio parry_rating_no_can_parry`, 0 against [34.23, 38.23]). The combat-log archive shows over
2,800 parries by 13 Primalists with no parry buff (`fix-triage/report.md`, #28). The owner chose option A, the
Bloodmage precedent ([Bloodmage ADR 0004](../bloodmage/0004-owner-ruling-q-bm-5-bloodmage-native-parry.md)).

## Options

- Grant 3127 (`Effect[0]` 22 `SPELL_EFFECT_PARRY`, `BaseLevel` 1) in all four grant sources. Chosen.
- Read `CR_PARRY` in the engine without `CanParry()`. Rejected by the owner: it contradicts the live parries and
  touches an engine file.

## Decision

`{31, 1, 3127}` in `AscensionCompatData::ClassSpells`, `{31, 0, 3127}` in `AscensionLiveBaseline::Spells`, and
`rev_20261129_21_primalist_native_parry.sql`: `playercreateinfo_spell_custom (0, 1073741824, 3127)` and
`trainer_spell (900031, 3127, 2, 0, 0, 0, 0, 0, 1)`.

## Consequences

- Primalists parry melee attacks; Stone Skin scales Geode and Seismic damage with parry.
- A Primalist target can now parry a strike, so the conformance entries with a strike and no `caster_avoidance`
  (500935, 504856, 560157, 680415, 800094, 804664, 805107, 805867, 806415) and the parry entries of 300728 and 680406
  are rerun with this packet.
