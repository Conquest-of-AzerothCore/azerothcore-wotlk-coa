# ADR 1616 — Critical proc trials can exclude the echo casts of the trigger

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Runemaster mentor ruling M-2-8 (lane T item T-2); shared tool change under O-12
- **Extends:** ADR 1250 (`critical_trials`)

## Context

- Primordial Echoes 705572 (claim 190): a critical Primordial Blast 502827 has a 40% chance to cast 547525, whose
  `SPELL_EFFECT_ASCENSION_TRIGGER_SPELL_DELAYED` casts 502827 again 500 ms later (`SpellEffects.cpp:1076-1115`).
  That echo lands a critical hit of 502827 which does not roll again. `critical_trials` counts every critical landed
  hit of 502827, so the echoes inflate the trials: lot R p10 read 9534 procs in 32262 trials (0.2955) against 40%.
- `trial_readings` with `minus_events` cannot be combined with `critical_trials` (`proc_critical.py`), and the events
  are not the echo hits: in p10, 9534 casts of 547525 gave 8358 casts of 502827 beyond the 23904 direct ones, so
  subtracting the events reads 0.419, while the casts give 9534 / 23904 = 0.3988.
- The harness cannot attribute a landed hit to a direct or a triggered cast, and its player `spell_cast_count`
  counts both. A harness change needs a mentor note first (lane T rule).

## Considered options

1. Subtract the proc events (`minus_events`): wrong whenever an echo cast does not happen (12% in p10).
2. A harness filter for triggered casts or hits: a C++ change for one claim.
3. Derive the echoes from what the harness reads: the casts of the trigger less its completed direct casts, the
   direct casts being the scenario's cast steps less the refused casts the run reports (the `exclude_trigger_casts`
   precedent). Chosen.

## Decision

- `critical_trials` takes an optional `exclude_spells`: a non-empty list of spells other than the trigger, each
  once, whose casts cast the trigger again. Each part reads `spell_cast_count` of every listed spell, and the model's
  `critical_exclusions` holds the trigger's casts label, the number of direct cast steps of the trigger in the part
  and the excluded labels.
- The judge subtracts the echoes (trigger casts less completed direct casts) from the part's trials. A part whose
  echoes are negative or exceed the casts of the listed spells is not counted. The explanation states the echo casts
  removed. Refused with streams.

## Consequences

- Claim 190 is judged on the procs per direct critical hit.
- Entries without the list generate unchanged; no finished class uses it, so finished classes regenerate
  byte-identical (`snapshots.py check`).
- An echo cast that lands no critical hit is still subtracted, which biases the rate up by its share; a forced crit
  rating and spell penetration keep it at 0 (p10: every cast of 502827 landed a critical hit).
- Tests: `test_proc_critical_exclude_spells.py` (loaded by `test_procs.py`): the model and read, an entry without the
  list unchanged, the refusals, a rate at the chance after the echoes is ok, a server whose echoes roll again alerts,
  and unexplained casts leave the part uncounted.
