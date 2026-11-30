# 1381. An internal cooldown gate can be triggered by kills

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: the `internal_cooldown_gate` behaviour kind (`behaviours.icd_gate_scenario`,
  `docs/behaviour-scenarios.md`, Internal-cooldown-gate scenarios)

## Context

Ranger Falcon Diving 520783 (claim 66): "Can only occur once every 4 sec." Its `spell_proc` row
(`rev_20260921_40_ranger_dead_procs.sql`) procs on `PROC_FLAG_KILL` with `PROC_ATTR_REQ_EXP_OR_HONOR` and a 4000 ms
`Cooldown`, which `Aura::PrepareProcToTrigger` turns into an aura proc cooldown. `internal_cooldown_gate` drove its
three attempts with casts or a striker's casts only, at half the cooldown and then past it plus a margin, so a kill
proc could not be gated, and a half-cooldown probe leaves a gate up to 50% short undetected. `proc_gate_interval`
(ADR 0663) reads event streams (damage, heal, energize); a kill has no stream (tool12 U13). The harness already has
the kill: `attack_nearby` with `kill` (`CoAGameplayTest.cpp`, `Unit::DealDamage` on the nearest living creature of an
entry), and `Unit::Kill` hands the killer `PROC_FLAG_KILL` (`Unit.cpp:15738`). No harness change.

## Decision

- `closed_gap_ms` (optional, any trigger): the first gap; the second becomes
  `internal_cooldown_ms - closed_gap_ms + reopen_margin_ms`. Absent, the half-cooldown gap is unchanged.
- `trigger_actor: "kill"`: three dummies (creature 36 at 3, 5 and 7 yd) are the victims, each attempt is the caster's
  killing blow on the nearest living one, and the caster's `game_time_ms` is read right after each kill. It takes
  `closed_gap_ms` and refuses `trigger_spell`, `target`, `forced_roll`, `dummy_distance`, `force_crit`,
  `restore_charges` and `caster_health_pct`.
- Timed judge (models with `time_labels`, kill route only): the first kill fires exactly once, else `alert`. The
  refused kill lies at least 95% and the answered one at most 105% of the cooldown after the first (G-19 band), so the
  gate lies in a bracket inside the band: `ok`. The expected outcome with a probe outside the band is `unmeasured`; a
  kill answered below 95% or refused above 105% alerts, and so does a third kill firing more than once.
- Evidence stays `behaviour_internal_cooldown_gate` (behaviour).

## Consequences

- Entries without `closed_gap_ms` or the kill route generate and judge as before (no `time_labels`): classes 13, 14,
  15, 19 (and 19 with `--stack`), 23, 25 and 27 regenerate byte-identically (tool16).
- Tests (`test_behaviours.py` `IcdGateKillTests`): three killing blows on three dummies with a game-time read after
  each, gaps 3900 and 200 ms, no cast step; the refusals; the spec parser without a trigger spell; a cast trigger
  keeps its half gap and reads no game time, a `closed_gap_ms` narrows it; the timed judge: `ok` inside the band,
  `unmeasured` for probes outside it, `alert` for an early fire, a late refusal or a missing first fire, and a
  missing game-time read reported.
- Ranger tool16 prove-02: see `flow/tool16/progress.md` (entry `flow/tool16/entries-falcon-diving-gate.json`).
