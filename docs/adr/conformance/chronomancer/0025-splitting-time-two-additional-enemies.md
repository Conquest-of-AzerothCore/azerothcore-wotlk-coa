# 0025. Splitting Time makes Crystal Cannon strike two additional enemies

- Status: accepted
- Date: 2026-12-08
- Mentor rulings: M-2-6 (confirmed defect, lane F26, no owner card), lot A2 fix note fn-a2-6
- Row: 195
- Number: provisional (cycle 2 lane LA); the integration may renumber it.

## Context

Splitting Time `706130` says "Your Crystal Cannon now strikes $s1 additional nearby enemies." (server `Spell.dbc`,
sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`): effect 0 aura 107 misc 17
(`SPELLMOD_JUMP_TARGETS`), BasePoints 1 + DieSides 1 = 2 ($s1), class mask word 2 `0x1000`, which only Crystal
Cannon `560134` carries. `560134` has EffectChainTarget 0.

`Spell::SelectImplicitChainTargets` (`Spell.cpp:1938-1942`) takes EffectChainTarget plus the flat jump-target
modifiers as the total target count: 0 + 2 = 2 targets, the primary and one additional. Lot A2 read 2 hits of
`560134` without the talent and 4 with it, against 6 (two attacks x three targets).

Flux Emitter `804435` effect 0 is aura 107 misc 17 with value 3 on word 2 `0x1404`, which includes `0x1000`: its
modifier reaches `560134` too. Its tooltip ("up to ${$m1-1} additional nearby enemies") matches the same engine
arithmetic: 0 + 3 = 3 targets, two additional.

Live cannot attribute Crystal Cannon targets to this talent (M-2-6: up to 6 targets per instant, with Flux Emitter
and Discordance also spreading).

## Options

- Give `560134` an EffectChainTarget of 1. Rejected: Flux Emitter would then give 4 targets, three additional, and
  its own count must not move.
- Raise `706130`'s modifier by the primary target while `560134`'s EffectChainTarget is 0. Chosen.

## Decision

- `ApplySplittingTimeTargetContract` (called from `ApplyAscensionChronomancerTalentContracts`) checks the record
  (aura 107, misc 17, class mask word 2 `0x1000` only) and adds 1 to effect 0's BasePoints when `560134`'s
  EffectChainTarget is 0: 3 targets, the primary and $s1 = 2 additional. An unexpected record is logged and left.

## Consequences

- Regression `706130 st_targets` rewritten to read the hits of `560134` on the dummy and on each area dummy, summed
  (`area_sum`): prove runs 1 and 2 (`.cache/prove/la-a`) read 2 without the talent and 2 + 6 with it: ok.
  Flux Emitter's arm `570061 si_targets` (3, then 3 + 4) and Wand Mastery `806216 wm_hits` (2) are unchanged, ok.
- Recorded, not judged: with both Flux Emitter and Splitting Time active Crystal Cannon now strikes 0 + 3 + 3 = 6
  targets per attack (it was 5); the two tooltips added read 1 + 2 + 2 = 5. No live reading attributes the case.
- The client tooltip still shows $s1 = 2 from the client data; only the server's modifier value changes.
