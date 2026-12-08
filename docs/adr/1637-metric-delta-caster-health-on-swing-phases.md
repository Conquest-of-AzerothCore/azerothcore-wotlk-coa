# ADR 1637 — `swing_caster_health_pct`: caster health on `metric_delta` swing phases

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 1, lane T-3 item 2 (mentor batch M-3, M-3-6, gap G-E1); shared tool
  change under O-12
- **Extends:** `metric_delta` option modules (ADR 0582), the named point `attack_phase_steps` (ADR 1470)

## Context

- Savagery 800943: "While below 35% health, your auto attacks, Ancestral Strike, and Throw Weapon now grant Born in
  Blood" (claim 241). The server gate is `owner->HealthBelowPct(35)` in the Barbarian event aura
  (`AscensionBarbarianEvents.cpp:196-197`), spell_proc 800943 ProcFlags 69972 with a 2000 ms cooldown.
- `metric_delta` refuses `caster_health_pct` with `attack_swings` (`behaviours.py`, the caster-health check) and applies
  `caster_health` only in the cast steps, so no entry can swing at a stated health.
- Step 0 of the lane: trigger entries accept `caster_health_pct` only with the `cast` and `minion` actions
  (`triggers.py`, refused for `attack` with a unit test), and proc entries do not take it. So the gap needs a tool item.

## Options

1. An option module `swing_caster_health_pct` on the existing named point `attack_phase_steps`: set the health, read it
   back, and void the trial when the read is above the set percent.
2. Lift the `caster_health_pct` refusal for `attack_swings` in `metric_delta_scenario`: the read-back judgement would
   need a verdict hook that spec fields lack, and an option field cannot share a spec field's name.
3. Allow `caster_health_pct` on `attack` trigger entries: a trigger reads a rate, not the presence of a granted aura,
   and its refusal is pinned by a test of a finished class's entry form.

## Decision

Option 1 (`metric_delta_options/swing_caster_health_pct.py`). Each swing phase starts with `set_health` at the stated
share of the fixture maximum and a `health_pct` read; `disable_regeneration` is required, so nothing raises the health
before the swings; a read above the set percent, or a missing one, makes the verdict `unmeasured`. The caster's landed
main-hand hits are read before the attack and before the phase's reading, and a phase without one is `unmeasured` as
well (a one-interval phase lands one or two swings depending on where the swing timer stands, so the guard asks for at
least one). `caster_health_pct` and `caster_health` stay cast-only and are refused beside the option. Absent, nothing
changes.

## Consequences

- `conformance.py generate` on the 17 class files (12-15, 17-21, 23, 25-31), before and after, without the new
  entries: every scenario file and manifest is byte-identical (`diff -r`).
- Barbarian proof (prove, two runs, both ok): Savagery `auto_attack_low_health` reads Born in Blood 560521 0 then 1 at
  30% health, `auto_attack_high_health` 0 and 0 at 60%; each read 30% (60%) health before the swings, with one or two
  landed main-hand hits per phase.
- Unit tests: `metric_delta_options/test_swing_caster_health_pct.py` (run by `test_kinds.py`).
