# ADR 1623 — An internal cooldown gate can force its roll past certainty

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Runemaster mentor rulings M-5-8 and M-6-5 (lane T item T-12); shared tool change under O-12
- **Extends:** ADR 0702 (`internal_cooldown_gate` `forced_roll`), ADR 0752 (`forced_percent`)

## Context

- Steam Conjurer 805743 (claim 366, "Can only occur once every 3 sec.") has a 5% chance (ProcChance 5) and a
  `spell_proc` Cooldown of 3000 ms.
- `internal_cooldown_gate` takes `forced_roll` as a talent id only. That id forces the roll with the default
  SPELLMOD_CHANCE_OF_SUCCESS +1000%, which gives 5% x 11 = 55%. The judge's "the first cast fires exactly once"
  then depends on the roll (lot N gap 6).
- The `metric_delta` `forced_roll` already has a dict form with `forced_percent` (ADR 0752).

## Decision

- An `internal_cooldown_gate` `forced_roll` may be the `metric_delta` dict form `{talent, forced_percent}`, parsed by
  the same `forced_roll.parse`. The mutant then raises the roll by `forced_percent`, and the expectation model's
  `forced_roll` carries the percent, which the judge names in its explanation.
- `release_after_setup` is refused: the gate has no setup casts.
- A plain talent id keeps the +1000% mutant and the model unchanged.

## Consequences

- Claim 366 is judged with `forced_percent` 2000 (5% x 21 = 105%). Three casts of Weapon Engraving: Earth 653272
  at the dummy, 1500 ms and then 2000 ms apart. In prove p14, Wild Steam 803737 fired once on the first cast, did
  not fire on the second (1500 ms later) and fired once on the third (3500 ms after the first), in both runs.
- Entries with a plain id or no `forced_roll` generate and judge unchanged. Finished classes regenerate
  byte-identical (`snapshots.py check`).
- Tests: `test_icd_gate_forced_percent.py` (loaded by `test_behaviours.py`) covers the stated percent on the mutant,
  the contract and the model, the default kept for a plain id, the judge's explanation, and the refused forms.
