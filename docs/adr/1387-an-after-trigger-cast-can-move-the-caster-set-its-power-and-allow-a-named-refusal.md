# 1387. An after-trigger cast can move the caster, set its power and allow a named refusal

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 1161](1161-after-trigger-casts-can-run-in-the-control-phase-and-keep-a-cooldown.md) (after-trigger
  casts), [ADR 1207](1207-a-metric-delta-can-void-its-trial-on-a-refused-cast.md) (void on cast failure)

## Context

Ranger Highwayman 707744 (claim 253): "Direct critical strikes while behind your target increase your haste by
$704545s1% for $704545d, or for your next 2 attacks." The haste aura 704545 carries two charges (`spell_proc` 704545
Charges 2, ProcFlags 340, HitMask 0), and each landed weapon attack spends one. The claim was data only: the entry
`two_attacks` reads `aura_charges` 2 after the granting strike, a readback. Reading the charges being spent needs
attacks after the grant that do not grant again. Highwayman procs on every direct critical strike from behind
(`aura_ascension_ranger_highwayman::CheckProc`, `AscensionRangerTalents.cpp`). Under `force_crit`, each follow-up
strike from behind therefore refreshes the two charges (Ranger s6b). From in front, it does not (`no_haste_front`
proves this). `after_trigger_casts` (ADR 1028, 1161) had no way to move the caster before a follow-up cast. It also
had no way to pay for it: Wild Strike costs 50 focus, and the trigger has already spent its own `cast_power`.

Two more facts came from the runs. With the default Daggers set, a single Wild Strike from in front removed the aura
(tool17 prove-03): its Effect[1] triggers Wild Strike (Off Hand) 560962, so one cast is two weapon attacks. The
entries therefore wear the Polearm set, where a Wild Strike is one attack. There, every Wild Strike's 560962 is
refused with SPELL_FAILED_DONT_REPORT (27) because no off-hand weapon is equipped (prove-04, one refusal per Wild
Strike). `void_on_cast_failure` (ADR 1207) voided the trial for that refusal, which the fixture itself causes.

## Decision

- Per after-trigger cast, an optional `relocate_dx` moves the caster along x after the delay and before the cast
  (the harness `relocate` step). It is nonzero and at most 20 yd: `run.py` `validate` refuses a relocate offset
  beyond 20 (`run.py:933-934`), so the option never writes a step the scenario validator rejects.
- Per after-trigger cast, an optional `set_power` (`{"power": type, "value": n}`) sets the caster's power after the
  delay and before the cast.
- Both fixtures need `in_before: true`. The control phase then makes the same cast with the same move and power, so
  the two phases differ only by the gate. After the last cast of each phase, one relocate step moves the caster back
  by the sum of its moves (at most 20 yd). The next phase therefore casts its trigger from the same place.
- A fixture is refused when it would feed the measured quantity. `set_power` is refused for a claim about mana, cost
  or a resource, as `refill_power_after_setup_casts` is. `relocate_dx` is refused for a claim about range, distance,
  position or movement: a quote that names them, or a distance, movement, speed or root metric.
- The steps come in this order: the delay, the move, the power, the cooldown reset, the required aura fixtures, then
  the cast. The contract names both fixtures.
- `void_on_cast_failure` also takes `{"except": [[spell, reason], ...]}`. Refusals of a named spell with the named
  reason do not void the trial, and the contract names them. Any other refusal still voids it.

## Consequences

- Casts without the keys keep their steps and contract. Classes 13, 14, 15, 19 (and 19 with `--stack`), 23, 25 and
  27 regenerate byte-identically (tool17).
- Highwayman `one_attack_left` (one front strike: the aura is still there, 1) and `two_attacks_spent` (two front
  strikes: the aura is gone about 3.7 s after the grant, inside its 5000 ms, 0) read the charges through the aura's
  presence, an event read. The trigger and the follow-ups are forced crits; only the side changes.
- Review (coordinator, 2026-11-29) asked for three changes, all applied: the position guard symmetric to the
  resource guard; the bound aligned from 40 to 20 on the validator's; control and treatment symmetry. The first
  design applied both fixtures in the treatment phase only. `relocate_before_trigger` (ADR 0713, `MAX_SHIFT_YD` 40)
  keeps its own 40 yd bound, which the validator would refuse above 20. That is an observation, not changed here.
- Tests (`metric_delta_options/test_after_trigger_casts.py` `AfterTriggerCastMoveAndPowerTests`): the order of the
  inserted steps in both phases and the move back; a scenario equal to the plain one apart from those steps; two
  moves undone by one step; the contract wording; the 20 yd bound accepted by `run.validate` and 20.5 refused by both
  the validator and the option; a total move above 20 refused; malformed moves and powers refused; either fixture
  without `in_before` refused; each fixture refused for a claim it would feed, and accepted for a claim about
  something else. `test_void_on_cast_failure.py`: a named refusal does
  not void, while another spell, another reason or an added refusal still does; `true` keeps its model and contract;
  malformed exceptions are refused.
- Ranger tool17 prove-03: see `flow/tool17/progress.md` (entry `flow/tool17/entries-highwayman-two-attacks.json`).
