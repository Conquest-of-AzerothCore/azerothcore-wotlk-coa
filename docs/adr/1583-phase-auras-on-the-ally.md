# ADR 1583 — Phase auras on the ally of an ally_arm

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m6, lane T4 item T4-d (claim 388); shared tool change under O-12
- **Extends:** ADR 0170 (auras set around behaviour casts), ADR 1228 (striker), ADR 1579 (bound owned creature)

## Context

- Claim 388: Combat Symbiosis 805305 "Lasts for $d, or 20 attacks." The 20 charges (ProcCharges normalised to 20,
  `spell_proc` Charges 20, ProcFlags 349524 with melee auto attacks) are spent by the holder's damage; the
  `charges_per_attack` entry reads 18 charges after two attacks, but nothing showed the aura ending on its charges.
- The harness has no aura charges fixture (`set_aura` sets stacks only), so "set 1 charge, one attack, gone" needs a
  C++ change (G-39).
- A hasted holder needs a melee haste aura on the ally in the after phase only; `ally_arm` `ally_auras` are set in
  both phases and `phase_auras`/`after_auras` accepted only `caster`, `dummy`, `striker` and a bound creature.

## Considered options

1. A `set_aura` `charges` field in `CoAGameplayTest.cpp`: needs an owner go (G-39).
2. More ally attacks in one phase (`ally_attacks`): each waits 2000 ms, so 20 attacks outlast the 15000 ms duration.
3. `after_auras` on the ally: the control swings at 805305's own haste, the treatment at a far higher haste for the
   same 10000 ms. Chosen.

## Decision

- `phase_aura`: `on` and `by` may be `ally`.
- A `metric_delta` entry that sets an aura on or by `ally` needs an `ally_arm` with that ally, else it is refused.

## Consequences

- Claim 388 gets `805305 behaviour_metric_delta charges_end` (prove d2: the control's 7 measured swings leave the
  aura; the treatment's swings, computed at 396 ms or about 25 in 10000 ms, remove it inside its duration; ok in both
  runs).
- `test_phase_aura_refuses_an_unknown_unit` now names an unknown unit instead of `ally`.
- Entries without these values generate unchanged; finished classes regenerate byte-identical.
- Tests: `test_behaviours.py` (`PhaseAuraAllyTests`).
