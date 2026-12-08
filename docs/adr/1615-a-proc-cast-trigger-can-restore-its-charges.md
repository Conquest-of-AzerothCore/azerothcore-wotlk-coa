# ADR 1615 — A proc cast trigger can restore its charges

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Runemaster mentor ruling M-2-8 (lane T item T-1); shared tool change under O-12
- **Extends:** ADR 1533 (`restore_charges` on `hit_ratio` and `crit_rate`), ADR 0700 (`base_mana_per_attempt`)

## Context

- Runeblade 573447 has 3 charges with a 6 s recharge. A proc entry triggered by it casts every attempt at the cast
  interval with a cooldown reset, which does not restore charges, so after the third cast most attempts fail
  `SPELL_FAILED_NOT_READY` (67): Spellfire Runes 801511 (claim 312, lot R p12/p13) read 4163 trials of the 10618
  its band needs while 11824 casts failed. Power Overwhelming 707876 (claim 264, Runeblade leg) and every other
  proc rolled by Runeblade are blocked the same way.
- The harness `restore_charges` step exists; procs used it only for a `spell_charges` entry (`procs.attempt_fixtures`),
  triggers for an opt-in `restore_charges` key (`triggers.py`), hit ratios since ADR 1533.

## Considered options

1. Wait for the recharge between attempts: three to six times slower per trial; Spellfire Runes would need about
   150 parts.
2. Restore the charges before every cast, opt-in, as triggers and hit ratios do. Chosen.

## Decision

- A proc entry takes `restore_charges: true`. Every cast of its `cast` trigger (baseline arm, critical control arm
  and trials) starts with `{"action": "restore_charges", "actor": "caster", "spell": <trigger>}` among the attempt
  fixtures, before the attempt auras.
- The rule states it. The key is refused unless `true` or `false`, off a `cast` trigger, and on a `spell_charges`
  entry, which restores the charges already. A trigger without native charges fails the step at run time.
- The judges are unchanged.

## Consequences

- Spellfire Runes 801511 (Runeblade leg, claim 312) and Power Overwhelming 707876 (Runeblade leg, claim 264) can be
  proved at the global cooldown.
- Entries without the key generate unchanged; no finished class sets it on a proc entry, so finished classes
  regenerate byte-identical (`snapshots.py check`).
- Tests: `test_proc_restore_charges.py` (loaded by `test_procs.py`): the restore precedes every baseline and trial
  cast, it is the only change to the scenario, and the refusals.
