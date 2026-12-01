# 1431. A cast trigger extension trial can reset the caster's health

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1 (lot D claim 174); shared tool change under O-12
- Extends: ADR 1430 (`block_extension_trials` `cast_trigger`)

## Context

Lot D's prove-19 of Painbringer 680995 (`cast_trigger` Soul Strike 500646, 90 trials) judged trials 0-4 and voided
trials 5-89: from cast 12 on every 570097 and 500646 cast failed with reason 23 SPELL_FAILED_CASTER_DEAD
(SharedDefines.h:1073). Masochistic Rage 570097 Effect[0] is SCHOOL_DAMAGE (2) on the caster (EffectImplicitTargetA 1,
BasePoints 419, RealPointsPerLevel 8; 686 landed in lot D prove-18), more than the Soul Strike leech returns, and the
cast trigger trial set no caster health. The block mode already sets the caster's health before each strike.

## Options

- Lower the trial count: below the 73 trials a pair needs for at most 0.001 residual with a 10% roll.
- An opt-in `caster_health_pct` that sets the caster's health at the start of every cast trigger trial, with the
  existing 10000 health fixture (`values.fixture_health_step`) other kinds use under the same key.

## Decision

`caster_health_pct` (whole percentage in (0, 100], cast trigger entries only; a block-mode entry refuses it as an
unknown key) adds `set_health` caster `pct x 10000 / 100`, `maximum` 10000 as the first step of every trial, before the
aura is removed and cast. The contract states it. The judge, bands, void rule and alerts are unchanged.

## Consequences

- Tests: `kinds/test_block_extension_trials.py` `CastTriggerExtensionTests` (step order, contract, refusals).
- Entries without the key generate as before; finished-class digests do not move.
- Entry hint lot D: add `"caster_health_pct": 100` to the held 680995 `rage_extension` entry.
