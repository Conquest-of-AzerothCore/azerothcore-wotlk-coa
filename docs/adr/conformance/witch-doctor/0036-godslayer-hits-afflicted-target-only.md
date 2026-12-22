# 0036. Godslayer hits the afflicted Spirit Glaive target only

- Status: accepted
- Date: 2026-12-18

## Context

In M0 combat logs on this server, Shadowhunting Witch Doctor **Godslayer** (`802714` / `806616`) produced quadratic `O(N^2)` uncapped damage on stacked pulls:

- `Rom'ogg Bonecrusher` (Blackrock Caverns M0, fight `37346`, 44.7 s, 49,545 DPS): 3 Spirit Glaive (`562719`) casts (50 hits across 39 targets, 76,036 dmg, scaled down by the 10-target AoE cap), then `806616` dealt 1,894,949 dmg across 919 hits (49 hits / 126,583 dmg on the boss alone).
- `Rom'ogg Bonecrusher` (fight `37312`, 49.7 s, 49,461 DPS): 3 casts (63 hits across 41 targets, 74,874 dmg) triggered 1,016 Godslayer hits (2,111,614 dmg).
- `High Inquisitor Whitemane & Scarlet Commander Mograine` (Scarlet Monastery M0, fight `37300`, 101.4 s, 31,108 DPS): 3 casts (59 hits across 57 targets, 53,165 dmg, plus 10 misses) triggered 1,860 Godslayer damage hits (3,075,891 dmg).

Two factors combined:

1. `aura_ascension_witch_doctor_lifecycle::Removed` called `Cast(player, enemy, GlaiveExplosion)` in an uncapped `Nearby(GetTarget(), Radius(GlaiveExplosion))` loop for every expiring Spirit Glaive debuff.
2. Each `806616` cast is single-target (`TARGET_UNIT_TARGET_ENEMY`, `MaxAffectedTargets = 1`), so `Spell.cpp` skipped both `CalculateAOEDamageReduction` and the 10-target AoE damage cap.

Independent evidence confirms Godslayer is single-target with no splash:

- Archived live Ascension combat logs (`2026-08-01`..`2026-08-23`, 4 logs, 3 players, 74 Spirit Glaive casts, 313 Godslayer events: 304 `SPELL_DAMAGE` + 9 `SPELL_MISSED`): 0 hits on targets without an active Spirit Glaive debuff, and at most 1 hit per target in any 1.5 s expiry window even when 14–18 debuffs expired simultaneously.
- **Godslayer** (`802714`) tooltip has no splash or nearby-enemies clause: *"Your Spirit Glaive now deals an additional `${$806616m1*$<scalingbp>+$sps*.4+$RAP*.25}` Shadow damage at the end of its duration."*
- **Godslayer** (`806616`) DBC record specifies `EffectImplicitTargetA[0] = TARGET_UNIT_TARGET_ENEMY`, `EffectImplicitTargetB[0] = 0`, and `MaxAffectedTargets = 1` (`EffectRadiusIndex[0] = 14`, 8 yd, is unused leftover data).
- The *"and all enemies within $806616a1 yds"* phrase on Spirit Glaive's conditional `$?s802714[...]` tooltip is stale text contradicting both the live logs and `802714`/`806616`.

## Decision

Owner ruling (2026-12-18):

- Remove the `Nearby(GetTarget(), Radius(GlaiveExplosion))` splash loop from `aura_ascension_witch_doctor_lifecycle::Removed` so each expiring Spirit Glaive debuff deals `806616` damage only to the afflicted target (`O(N)`).
- Stream a `coa_client_spell_description` override for all 7 Spirit Glaive ranks (`806289`, `680906`, `562715`–`562719`) removing *" and all enemies within $806616a1 yds"* from both `Description` and `ToolTip`.
- Keep `AscensionWitchDoctorCoefficients.h` (`806616`: `0.75 SP + 0.35 RAP`) unchanged, preserving the 2026-11-22 contributor decision (ruling `334.0`).

## Consequences

- Amends [0011](0011-effigy-concoction-and-godslayer-read-their-spells-radii.md) for Godslayer only (Cursed Effigy and Unstable Concoction are unchanged).
- Replaces the conformance splash brackets `godslayer_splash_inside` and `godslayer_splash_beyond` with `godslayer_no_splash` in `apps/coa-gameplay-test/conformance/classes/witch_doctor.json`, updates `witch_doctor_clauses.json` with `text_source` (`basis: owner_ruling`) on all five `562719` entries, and regenerates `snapshots/witch_doctor.json`.
- Adds catalog regression scenario `apps/coa-gameplay-test/scenarios/witch-doctor-godslayer-single-target.json`, asserting 3 clustered afflicted targets each take 1 Godslayer hit (not 3) and a nearby non-afflicted target behind the caster takes 0.
