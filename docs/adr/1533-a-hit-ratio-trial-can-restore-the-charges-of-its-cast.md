# ADR 1533 — A hit-ratio trial can restore the charges of its cast

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-11-B4 (tool item T10-2); shared tool change under O-12
- **Extends:** ADR 0173 (`crit_rate`), ADR 0195 (`hit_ratio` parts and rates)

## Context

- Claims 203 and 220 (Gore 680944 critical strike chance +30 and +60 points) need about 3,640 to 4,055 Gore hits
  per arm (lot E7a, prove e10b). Gore has 2 charges with an 8 s recharge, and `hit_ratio_cast` resets the cooldown,
  not the charges, so a trial at the global cooldown lands no hit once the charges are spent (e10: 42 landed hits of
  200 casts per arm), and a trial at the charge cadence takes 8.1 s (Q-e7a-2).
- The harness already has a `restore_charges` step (`CoAGameplayTest.cpp`, `RestoreSpellCharge` to the spell's
  native maximum), used by the trigger attempts (`triggers.py`), the proc charge pools (`procs.py`) and
  `avoided_charge_restore`.

## Considered options

1. Wait for the recharge in every trial (`wait_ms` 6600): about 5 times slower, so the counted pair exceeds 90 min.
2. Restore the charges before every trial cast (M-11-B4). Chosen, opt-in.

## Decision

- A `hit_ratio` or `crit_rate` entry takes `restore_charges: true`. Every trial cast of both arms
  (`hit_ratio_cast` of the observed spell or `cast_spell`, and the second cast of `second_hit_expected`) starts with
  `{"action": "restore_charges", "actor": "caster", "spell": <cast spell>}` before its power and `reset_cooldown`
  steps. Warmup casts and arm lead casts are not restored.
- The contract states it. The key is refused unless `true` or `false`, with swings, and with a casting unit other than
  the player (the harness acts on the player). A spell without native charges fails the step at run time.
- The judges are unchanged.

## Consequences

- E8b can pilot 203 and 220 with `restore_charges` at the global cooldown and size the pooled pair (ADR 0195 parts).
- Entries without the key generate unchanged; no finished class sets it on a `hit_ratio` or `crit_rate` entry, so
  finished classes regenerate byte-identical.
- Tests: `test_hit_ratio_restore_charges.py` (loaded by `test_behaviours.py`): the restore step precedes every
  `crit_rate` and `hit_ratio` trial cast, entries without the key are unchanged, the refusals; seeded +30 points with
  restored charges is ok, a mutant server without the critical bonus alerts.
