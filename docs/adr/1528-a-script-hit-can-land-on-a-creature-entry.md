# ADR 1528 — A script hit can land on a creature entry

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-9-E1 item 5 (tool item T8); shared tool change under O-12

## Context

- Spiked Chains 704987 (claim 148): "Your Chainwhip now deals ... additional Physical damage, increased by $s2% on
  Humanoids." The server raises the 806219 hit on a Humanoid target (`target->GetCreatureType() ==
  CREATURE_TYPE_HUMANOID`, `AscensionXorothContracts.cpp`). The `script_hit` dummy is the stock dummy entry, so the
  Humanoid half could not be read (lot K4 gap).
- M-9-E1 item 5 is conditional: only if the fixture code already builds a creature by entry for that kind. The
  `script_hit` builder already places its receiver from `creature_fixture` (an `entry` field) and its strikers by
  `striker_entry`, and `crit_guarantee`, `metric_delta` and `cost_gate` already replace the dummy's entry.

## Considered options

1. A Humanoid aura or a type change on the stock dummy: no such harness step exists (harness C++).
2. An opt-in `target_entry` that replaces the dummy receiver's creature entry. Chosen.

## Decision

- `target_entry: <entry>` on a `script_hit` entry sets the `entry` of the dummy receiver's creature fixture, adds
  "The dummy is creature entry N." to the contract and records the entry in the model. Health, level, distance and the
  armor, view level and resistance reads stay as for the dummy, so mitigation is read from the creature placed.
- The stated factor is the entry's `multiplier` (1 + $s2 / 100); the entry author cites the entry's
  `creature_template.type` (M-9-E5: Kobold Vermin 6, type 7 to confirm).
- Refused: an entry that is not a positive integer, or a receiver other than the dummy.

## Consequences

- Lot E6c can write the 148 Humanoid entry.
- Entries without the key are unchanged; no finished class sets it, so finished classes regenerate byte-identical.
- Tests: `test_script_hit_target_entry.py` (the dummy placed as the entry with the contract line and model field, the
  stock entry without the key, refusals; hits at the stated factor are ok and a mutant without the Humanoid factor
  alerts).
