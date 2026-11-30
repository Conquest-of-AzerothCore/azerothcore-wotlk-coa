# 1400. A corpse fixture can be killed by a named setup cast

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, mentor batch M-r1-17 / M-r3 tool task T5 (claim 130, Reaper lot C); shared tool
  change under O-12
- Extends: ADR 0493 (`metric_delta` `corpse`) and ADR 1256 (`setup_cast_targets`)

## Context

Soul Capture 561289: "Can only be used once per corpse." `spell_ascension_soul_capture` marks the captured corpse with
Soul Captured 572887 and refuses a corpse that carries it (`SPELL_FAILED_NO_EDIBLE_CORPSES`,
`AscensionReaperTalents.cpp:282-322`); Soul Capture has `RecoveryTime` 15000 and grants Reaped Soul 500363
(`StackAmount` 3). The claim needs one corpse captured twice: a killing cast at the corpse and a first capture at the
caster before the judged capture. The `corpse` option accepted only `setup_target: "corpse"`, which sends every setup
cast to the corpse, while `setup_cast_targets` (one target per setup cast) could not name the corpse as its killer. The
grouping's precedent, Necromancer Graveyard 805197 `corpse_per_raise`, counts corpses a periodic raise leaves and has
no repeated use of one corpse.

## Options

- A new kind for a repeated use of one corpse.
- Let the `corpse` option accept a `setup_cast_targets` entry naming `corpse` as the killing cast.

## Decision

The `corpse` option counts a setup cast at the corpse through either `setup_target` or `setup_cast_targets`. The
rules are unchanged: a named corpse needs the `corpse` fixture and `setup_only_after`, and a declared fixture needs a
setup cast that kills it. With `trigger_reset_after_setup` the judged Soul Capture is not refused by the first
capture's cooldown, so a refusal is the corpse's own. The entry reads Reaped Soul 500363 stacks: 0 without a corpse
(control) and 1 after two captures of one corpse (2 if the corpse could be captured again).

## Consequences

- Tests (`metric_delta_options/test_corpse.py`, `CorpseKilledByANamedSetupCastTests`): the corpse killed by the named
  setup cast in the treatment phase only, a first capture and a cooldown reset before the judged capture, and a named
  corpse refused without its fixture or `setup_only_after`, and a fixture refused without a cast at it.
- Finished-class entries that use `setup_target: "corpse"` generate as before; their snapshot digests do not move.
- Documented in `apps/coa-gameplay-test/conformance/docs/metric_delta_options/corpse.md`.
