# ADR 1581 — Self-cast phase auras, a timeline on the bound creature and further ally targets

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m6, lane T4 item T4-b (claim 145); shared tool change under O-12
- **Extends:** ADR 1579 (phase auras on a `bind_owned` creature), ADR 1580 (`aura_timeline`), ADR 1493
  (`after_trigger_casts` at the ally)

## Context

- Claim 145: Graftbolts 560785 "stacking $u times" (808008, StackAmount 3, 6000 ms). Each effective heal rolls 25%
  (`Chance`, `AscensionTinkerEvents.cpp:194`); a success makes ZIGGI-6K cast 808008 on itself (`PetCast`,
  `AscensionTinkerEvents.cpp:15-23, 196`). No fixture forces the roll.
- The designs-m6 fallback: Med Pack 502536 ticks (1000 ms, periodic heals reach the proc) on six injured allies give
  about six rolls per second. Four gaps blocked it: `aura_timeline` opened only on the dummy (this entry has none),
  its holder could not be the bound pet, `after_trigger_casts` cast only at `ally`, and a phase aura that clears
  808008 must name ZIGGI as the aura's caster (the harness `set_aura` removes by caster).

## Considered options

1. A rate entry on the proc: it proves the 25%, not the cap.
2. Repair Shot every global cooldown at one ally: about 0.6 rolls per second; the chance of no proc inside one 6000 ms
   duration is about 0.3.
3. The three small extensions below, with 18 Med Packs on six allies (108 rolls). Chosen.

## Decision

- `phase_aura`: `by` may be the bound `owned_<name>` id when `on` is that id; the step then sends no `caster`, so the
  creature is the aura's caster.
- `aura_timeline`: the holder may be the `bind_owned` creature; without a dummy in the entry the timeline opens on the
  `bind_owned` entry.
- `after_trigger_casts`: `target` may be `ally2` .. `ally16`, within the entry's `ally_arm` `allies`.

## Consequences

- Claim 145 gets `808008 behaviour_metric_delta graftbolts_cap` (prove b1: 21 and 30 applications, at most 3 stacks,
  18 and 27 further applications at the cap; residual about 7e-5 per run with two rounds in 200000 simulated runs,
  three rounds used).
- Entries without these values generate unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_bind_owned.py`, `test_aura_timeline.py`, `test_after_trigger_casts.py`.
