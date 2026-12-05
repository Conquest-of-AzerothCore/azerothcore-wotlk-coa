# 1538. CoA Auto Shot +33% ranged haste and live ranged cast times

- Status: accepted
- Date: 2026-12-05

## Context

Two ranged-speed divergences affected CoA custom classes (`#13811`):

1. `Auto Shot` `75` gave `+15%` ranged attack speed only to Witch Hunter (`witch_hunter_auto_shot_haste` in
   `AscensionWitchHunterCompletion.cpp`, ADR `0006` in `docs/adr/conformance/witch-hunter/`). Because `Unit::ModSpellCastTime`
   multiplies ranged-slot spell cast times by `m_modAttackSpeedPct[RANGED_ATTACK]`, Auto Shot's CoA live value (`+33%`)
   speeds up both Auto Shot swings and ranged-slot cast times across all CoA custom classes (`IsAscensionClass`), not just Witch
   Hunter.
2. `SpellInfo::CalcCastTime` added `+500 ms` ranged-slot preparation to `SPELL_ATTR0_USES_RANGED_SLOT` spells outside explicit
   exceptions, and `AscensionCompat` mirrored that `+500 ms` on the wire (`RANGED_PREPARATION_CLIENT_SPELLS`). Ascension's
   `Extensions.dll` NOPs that client preparation at `0x007FF2A5`, while Descension's `patch-ZG.MPQ` baked an extra `+500 ms`
   into 39 CoA ranged-slot spell DBC rows relative to final live Ascension (`ascension-last-live-patch-T`).

## Decision

- Supersede `docs/adr/conformance/witch-hunter/0006-auto-shot-gives-a-witch-hunter-15-percent-ranged-attack-speed.md`: replace
  `witch_hunter_auto_shot_haste` with shared `coa_auto_shot_haste` in `src/server/coa/AscensionAutoShotHaste.cpp` (registered
  in `CoAScriptLoader.cpp` and `tools/coa_file_classes.json`), applying `+33.0f`% `RANGED_ATTACK` speed guarded by `CustomData`
  key `coa_auto_shot_haste` whenever `IsAscensionClass(player->getClass()) && player->HasSpell(75)`.
- Remove the `+500 ms` ranged-slot preparation addition and its bespoke class exceptions from `SpellInfo::CalcCastTime`
  (`src/server/game/Spells/SpellInfo.cpp`), and remove `RANGED_PREPARATION_CLIENT_SPELLS` /
  `RangedPreparationCastTimeIndex` from `src/server/coa/AscensionCompat.cpp`.
- Restore the live `CastTimeEntry` in `src/server/game/Spells/SpellInfoCorrections.cpp` and stream the corrected
  `SPELL_CAST_TIME_INDEX_FIELD` to clients via `PATCH_ZG_CAST_TIME_CLIENT_SPELLS` in `AscensionCompat.cpp` for all 39
  `patch-ZG.MPQ`-inflated CoA ranged-slot spells: index `14` (`3000 ms`, `500075, 572108..572113`), index `23` (`1800 ms`,
  `504582, 806288, 680902..680905, 572343..572345, 572383`), index `5` (`2000 ms`,
  `524870, 804136, 806876..806881, 572614, 680220, 680586..680589`), and index `19` (`2500 ms`,
  `801978, 804463..804469`). Leave Starcaller's `Huntress Saber` `525016` hidden aura out of scope for Starcaller conformance.

## Consequences

- Starcaller (`26`), Ranger (`21`), Tinker (`28`), and any CoA class learning `Auto Shot` `75` (e.g. Witch Doctor `13`) gain
  `+33%` ranged attack speed (`2400 ms -> 1804.51 ms`, `2300 ms -> 1729.32 ms`) and `100 / 133` ranged-slot cast times
  (`2000 -> 1503 ms`, `2500 -> 1879 ms`, `3000 -> 2255 ms`, `1800 -> 1353 ms`).
- Witch Doctor `Reclamation 572383` (`1800 ms` unhasted / `1353 ms` with `75`), Ranger (`572113, 524870`), Starcaller
  (`680589, 804469, 803925`), and Witch Hunter (`804179` darkslayer `1127 ms`) match live timings without client DBC edits.
