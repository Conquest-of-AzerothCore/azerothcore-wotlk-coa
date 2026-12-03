# ADR 1502 — A spell can be learned after the specialization switch

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Knight of Xoroth mentor ruling M-3-C (tool item T3a); shared tool change under O-12
- **Extends:** ADR 1102 (`specialization`), ADR 1292 (`unlearn_after_specialization`)

## Context

- Impcaller 706755 ("Transforms your Call: Hellfire Imp into Impcaller.") is a TalentReplacements row
  (`AscensionTalentReplacementData.h:38`: class 17, specialization 17, 706755 over 804883, rank 707666).
  `SynchronizeTalentReplacements` (`AscensionCompat.cpp:1160`) replaces only an original the caster holds as an active
  spell (`HasActiveSpell`).
- A `metric_delta` entry teaches its `learn` spells before the option phase steps, so before the `specialization`
  switch. `SwitchSpecialization` (`AscensionCompat.cpp:2775`) removes every CoA talent entry spell the caster knows.
  Call: Hellfire Imp 804883 learned before the switch is gone in both arms, and the treatment read stays 804883.
- Lot D measured six entry variants (learn before the switch, no learn, `unlearn_after_specialization`, setup or
  trigger casts of 804883): every one read 804883 after the talent learn. The regression scenario
  `temporary-replacement-knight-of-xoroth-impcaller` (switch, then learn 804883, then 706755) reads 707666 through
  `verify_all`. The class is fine; the entry cannot express the order.

## Considered options

1. Move every `learn` after the switch when `specialization` is set. Rejected: it changes finished-class scenarios
   (Bloodmage, Primalist and Reaper carry `specialization` with `learn`).
2. Teach 804883 with a setup cast or a trigger. Tried by lot D (variants above): the spell is still not known.
3. An opt-in `metric_delta` option `learn_after_specialization` at `ORDER = 28`. Chosen.

## Decision

- `metric_delta_options/learn_after_specialization.py`: a non-empty list of distinct spell ids, refused without
  `specialization`; in the before phase it emits one `learn` step per spell after the switch and after
  `unlearn_after_specialization`, before the before reading. The contract says it is a precondition fixture.
- `classes/knight_of_xoroth.json`: the Impcaller `transform` entry (spec 17, `learn_after_specialization` [804883],
  gate 706755, `temporary_spell_replacement` of 804883: 804883 before, 707666 after).

## Consequences

- Opt-in: absent, no step changes; finished classes regenerate byte-identical.
- No harness C++ and no judge change; the entry is judged by the existing `metric_delta` judge.
- Test: `metric_delta_options/test_learn_after_specialization.py` (step order, the order against
  `unlearn_after_specialization`, the option absent, judge mutants: no replacement, replacement before the learn,
  missing read; refused inputs). The server-side mutant is the entry without the option (learn before the switch),
  which alerted in lot D's runs.
- Doc: `docs/metric_delta_options/learn_after_specialization.md`.
