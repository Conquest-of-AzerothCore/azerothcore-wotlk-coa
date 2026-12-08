# ADR 1671 — A phase aura can be set on the enemy player

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-D item 1 (mentor M-13-1, claim 253 design 3);
  shared tool change under O-12
- **Extends:** ADR 0170 (`phase_auras`), ADR 1624 (phase auras on an area dummy)

## Context

- Overload Mechanical 707365, claim 253 "(8 sec vs players)": the only way to a Mechanical player is the Tinker's
  Build: Mechsuit 801384 (form 49, creature type Mechanical), which needs Scrap 801816 (`CasterAuraSpell`) and is
  dropped by the Tinker script when Scrap is 0 (`AscensionTinker.cpp`, `ExitMechsuit`, `Refresh`).
- `metric_delta` `phase_auras` named only the caster, the dummy, the striker and area dummies, so the enemy player
  could not be given Scrap; two earlier designs failed on that fixture, not on the server.

## Considered options

1. A harness change giving the enemy player a resource: no harness C++ is needed, the `set_aura` step already
   resolves any actor id.
2. Allow `enemy` as `on` and `by` in `phase_auras` and `after_auras` when the entry has `enemy_player_race`. Chosen.

## Decision

- `phase_aura_units` adds the id `enemy` (`ENEMY_PLAYER`) to the allowed units of an entry whose `enemy_player_race`
  is set. Auras are set in the same step position as every phase aura, before `enemy_casts_before` and the trigger.
- Entries without `enemy_player_race` still refuse `enemy`.

## Consequences

- Opt-in: an entry that does not name `enemy` generates the same scenario and verdict; Runemaster and Starcaller
  regenerate byte-identical.
- Test: `test_phase_aura_enemy_player.py`. Doc: `docs/behaviour-scenarios.md` (auras set around behaviour casts).
- Overload Mechanical `707365 player_ends` (enemy Tauren Tinker, Scrap x100, Mechsuit 801384): the aura is still on the
  player at 8.5 s and gone at 41 s, so the server gives a Mechanical player the full 40 s: alert in both runs, fix
  note `lot-t/fix-notes/td01-overload-mechanical-player-duration.md`.
