# ADR 1566 — A cast-triggered proc can read its events on a minion raised once

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decisions M-4-6 and designs-m3/m4 T2-b (lane T2); shared tool change under O-12
- **Extends:** ADR 0340 (minion procs), the effective-heal trials of the proc_rate kind

## Context

- Tinker claim 142, Graftbolts 560785: "Effective healing done now has a $h% chance to grant your mechanical pet
  Graftbolts". The roll is on the player's effective heal (`AscensionTinkerEvents.cpp:130`) and the event is a cast of
  808008 by every Permanent device (`PetCast`, `AscensionTinkerEvents.cpp:15-24, 196`).
- The proc_rate kind reads minion events (`event_actor: "minion"`) only with a minion trigger, whose trials are the
  minion's own hits. The effective-heal trials (`trial: "effective_heal"`) need a cast trigger at the ally. Lot I
  proved only the existence arms (pass 4 gap).

## Decision

- Optional key `event_minion` (`{"spell", "entry", "source", "learn" (optional)}`) on a `cast` trigger with
  `event_actor: "minion"`. The minion trigger's setup steps raise `entry` with `spell` once, before the baseline arm
  and the learn (`SETUP: the <entry> minion is raised`), and the event steps read on `entry`. The trials, fixtures and
  heal guards of the cast trigger are unchanged. The setup waits count in the part budget and the scenario time.

## Consequences

- Claim 142 has a rig (Repair Shot 574152 heals on the ally at 1 health, 808008 casts by ZIGGI-6K 500481); its
  counted pair is a controller long run.
- Without the key nothing changes; finished classes regenerate byte-identical.
- Tests: `test_procs.py` `EventMinionTest`.
