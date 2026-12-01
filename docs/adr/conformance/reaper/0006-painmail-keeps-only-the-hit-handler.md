# 0006. Painmail keeps only the hit handler

- Status: accepted (mentor batch M-r3-4, 2026-11-30)
- Date: 2026-11-30

## Context

Painmail `801325` (claims 266, 268-270): "Dealing damage with Reap, Dreadwake and Soul Strike now grants a stack of
Painmail for $801324d, stacking up to $801324u times. Additional applications do not refresh the effect. When Painmail
stacks expire naturally, you are healed for $801324s2% ... and reduce the cooldown of Bolstered Form by
$/1000;801324S3 sec for each stack." Lot C (prove-07, server 66e4985fff62) read 2 stacks per Soul Strike and the
aura still up 15.4 s after a first hit when a second hit came at 5 s.

Two paths each add a stack for one landed hit:

1. `HandleAscensionReaperPainmailHit` (`src/server/coa/AscensionReaperPainmail.cpp`, called from
   `AscensionCompat.cpp` `OnSpellHitResult`, 2026-09-08): casts `801324` or `Aura::SetStackAmount(+1)`, which does
   not touch the duration.
2. `spell_proc` `801325` (`rev_20260921_20_reaper_talent_procs_two.sql`, 2026-09-22) with the talent-proc rule
   (`AscensionReaperTalentProcs.h:47`): the proc triggers `800171` (`SPELL_EFFECT_ASCENSION_MODIFY_AURA_STACKS`,
   MiscValue 1, `801324`), `Spell::EffectAscensionModifyAuraStacks` -> `ModifyAscensionAuraStacks`
   (`SpellEffects.cpp`), whose `aura->ModStackAmount(delta)` reaches `Aura::ModStackAmount`'s
   `RefreshTimers(periodicReset)` (`SpellAuras.cpp`): that line refreshes the duration on every hit.

Live logs: `coa-history` has 0 events for `801324`, `801325` and "Painmail" in 186 logs (`801324` is not
`SPELL_ATTR0_DO_NOT_LOG`); no live dose count or removal time exists.

## Options

- Keep the hit handler, delete the proc row: one stack per hit, no refresh, no core change.
- Keep the proc path and preserve the duration in `ModifyAscensionAuraStacks` (a core file shared by all classes) or
  in a Reaper `OnEffectProc` handler, delete the handler.

## Decision

`rev_20261130_83_reaper_painmail_single_stack_path.sql` deletes the `spell_proc` row of `801325`; `801325` has DBC
ProcFlags 0, so no default proc entry replaces it. Redshade's Reap `354319`, which only the proc rule covered, joins
the handler's `PAINMAIL_ATTACKS`; the rule list in `AscensionReaperTalentProcs.h:47` is unchanged (it is no longer
reached). The other ids of that rule that the handler does not list (`801327`, `500522`, `500574`) are heals, which the
proc row's damage-only `SpellTypeMask` 1 never admitted.

## Consequences

- One stack per landed damaging hit, no refresh: the stacks expire 15 s after the first hit, and the expiry tick heals
  2% and cuts Bolstered Form `680337` by 0.5 s per stack.
- Regression: `apps/coa-gameplay-test/scenarios/reaper-painmail-single-stack.json`.
- Pair `20261130-132043` / `20261130-132327` (both PASSED): 0 stacks without the talent, 1 then 2 stacks, aura up at
  14 s and gone at 15.6 s after the first hit, one heal of 4.0% of maximum health, Bolstered Form cooldown -2618 ms over
  1.6 s (1.6 s plus 2 x 0.5 s).
