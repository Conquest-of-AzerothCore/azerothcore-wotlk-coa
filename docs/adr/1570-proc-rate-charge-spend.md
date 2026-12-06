# ADR 1570 — A proc rate can count charges refreshed in another spell's pool

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decision M-4-6 and designs-m4 (lane T2 item T2-a, designs-m3 T2-a); shared tool
  change under O-12
- **Extends:** the `spell_charges` proc event (Battle Engineer 806629, the same-spell precedent)

## Context

- Tinker claim 227, Rapid Fire Healing 705803: "Casting Repair Shot or Emergency Heal now has a $h% chance to refresh
  a charge of Beacons." The handler restores one charge of category 13, the Beacons' shared pool
  (`AscensionTinkerAbilities.cpp:223-224`), when Repair Shot 801707 or Emergency Heal 802684 is cast.
- The `spell_charges` event requires the proc spell to be the trigger: the pool is restored before each cast, the
  trigger spends one charge, and a refresh leaves the pool full. A Repair Shot spends no Beacon charge, so a full
  pool hides the refresh.

## Considered options

1. A behaviour scenario per attempt: no rate judge.
2. Leaving the pool spent across attempts: the 15 s recharge refills it between reads.
3. `charge_spend` on the `spell_charges` event: each attempt restores the other pool, spends one charge with one
   cast of that spell, then casts the trigger and reads the pool. Chosen.

## Decision

- `charge_spend` is `{"spell": id}`, equal to `proc_spell` and different from the trigger spell, on a cast trigger
  with the `spell_charges` event. The part learns the spell; each attempt restores its charges, sets its base mana,
  casts it with no target and waits its interval (added to the attempt interval) before the trigger cast; the charges
  are read on that spell. Its completed casts, read once per part, replace the trigger casts in the refund term:
  events = summed charges + spending casts - pool x attempts.

## Consequences

- Claim 227 gets a band proc rate entry (Repair Shot at the ally, effective-heal trials, Build: Restorative Beacon
  801801 as the spending cast).
- Without `charge_spend` the steps, model and judge are unchanged; finished classes regenerate byte-identical.
- Tests: `test_procs.py` `ChargeSpendTest`.
