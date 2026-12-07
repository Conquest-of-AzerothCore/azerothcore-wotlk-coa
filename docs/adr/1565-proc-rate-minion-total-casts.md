# ADR 1565 — Minion proc events can count triggered casts that send no spell-go packet

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decisions M-4-6 and designs-m4 (lane T2 item T2-b); shared tool change under O-12
- **Extends:** ADR 0340 (minion procs)

## Context

- I'm The Creator Now 503534 (claim 56) has the device cast 503549 on its owner (`AscensionTinkerEvents.cpp:45-46`);
  Graftbolts 560785 (claim 142) has the pet cast 808008 (`AscensionTinkerEvents.cpp:196`). Neither proc spell has a
  `SpellVisual`, so the triggered cast sends no `SMSG_SPELL_GO` (`Spell::IsNeedSendToClient`, `Spell.cpp:8450-8456`).
- The first smoke run read 0 `spell_go_count` events in 117 turret trials (expected about 47 at 40%) and 0 in 153
  heals (expected about 38 at 25%).
- The harness metric `owned_creature_total_cast_count` (`ProcCounter::OwnedEntryCastCount`) counts every cast of an
  owned creature entry from the spell handler, triggered casts included; lot I already used it for 808008.

## Decision

- `event_metric: "owned_creature_total_cast_count"` is accepted with `event_actor: "minion"`; its event steps read
  the proc spell on the minion entry with `cumulative: true` (every raised creature of the entry, from the scenario
  start, like the other cumulative event reads that the baseline arm is subtracted from).

## Consequences

- The second smoke run read 46 of 117 (503534) and 41 of 153 (560785) events.
- Entries with other event metrics are unchanged; finished classes regenerate byte-identical.
- Tests: `test_minions.py`
  `MinionCasterAuraTest.test_cumulative_minion_casts_count_triggered_casts_of_every_raised_minion`.
