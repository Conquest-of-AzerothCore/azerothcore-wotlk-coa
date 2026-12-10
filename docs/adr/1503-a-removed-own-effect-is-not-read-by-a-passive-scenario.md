# ADR 1503 — A removed own effect is not read by a passive scenario

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Knight of Xoroth mentor ruling M-3-C (tool item T3d, after lot W confirmed the alert of C-10); shared
  tool change under O-12
- **Extends:** ADR 1501 (a removed own effect is not read for its value), ADR 0364 (`removed_own_effects`)

## Context

- `removed_own_effects` reached the value path only (ADR 1140, 1472). The passive path (`passives.classify`) still
  read the DBC description of an effect a class contract sets to `Effect = 0`.
- Knight of Xoroth C0 and lot W (`c1/lot-w/gaps.md`, C-10): the passive scenario of Chop Shop 704953 read effect 1 as a
  flat spell modifier and an effect value on 12 targets (24 expectations, 16 alerts); the live effect is gone
  (`AscensionXorothContracts.cpp:299-312`). Boundless Fury 704954 read effects 0 and 1 as percent spell modifiers on
  Unleash Death 801054/801055 (4 expectations, 2 alerts); the contract turns effect 0 into `SPELL_AURA_DUMMY` and
  sets effect 1 to `Effect = 0` (`AscensionXorothContracts.cpp:468-472`), and the 30% is applied by script on unleash
  (`AscensionXoroth.cpp:302-303`).

## Considered options

1. `unmodelled_effects` entries only (the Templar Patience precedent). Works without code, but repeats an effect the
   class file already names in `removed_own_effects` (Chop Shop effect 1), and the two lists could drift.
2. Extend `removed_own_effects` to the passive path. Chosen for the removed effects.
3. Treat an aura replaced by `SPELL_AURA_DUMMY` as removed. Rejected: Boundless Fury effect 0 keeps its points, which
   the server reads (`Amount(704954)`) and the value scenario measures (`704954 effect_value e0 #0` ok, 30); listing
   it in `removed_own_effects` would make that read `unmeasurable`.

## Decision

- `passives.classify`: an effect listed in the class file's `removed_own_effects` for the spell or its rank that
  would otherwise get a plan is `unmodelled: effect a class contract removes (removed_own_effects)`
  (`passives.REMOVED_EFFECT`) with no plan. An effect already unmodelled or closed keeps its reason, so a removed
  effect never changes a reason that reads nothing.
- `classes/knight_of_xoroth.json`: `removed_own_effects` gains (704954, 1); (704953, 1) was already listed.
  `unmodelled_effects` gains (704954, 0), citing the contract and the scripted 30%.

## Consequences

- The passive scenarios of 704953 and 704954 have no probe left and are no longer generated; their expectations are
  `unmodelled` (704953 e0, e1; 704954 e0, e1). The claims stay with the behaviour proofs (Chop Shop by lot W's fix
  note `chop-shop-counts-demonfire.md`; Boundless Fury's 30% on unleash stays a behaviour claim, not attempted by lot W).
- Darkrider 704980 effect 1 (already listed) keeps its passive reason ("the tooltip names none of the spells the class
  mask affects"): it had no plan.
- Finished classes regenerate byte-identical. A first version applied the removed reason before every rule and
  changed the Witch Hunter manifest (Evil Doers, Beware! 681328 effect 0, already unmodelled, took the new reason);
  applying it only to an effect with a plan keeps necromancer, witch_doctor and witch_hunter identical without an
  opt-in key.
- Test: `test_passives` `RemovedOwnEffectPassiveTest` (both spells' effect 1 unmodelled with no plan; without the
  entry the effect is a `P1` spell modifier with plans, the mutant; Chop Shop keeps no scenario, and the mutant
  class file brings back a scenario with `passive_delta` checks; an already-unmodelled removed effect, Witch Hunter
  681328 effect 0, keeps its own reason).
- Doc: `docs/passive-effects.md`.
