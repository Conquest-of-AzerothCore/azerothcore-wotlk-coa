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

## Cut G: the harness wait fast path

### Context

The same profile measured the harness's per-tick step path at 5.29% of samples inclusive
(`CoAGameplayTest::OnUpdate`), with `GameplayCase::RunStep` at 2.22% and property-tree work at 4.69% self. A case
spends nearly all its game time in `wait` steps. On every tick of a wait, `RunStep` read the step's `action` and
`label` and built a step record that the not-yet-elapsed wait then discarded, and `GameplayCase::StepNeed` read
`action`, `ms`, `every_ms`, `max_casts` and `within_ms` again to tell the simulated clock how far it may step.

### Decision

`RunStep` reads the step kind and its window once, on the tick the step starts (where `_stepStarted` turns true and
`_stepTime` is set), into `_stepWaiting` and `_stepWindow`, with the expressions `StepNeed` used before. While a
wait has not elapsed, `RunStep` returns before building the record; `StepNeed` reads the two cached members instead
of the step tree. Every previous line of `RunStep` stays, including the throwing `ms` read of the wait branch,
now reached once, on the tick the wait ends.

Nothing a scenario observes changes:

- the record skipped on a wait tick is a local, discarded by the wait's own `return` on that same tick before;
- the early return fires only for a `wait` step whose `elapsed < ms` holds with the same `GameTime::Now()`, exactly
  when the previous code returned; otherwise every previous line runs as before;
- a wait whose `ms` is missing or unreadable has window 0, does not return early and still throws at the unchanged
  check, on the same tick;
- `_steps` is assigned only at load and never mutated; `_nextStep` moves only in `Advance`, which is also the only
  place that clears `_stepStarted`; `StepNeed` reads the cache only while `_stepStarted` is true, so it reads the
  values of the current step, and the clock receives the same step requests;
- `ticks`, `max_step_ms` (game tick diffs), `elapsed_ms`, assertions and failures are computed by unchanged code.

The cut is harness code only: `RunStep` and `StepNeed` are reached only through `CoAGameplayTest::OnUpdate`, which
returns while the harness is disabled; it is enabled only by `CoAGameplayTest.Enable` (default false). With the
test mode off no changed line runs. `GameplayCase` is file-local, so there is no unit seam for an automatic test;
the clock scenarios (`clock-*`) cover wait and poll timing through `tools/verify_all.py`.

As a harness C++ change beyond reading and recording, the cut needed a G-39 note (`docs/coa/class-conformance.md`
section 9.7). The note (what moves, the equivalence above, the clock-scenario verification) was approved on
2026-11-30 by the mentor of this work: harness internals only, what is recorded does not change.

### Consequences

- A `wait` tick costs a time comparison instead of five step-tree reads (`action`, `label` and `ms` in `RunStep`,
  `action` and `ms` in `StepNeed`) and a three-field record built and thrown away.
- `StepNeed` no longer reads the step tree; a new step kind with its own window must set `_stepWindow` where the
  step starts in `RunStep`.
