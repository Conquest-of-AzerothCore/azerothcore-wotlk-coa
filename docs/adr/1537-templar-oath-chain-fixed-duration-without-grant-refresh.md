# 1537. Templar Oath Chain fixed duration without Follow Up grant refresh

- Status: accepted (supersedes the `Oath Chain` refresh-on-grant clause of ADR 1536 and issue #9506)
- Date: 2026-12-05

## Context

Analysis of 2,364 `Oath Chain` (`704576`) aura windows across archived live Ascension combat logs (2026-08-08 through 2026-08-31) shows that Follow Up Oath grants never extend or refresh `Oath Chain`'s remaining duration:

- `Oath Chain` (`704576`) starts on a fixed `15 s` base duration (`DurationIndex 8`), raised by `+5 s` via `Deep Meditation` (`300522`, to `20 s`) and `+20%` via `Oath Flow` (`705283`, up to `24 s`).
- Only `Titanstrike` (`806521` / `806834` / `806835` triggering `707896` below 35% target health) extends the active chain (`+3 s` per cast).
- Subsequent Follow Up casts add stacks to `704576` (up to its DBC cap of 10) and continue building Oaths without resetting `Oath Chain`'s timer; natural expirations occur `15–24 s` after the first Oath grant regardless of later Follow Ups.

On this server, commit `e249293b07` (#9506 / PR #9609) had changed `AscensionTemplar::GrantOath` to reset `Oath Chain` to `GetMaxDuration()` on every Oath grant. Once PR #14921 (ADR 1536) removed the hard 10-grant stop so each Oath stacks independently up to its DBC `StackAmount`, that per-grant refresh allowed a Templar to keep `Oath Chain` alive indefinitely and fill every Oath type (`10/10/10/11` = 41 stacks).

## Decision

- In `AscensionTemplar::GrantOath`, capture whether `Oath Chain` (`704576`) is already active and its remaining duration before casting `oath` and `704576`.
- When `704576` was already active, restore its pre-cast remaining duration after `Cast(player, player, 704576)` instead of resetting it to `GetMaxDuration()`, then call `SyncOaths(player)` to align all held Oaths to the chain's remaining timer.
- Only the initial Oath grant starts `Oath Chain` at `GetMaxDuration()`, and only `Titanstrike` extends an active chain.

## Consequences

- `Oath Chain` enforces its live `15 s`–`24 s` (`+3 s` per `Titanstrike`) fixed window, naturally bounding multi-Oath openers while keeping independent per-Oath stacking from ADR 1536.
- Updated `templar-oath-chain-refresh-9506.json`, `templar-oaths-share-chain-duration-9922.json`, `templar-oaths-independent-stacking.json`, and `docs/coa/templar-completion.md`.
