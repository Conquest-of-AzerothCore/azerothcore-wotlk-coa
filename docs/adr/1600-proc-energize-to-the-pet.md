# ADR 1600 — Proc energize amounts restored to the pet

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m9, lane T6 item T6-c (claim 143); shared tool change under O-12
- **Extends:** proc `energize_amounts`

## Context

- Graftbolts 560785 "Restores $808008s3% maximum mana to your pet" (claim 143): the proc makes every owned
  permanent device cast Graftbolts 808008 on itself (PetCast, AscensionTinkerEvents.cpp:15-24, 196). 808008
  Effect[2] is ENERGIZE_PCT of mana, BasePoints 14 + 1 = 15%, and every effect targets the casting ally
  (AscensionTinkerContracts.cpp:225-232).
- `energize_amounts` read the caster's energize logs and the caster's maximum power only.
- The harness already reads energize logs by the current pet (`spell_energize_total` / `_count` with `pet: true`)
  and the pet's maximum (`pet_max_power`).

## Options

1. A metric-delta entry on the pet's mana before and after a forced Graftbolts: needs proc forcing and a mana
   deficit; the amount per application is not isolated.
2. An optional `"recipient": "pet"` on an energize amount: the same per-energize judge (total equals count times
   `floor(max x percent / 100)`), reading the pet's logs and maximum. No proc forcing; the proc's own trials give the
   applications.

## Decision

Option 2 in `procs.py` (`energize_steps`, `energize_expectations`); the judge is unchanged.

## Consequences

- Graftbolts proved 2026-12-06 (prove c1): 243 restored per energize against floor(15% x 1620) = 243, over 4749 and
  4648 energizes, ok in both runs; the 25% proc rate stayed ok (0.2544 and 0.2490).
- Entries without `recipient` generate the same steps and rules as before; finished classes are unchanged.
