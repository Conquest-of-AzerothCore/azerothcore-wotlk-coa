# ADR 1625 — A proc entry can stop the native roll of a held aura

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Runemaster mentor ruling M-10-4 (lane T item T-16); shared tool change under O-12
- **Extends:** ADR 0702 (`forced_roll`, the opposite direction), the harness `spell_mod_mutant` step

## Context

- Decoder 706523 (claim 234, "Your Elemental Burst and Runeblade now have a $h% chance to instantly trigger your Weapon
  Engravings") casts the payload of each held engraving on a 20% roll (`TriggerRunemasterWeaponEngravings`,
  `AscensionRunemasterBrand.cpp`).
- A held engraving aura (Fire 653211 and the others) also rolls its own 30-40% on the same Elemental Burst damage and
  casts the same payload, so a payload count per cast mixes both rolls and cannot read 20% (lot E gap 10).
- The harness already accepts a SPELLMOD_CHANCE_OF_SUCCESS (op 18) mutant down to -100%, and `Aura::CalcProcChance`
  applies op 18 to the aura's own id, so -100% makes that roll fail every time.

## Considered options

1. `proc_rate_delta` (nested proc rate) on the engraving: needs about 12000 attempts per phase and is documented as flaky.
2. Hold no engraving roll by other means: none exists; `forced_roll` only raises a roll.
3. Opt-in `suppressed_rolls` on a proc entry: a -100% chance mutant per listed aura. Chosen.

## Decision

- A proc entry takes `suppressed_rolls`, a non-empty list of spell ids, each once, other than the proc aura. Each id
  gets `{"action": "spell_mod_mutant", "spell": <id>, "op": 18, "percent": -100}` right after the settle steps.
- At the end the owner aura of the mutants is set to 0 stacks and an `assert` (`SETUP: suppressed rolls released`)
  reads `spell_mod_mutants` equal to 0, so a mutant left behind fails the scenario.
- The contract and the rule state it. The key is refused unless a list of positive ids other than the proc aura, once
  each, on a `cast` trigger without `volley_icd` and in one stream. The judges are unchanged: the baseline arm (the
  engraving held, the proc talent not learned) and the trials both count the payload casts, so a roll that the mutant
  did not stop shows as events in the baseline.

## Consequences

- Decoder 706523 can be judged as a plain `proc_rate` entry: payload 653210 casts per Elemental Burst against 20%,
  after a baseline that must read 0 casts.
- Entries without the key generate unchanged; no finished class sets it, so finished classes regenerate byte-identical
  (`snapshots.py check`).
- Tests: `test_proc_suppressed_rolls.py` (loaded by `test_procs.py`): the mutant per id and where it sits, the release
  and read-gone assert, the fixtures being the only change, and the refusals.
