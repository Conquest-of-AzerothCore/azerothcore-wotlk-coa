# 0007. Between Shadows grants its Reaped Soul through its proc only

- Status: accepted (mentor batch M-r3-5, 2026-11-30)
- Date: 2026-11-30

## Context

Between Shadows `560412` (claim 97): "Casting Spectre Stride now generates 1 Reaped Soul." Lot D (prove-02, server
66e4985fff62) read Reaped Soul `500363` at 2 after one Spectre Stride `802426` with the talent, 0 without. Three
places name the grant:

1. `AscensionCustomResourceData.h` `ResourceGainRules` `{30, 801624 / 802422-802428, 500363, 1, Cast, 560412}`,
   applied by `AscensionCompat.cpp` `OnSpellCast` (`ApplyGainRule` on a non-triggered cast with the aura).
2. `AscensionClassContracts26To32Data.h:75-76` `CurrentResourceRuleDecisions`: no C++ file reads that table
   (`grep` over `src/`, `apps/` and `tools/` finds only its definition and the class JSON notes), so it never fires.
3. `spell_proc` `560412` (`rev_20260920_17`, ProcFlags 87060 since `rev_20260921_20`) with
   `spell_ascension_reaper_talent_proc` (`AscensionReaperTalentProcs.h:25`): `Effect[0]`
   `SPELL_AURA_PROC_TRIGGER_SPELL` -> `504390` "+1 Reaped Souls" (`TRIGGER_SPELL` `500363`), the DBC's own design.

Paths 1 and 3 fire, one stack each.

## Options

- Keep the proc (the DBC trigger, and its rule also lists `551544`, `705458`, `707659`, `801835`, `803742`, `803942`),
  remove the two `ResourceGainRules` rows.
- Keep the gain rule, delete the `spell_proc` row: drops the DBC trigger and the other ids of its rule.

## Decision

The two `ResourceGainRules` rows for Spectre Stride are removed (`ResourceGainRules` 190 -> 188 entries). The
unread `CurrentResourceRuleDecisions` rows stay: they state the expected behaviour, not a path.

## Consequences

- One Spectre Stride with Between Shadows gives one Reaped Soul, from one `560412` proc.
- Regression: `apps/coa-gameplay-test/scenarios/reaper-between-shadows-reaped-soul.json`.
- Pair `20261130-132043` / `20261130-132327` (both PASSED): 0 Reaped Souls without the talent, 1 with it, one `560412`
  proc.
