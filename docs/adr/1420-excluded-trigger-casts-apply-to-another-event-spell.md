# 1420. Excluded trigger casts apply to another event spell

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 6 (claim 18, mentor M-r10-5, lot B gap G-9); shared tool change under O-12
- Extends: the `procs` option `events_exclude_trigger_casts` (`docs/proc-rates.md`)

## Context

Beyond Death 301193 ($h 8%, `spell_proc` Chance 8, AttributesMask 2 = PROC_ATTR_TRIGGERED_CAN_PROC) procs on Soul Bolt
hits 500627 only (AscensionReaperTalentProcs.h:20, CheckProc AscensionReaperTalentProcs.cpp:122-142) and casts 500618.
Reliquary of the Lost 500631 itself casts 500618 once per completed cast when at least one Reaped Soul is held
(AscensionReaperReliquary.cpp:57-63, 28-34), so `spell_cast_count 500618` holds one non-proc event per completed
Reliquary cast. The table said the option removes "the trigger's own casts"; it did not say whether the subtraction
holds when the event spell differs from the trigger spell.

## Options

- Change the option to subtract only when the event spell is the trigger spell.
- Keep it: `compare.player_casts` subtracts the part's attempts less the refused casts of the trigger whatever the
  event spell (compare.py:1479-1480), which is the count of 500618 casts Reliquary adds.

## Decision

No code change. Tests pin the behaviour for a trigger 500631 and an event spell 500618: the completed trigger casts are
taken from the events, refused trigger casts lower the subtraction, refused casts of the event spell change nothing,
and without the option every trigger cast counts as a proc. The table states it.

## Consequences

- Tests: `test_procs.py` `ExcludedTriggerCastOtherEventSpellTest`.
- No generated scenario changes; finished-class digests do not move.
- An entry must hold the condition the subtraction assumes: every completed trigger cast casts the event spell exactly
  once (for Reliquary: at least one Reaped Soul 500363 before every cast).
