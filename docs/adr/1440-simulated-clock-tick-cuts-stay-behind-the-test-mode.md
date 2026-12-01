# ADR 1440 — Simulated-clock tick cuts stay behind the test mode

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
  finished-class rerun of `class-conformance.md` section 14.5 was run on the final binary (see "Measured effect").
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

## Measured effect of cuts A and G

The reports behind these numbers are local files of one workstation and are not in the repository, so the numbers
are carried here. They were measured on 2026-11-30 and 2026-12-01 on that one workstation. "Measured" is a value
read from a run's output; "derived" is computed from measured values.

Necromancer, 3,734 cases, 4 simulated servers spread over the two L3 cache groups, quiet machine (no worldserver or
build running at the start of each run), the unchanged binary before and the binary with A and G after:

| | before (2 runs) | after (2 runs) | change |
|---|---|---|---|
| gameplay stage, s (measured) | 359.680, 340.305; mean 349.99 | 239.691, 239.165; mean 239.43 | -31.59% (derived) |
| real ms per tick (derived) | 0.2334 | 0.1516 | -35.0% |
| ticks per case (500-case sample, derived) | 19,742 | 19,726 | -0.08% |

Cases were 3,734 passed, 0 failed in all four runs. The two runs before differ by 5.4%, the two after by 0.22%
(derived); the first run of each pair carried a 60 s profile recording. Ticks per case and game ms per tick agree
within 0.2%, so the gain is a lower cost per tick, not less work.

Profile shares of samples, before to after (the first run of each pair, 29,615 and 29K samples; shares, not times, so
a cost that did not shrink rises when another falls):

- the marked-cells `memset`, self: 20.87% to 0.56% (plus 0.18% in its PLT stub after);
- `Map::UpdateNonPlayerObjects`, self: 10.15% to 11.00%; `ScriptMgr::OnMapUpdate`, self: 3.86% to 4.96%;
  `std::_Rb_tree_increment`, self: 4.35% to 6.72%;
- `CoAGameplayTest::OnUpdate`, inclusive: 5.29% to 4.78%; `GameplayCase::RunStep`, inclusive: 2.22% to below the
  report's 0.5% listing limit (0.14% self);
- `boost::property_tree` and `boost::multi_index` symbols, self: 4.69% to 1.79% (derived sums).

Full rerun of the 9 finished classes (29,113 cases, 4 spread servers) on the final binary, against the reference run
on the unchanged binary, one run each:

| | reference | final | change |
|---|---|---|---|
| total, s (measured) | 4,922.432 (82.04 min) | 3,162.045 (52.70 min) | -35.8% (derived) |
| gameplay stage, s | 3,994.903 (66.58 min) | 2,456.473 (40.94 min) | -38.5% (derived) |
| cases running, s | 3,667.1 | 2,358.97 | -35.7% (derived) |
| start delay, s | 554.1 | 109.7 | -444.4 (derived) |

The total and the gameplay stage also include a tooling change from the sibling branch (commit 6ad4c43505: each
selected scenario is validated once, which cut preparation from 231.7 to 21.2 s and case selection from 285.1 to
58.1 s). The time the cases run, 2,359 s against 3,667 s, is the figure that isolates the two cuts. The two runs started
at different machine loads (reference 2.51, final 7.99 one-minute average, partly the measuring session's own scans),
and a single run each is not a repeated measurement. All cases ran, none was missing, and 29,108 passed and 5 failed
on the final binary.

### Equivalence evidence

Four Necromancer runs (two per binary, 3,734 `result.json` each) were compared field by field. Every field that is
identical between the two runs of the unchanged binary (status, message, assertions, completed steps, `max_step_ms`,
step count and order, every step's status and `elapsed_ms`, and others) is identical between the unchanged and the
changed binary in all 3,734 scenarios, with three exceptions: the `server_version` string, a setup-stage count of
milliseconds (3 against 4 ms, in 1 or 2 scenarios depending on the pair) and one creature guid (1688 against 1689, in
the second changed run only).

`game_elapsed_ms` is about 350 to 500 ms higher per scenario on the changed binary (paired t of 29 to 40, against 9
and 5 between two runs of the same binary), and the scripted `elapsed_ms` is the same, so the extra game time falls
outside the steps. The cause is not established. Hypothesis, not verified: lanes that wait for real database work
request 3 ms steps, and faster ticks fit more of them into the same real wait.

Two verdict labels flipped once, in the first changed run only: `574138 swing_arms` ok to insufficient_trials and
`802121 behaviour_taken_hit half` ok to unmeasured, each from one trial event; the second changed run and both
unchanged runs give ok, and so does the final-binary control rerun. Two runs of the unchanged binary also differ by 5
status changes among the 2,644 Necromancer verdicts.

The 549 catalog scenarios that set an explicit phase (the ones cut A can reach) ran twice per binary: no scenario
failed on both changed-binary runs while passing on both unchanged-binary runs, and none the reverse; 454 passed on
all four runs, 81 failed on all four and 14 were unstable.

The limit: two runs per binary rule out a change that always breaks a scenario, not a small rise in the rate of a
rare failure (9 failure events on the unchanged binary against 13 on the changed one, over the 14 unstable ids, is
inside the variation seen between runs), and the field comparison covers one class.

### The owner's rule as it applies

With the test mode off, `Map::Update` evaluates `GameTime::IsSimulated()`, one relaxed atomic load
(`Simulation.load(std::memory_order_relaxed)`), per map update and then runs `resetMarkedCells();` as before.
`TestModeOffClearsMarkedCellsOnEveryFullUpdate` proves it. The harness cut is reached only through
`CoAGameplayTest::OnUpdate`, which returns unless `CoAGameplayTest.Enable` is set. The 7 `clock-*` scenarios also
pass on the real clock with the final binary.

## Cut E: not built

Cut E would have dropped frozen objects (outside every simulated phase) from the map's update list at the recheck,
for up to 11% of tick CPU (a hypothesis from the profile). It was not built: a dropped object returns to the list only
through `Map::AddObjectToPendingUpdateList`, and three re-entry paths were not covered:

- the harness adds the object's phase to the simulated phases (`Map::SetSimulatedUpdatePhases` only stores the mask),
  which every scenario that sets an explicit phase does; the unchanged code updates such an object from the next tick,
  the cut would not until a player's visibility pass reached it;
- the object changes its own phase into a simulated one, which calls only the single-object visibility overload
  that does not re-add it;
- an external relocation or the end of the test mode after an unfreeze, for the same reason.

Making each path exact needs a per-map record of the previous phase mask and a walk over the object store, or a side
container and a hook in `WorldObject::SetPhaseMask`: more inherited code than this change allows, and the result
would differ from the previous test mode. The option stays open for the owner.

## Known and pre-existing

Not caused by this branch; each fails or occurs on the unchanged binary too.

- The unit stage fails at `DailyQuestRepeatTest.cpp:95`, and the unit binary then crashes, so later suites do not run
  (the same failure is in two other worktrees' unit logs of 2026-11-27).
- 81 of the 549 explicit-phase catalog scenarios fail on both binaries on every run.
- The lane leak after the Cultist ritual scenario (`conformance-cultist-behaviour-804777-gossip-ritual-gossip-ritual`):
  later cases on that lane fail with an equipment-change error, the caster in combat with a creature left in the lane
  (3 cases in the control rerun).
- Templar 804930 (`conformance-templar-behaviour-804930-trigger`) fails intermittently: 4 of 5 passes on the
  unchanged binary, 3 of 5 on the final one, with the same message.
