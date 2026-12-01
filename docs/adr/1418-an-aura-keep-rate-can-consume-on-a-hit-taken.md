# 1418. An aura keep rate can consume on a hit taken

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 5 (claim 192, mentor M-r9-5b); shared tool change under O-12
- Extends: ADR 0672 (`aura_keep_rate`), ADR 1412 (a control that must keep nothing)

## Context

Harnessed Life 705406: "Your Tormented Souls now has a $s1% chance to not consume a stack from damage taken."
Tormented Souls 500481 procs on damage taken by its holder (`CheckProc` on the action target,
AscensionReaperTormentedSouls.cpp:80-83); `Consume` heals with 500482 and removes one stack (:85-94). 705406 is a
SPELLMOD_CHANCE_OF_SUCCESS -25 on that proc (lot C prove-31, data). `aura_keep_rate` only knew a cast consumer, so the
75%/25% split had no behaviour kind (lot C status 5, 18,576 taken hits per arm).

## Options

- A `procs` taken-hit entry: counts proc events, but has no refill of the consumed stack between strikes.
- An opt-in `aura_keep_rate` field whose consumer is a creature strike on the caster.

## Decision

`aura_keep_rate` takes `taken_hit_consumer` `{"striker_entry", "spell", "interval_ms"}` (interval at least 500 ms).
A stationary passive `striker` casts `spell` at the caster in every trial, after the caster's full-health fixture and a
one-stack refill of `aura`; `aura` is read `interval_ms` later with the cumulative landed hits of the strike on the
caster, and a trial whose strike did not land exactly once is no trial. The control arm strikes before the entry's
passive is learned and must keep the aura in no trial (the ADR 1412 control rule); the treatment arm follows the learn
and is judged as before (Wilson 99% interval inside the G-20 band, `insufficient_trials` below the band's need).
`consumer` and `control_spell` name the strike; `aura_stacks` other than 1, `treatment_setup_casts`, `off_hand_item`
or a `learn` list naming the passive are refused.

## Consequences

- Tests (`kinds/test_aura_keep_rate.py`, `AuraKeepRateTakenHitTests`): strike, refill and read order, the learn between
  the arms, unchanged cast-consumer scenario without the field, ok/alert judgements, unlanded strikes left out,
  missing landed read unmeasured, refusals.
- Finished-class entries do not set the field; their scenarios and digests do not move.
- Documented in `apps/coa-gameplay-test/conformance/docs/kinds/aura_keep_rate.md`.
- Not runtime-confirmed: the striker entry and strike spell for claim 192 are the lot's choice (the tests use 36 and
  32247 from existing taken-hit entries); whether that strike's damage reaches the 500481 proc is for the prove run.
