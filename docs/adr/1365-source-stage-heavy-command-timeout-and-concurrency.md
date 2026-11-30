# 1365. The source stage gives heavy commands a 240 s timeout and a concurrency cap

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: owner answer Q-r3-1 (2026-11-27): a per-command timeout of 240 s, and limit the concurrency

## Context

`tools/check_source.py` runs its commands in parallel, one worker per CPU, and gave each command 120 s. Three kinds
of command sit near that limit on a quiet machine and pass it when another build or gameplay run shares the CPU:
`test_kinds.py` (106 to 120 s), `test_coverage.py` (about 52 s alone, more under load) and the `snapshots.py check`
commands (50 to 77 s each, one per finished class). Ranger lanes saw `test_kinds.py` time out at 120 s in several
source runs and the snapshot checks time out under load; a timeout fails the stage, so the verdict depended on what
else the machine was doing. With 16 CPUs, about eleven heavy commands start together, so they also slow one another.

The snapshot checks also failed with `Disk quota exceeded` when `/tmp` was under a quota. They already generate into
`tempfile.TemporaryDirectory()`, which honours `TMPDIR`; only the documentation was missing.

## Options

- Raise the timeout of every command: hides a hang in the fast suites for four minutes.
- Raise the timeout of the heavy commands only, with no cap: still oversubscribes the CPU, so the heavy commands run
  slower together.
- Raise the timeout of the heavy commands only (owner's choice) and cap how many of them run at once.

## Decision

- `HEAVY_SCRIPTS` in `tools/check_source.py` names `test_kinds.py`, `test_coverage.py` and `snapshots.py`; those
  commands time out after `HEAVY_TIMEOUT` (240 s), all others after `COMMAND_TIMEOUT` (120 s).
- A semaphore lets at most `HEAVY_JOBS` (6, `--heavy-jobs N`) heavy commands run at once. The other commands keep the
  `--jobs` workers. The timeout starts when a command starts, not when it waits for a slot.
- `docs/coa/verification.md` states both rules and tells readers to point `TMPDIR` at a larger disk when `/tmp` has
  a quota. No code change for `TMPDIR`.

## Consequences

- A heavy command that is slow because of load no longer fails the stage until it passes 240 s; a hang in one still
  does.
- On a machine that is not busy, six heavy commands share the CPUs instead of eleven; `test_kinds.py` remains the
  longest command, so the stage wall time stays close to it.
- A stage with more finished classes adds snapshot checks, which queue behind the cap instead of adding contention.
- Tests: `tools/test_source.py` (timeouts per command kind, every snapshot command is heavy, the cap, the option).
