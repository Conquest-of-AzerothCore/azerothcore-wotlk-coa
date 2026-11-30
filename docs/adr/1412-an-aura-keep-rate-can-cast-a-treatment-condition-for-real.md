# 1412. An aura keep rate can cast a treatment condition for real

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, mentor ruling M-r6-9 (b) (Reaper lot A claim 299); shared tool change under O-12
- Extends: ADR 0672 (`aura_keep_rate`) and ADR 1278 (`aura_stacks`)

## Context

Harvest Time 803995: "gives your spells that require Soul Infusion a $s2% to not consume the effect for $d." The
server rolls `abs(803995 Effect[1])` = 50% only while the caster has Harvest Time (`HarvestTimePreserves`,
AscensionCompat.cpp:3920-3931), for a spell whose `CasterAuraSpell` is Soul Infusion 803031. `aura_keep_rate` sets only
the kept `aura` and the control's `control_auras`; it had no way to hold a condition on the caster in the treatment
arm, and its control is another spell that must keep the aura every time (lot A gap, claim 299).

## Options

- `set_aura` of 803995 before each trial: refused by the mentor (the condition must be the real cast).
- Opt-in `treatment_setup_casts`, cast for real on a schedule from the DBC duration, read before every trial, with the
  consumer itself as a control that must keep nothing (mentor M-r6-9 b).

## Decision

`aura_keep_rate` takes `treatment_setup_casts` (distinct spell ids, not the kept aura). They are learned; the treatment
arm casts them at the caster through the harness cooldown clear and a real cast before its first trial and again before
any trial that would end later than 500 ms (`CAST_MARGIN_MS`) before the shortest of their durations. Every treatment
trial reads each on the caster before its cast; a trial without one is left out (`setup_absent` in the detail). With
the field, `control_spell` must be the consumer, cast before any setup cast, and the control alerts when any control
cast keeps the aura (expected 0 kept). The treatment rate, its band and its Wilson interval are unchanged. Without the
field the scenario, the control rule and the verdict are unchanged.

## Consequences

- Tests (kinds/test_aura_keep_rate.py, `AuraKeepRateTreatmentSetupTests`): real casts before and between treatment
  trials, a read before every consumer cast, no fixture of 803995; control kept 0 passes and 1 alerts; absent setups
  are no trials; malformed lists and a control spell other than the consumer refused.
- Finished-class entries do not set the field; their generation and snapshot digests do not move.
- Sizing: at 50% `procs.band_trials_needed` asks 10,618 counted treatment trials (the mentor brief said about 4,150 per
  arm), so the entry pools parts; below that the verdict is G-20 step 1 (`insufficient_trials`).
- Documented in `apps/coa-gameplay-test/conformance/docs/kinds/aura_keep_rate.md`.
