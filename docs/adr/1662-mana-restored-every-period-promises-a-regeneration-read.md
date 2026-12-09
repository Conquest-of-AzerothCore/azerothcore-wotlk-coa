# ADR 1662 — Mana restored every period promises a regeneration read

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer mentor ruling M-5-14 item 4 (lane T item T-4, lot U gap G-U-2); shared tool change
  under O-12

## Context

- Call of the Wind 503323 (claim 334) and Greater Call of the Wind 680291 (claim 141): "restoring $s1 mana every 5
  seconds for $d." The entries `regen_ally` / `regen_caster` read the exact +6.6 mana per second (33 per 5 s) on the
  grouped ally and the caster (`mana_regen`, own-cast contrast, ok in both runs), but the rows audit as data: the
  `mana_regen` promise words name only "mana regeneration".

## Considered options

1. Rewrite the claim words in the ledger: a ledger text change for a tool limit.
2. Add "restor\w* \S+ mana every" to the `mana_regen` promise words. Chosen.

## Decision

- `coverage.STATE_PROMISES['mana_regen']` is `mana regenerat\w*|restor\w* \S+ mana every`: "restoring $s1 mana every
  5 seconds", "restores 33 mana every 5 sec." promise the read; "Restores $s1 mana." and "restoring $s1 health
  every" do not.

## Consequences

- A promise word cannot be opt-in. Guard 1: the ledger texts of the 16 finished classes, Bloodmage and Stormbringer
  (20755 texts) matched against the old and the new words: rows reached in Cultist, Sun Cleric (both judged by
  `mana_regen_interrupted`, words unchanged), Tinker (claims already behaviour), Primalist and Runemaster (judged by
  `power` / `aura_amount`, not `mana_regen`). Guard 2: `conformance.py audit` of the 16 finished classes on their
  count-of-record verdicts (coa-conformance-records) before and after: every count and every clause row identical.
- Stormbringer claims 334 and 141 move from data to behaviour.
- Test: `test_coverage.py` `ManaRegenPromiseTest.test_mana_restored_every_period_promises_the_regeneration_read`.
