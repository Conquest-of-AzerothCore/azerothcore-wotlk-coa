# ADR 1394 — Simulated-clock tick cuts stay behind the test mode

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-11-30

## Context

A profile of the simulated-clock worldserver used by the gameplay test harness measured 20.87% of its samples, and
14-21% of world CPU per tick across runs, in the per-map clear of the marked-cells bitset (`Map::Update`,
`resetMarkedCells()`). Every full map update clears that bitset, for every loaded map, although it is only read on
the update-list recheck, once every `UPDATABLE_OBJECT_LIST_RECHECK_TIMER` (30 s).

The owner ruled on 2026-11-30 that faster tests must not change what the deployed game server runs: with the test
mode off, the game server behaves exactly as before. Every modified line of game code therefore takes the form
"test mode: new code; otherwise: the previous line, unchanged", so the diff alone shows the game path is untouched.

## Options

1. Clear the bitset only on the recheck tick, for every server. Behaviour is identical by reading the code, but the
   deployed game server would run a changed line, against the owner's rule.
2. Clear the bitset only on the recheck tick while the clock is simulated, and keep the unconditional clear
   otherwise.
3. Leave the clear as it is and accept its share of the tick.

## Decision

Option 2. The test-mode gate is `GameTime::IsSimulated()`, the switch the game code already uses for the simulated
clock (`Map::UpdateNonPlayerObjects`, `MapMgr`, the worldserver `Main`). In `Map::Update`:

```cpp
    _updatableObjectListRecheckTimer.Update(t_diff);
    if (!GameTime::IsSimulated() || _updatableObjectListRecheckTimer.Passed())
        resetMarkedCells();
```

With the test mode off the condition is always true, so `resetMarkedCells();` runs on every full update as before.

The cut is neutral in test mode too:

- marks are set only in `Map::MarkNearbyCellsOf`, which `Map::Update` calls only under the same
  `_updatableObjectListRecheckTimer.Passed()`, right after the guarded clear;
- marks are read only through `Map::isCellMarked` in `Creature::IsUpdateNeeded` and `GameObject::IsUpdateNeeded`;
- `IsUpdateNeeded` has one caller on the map, the recheck branch of `Map::UpdateNonPlayerObjects`, in the same
  `Map::Update` and under the same `Passed()`.

Marks left between two rechecks are therefore never read. Leaving the test mode (`GameTime::DisableSimulation`)
restores the clear on the next full update.

`MapSimulatedTickTest` (`src/test/server/game/Maps/MapSimulatedTickTest.cpp`) runs `Map::Update` on the test map and
proves the three cases: with the test mode off a mark is cleared on every full update
(`TestModeOffClearsMarkedCellsOnEveryFullUpdate`), in test mode it stays until the recheck, and leaving the test
mode clears it on the next full update.

## Consequences

- One clear per map every 30 s instead of one per full tick on the simulated-clock worldserver; the game server
  keeps today's work.
- `Map.cpp` is inherited AzerothCore code: the guarded line adds an upstream-merge conflict surface of two lines in
  `Map::Update`.
- `Map.cpp` is not in the source stage's engine-file list, so no finished-class rerun is printed for it; the
  finished-class rerun of `class-conformance.md` section 14.5 is still owed before the phase closes.
- Further simulated-clock cuts follow the same rule: gated on `GameTime::IsSimulated()` or a harness setting that
  only exists in test mode, with the previous line unchanged on the other branch, and listed under "Fidelity limits"
  in `docs/coa/verification.md`.
