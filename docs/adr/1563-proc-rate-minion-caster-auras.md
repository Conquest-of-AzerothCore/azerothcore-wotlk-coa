# ADR 1563 — A minion proc rig can hold caster auras through its windows

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decisions M-4-6 and designs-m4 (lane T2 item T2-b); shared tool change under O-12
- **Extends:** ADR 0340 (minion procs)

## Context

- Tinker claim 426, Combat Crafter 807499: "While in your Mechsuit, damage dealt by your summons now has a $h% chance
  to grant you $707579q1 Scrap". `DeviceEvent` rolls it only while `player->HasAura(Mechsuit 801384)`
  (`AscensionTinkerEvents.cpp:40`). The suit drains 5 Scrap a second and `Refresh` ejects the caster at 0 Scrap
  (`AscensionTinker.cpp:349-350`).
- Two designs failed (M-4-6): `flat_chance_rate` with Ziggi's casts as trials (events over trials 0.42) and a
  Gatling Gun trigger (0 trials). The minion proc rig counts every damage event of a summon as a trial, but it has no
  fixture that keeps the owner in a state for the whole run.

## Considered options

1. A held cast of the Mechsuit before the trials: the real suit cast needs Scrap and its drain ends the suit inside a
   part.
2. `minion_auras` on the caster: they belong to the minion and are removed and set again each window.
3. A `caster_auras` list on the minion rig, set (not removed) before the attack and before every refresh window.
   Chosen: the harness `set_aura` step exists, the baseline arm gets the same state.

## Decision

- Optional key `caster_auras` (`[{"spell", "stacks", "source"}]`, `stacks` a positive integer) on a proc_rate entry
  with a minion trigger, with a positive `minion_aura_refresh_ms`. Each item becomes a caster `set_aura` step at its
  stack count before the attack and before every window, in the baseline and the measured arm.
- The trigger kinds refuse the key (only the proc_rate kind reads it). The rule names each aura, its stacks and the
  refresh.

## Consequences

- Claim 426 has a rig (Sentry Turret 50046 shots as trials, 707579 casts as events, baseline 0 events before the
  learn); its counted pair is a controller long run.
- Without the key the steps, rule and model are unchanged; finished classes regenerate byte-identical.
- Tests: `test_minions.py` `MinionCasterAuraTest`.
