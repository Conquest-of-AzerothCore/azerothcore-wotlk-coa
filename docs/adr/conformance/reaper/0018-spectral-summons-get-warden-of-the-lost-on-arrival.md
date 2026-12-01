# 0018. Spectral summons get Warden of the Lost on arrival

- Status: accepted (mentor M-r9-2, 2026-11-30)
- Date: 2026-11-30

## Context

Warden of the Lost `707116` (claim 230): "Damage dealt by Spectral Scythes and Spectral Wardens now reduces the
cooldown of Spectral Warden by 0.5 sec." Effect[0] is 190 SPELL_EFFECT_ASCENSION_APPLY_AURA_TO_SUMMONS with a
PROC_TRIGGER_SPELL aura (`707128`, which force-casts `707127` on the master; `707127` cuts `805716` by 500 ms).
The owner's aura adds new summons only when `Aura::UpdateTargetMap` runs, every UPDATE_TARGET_MAP_INTERVAL. A
Spectral Warden `100481` attacks on spawn and lands its first swing before that update, so its first damage event
gave no cut: lot C measured 9 Warden hits and 8 cuts, with the aura absent at 250 ms and present from 500 ms.

## Options

- Accept one missed cut per summon (the aura timing of the area aura update).
- Apply `707128`'s aura to the summon by hand at summon time.
- Refresh the owner's `707116` target map when a Spectral Warden or Spectral Scythe enters the world.

## Decision

`reaper_spectral_summon_owner_auras` (`AscensionReaperTalents.cpp`), an `AllCreatureScript`, runs on
`OnCreatureAddWorld` for a Spectral Warden `100481` or Spectral Scythe `250305` whose owner is a Reaper and calls
`UpdateTargetMap` on the owner's own `707116` aura. The summon is already in the owner's controlled set
(`Minion::InitStats`) and in the world, so the effect 190 target fill picks it up before its first update. The
aura is the same one the periodic update would apply, so no new spell value is introduced.

## Consequences

- Every Warden and Scythe damage event, the first one included, cuts the Spectral Warden cooldown by 500 ms.
- Other summon auras of the Reaper keep the periodic target update; only `707116` is refreshed.
- Catalog scenarios `reaper-warden-of-the-lost-first-hit-cut.json` and its `-control`. Pair `20261130-162735` /
  `20261130-162810` (both runs): with the talent the aura is on the Warden at its first hit (120 ms after the cast),
  hits 1-5 give cuts 1-5, and the cooldown drop minus the elapsed game time between hit 1 and hit 5 is 2000 ms
  (4 x 500); without the talent 5 hits give no cut and the cooldown drop equals the elapsed time.
