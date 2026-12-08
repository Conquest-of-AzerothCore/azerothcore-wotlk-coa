# 0020. Sen'jin's Guidance raises Javelin Toss's critical strike chance

- Status: accepted
- Date: 2026-12-08
- Mentor decision M-11, fix note F-bb-20 (no owner question)

## Context

Sen'jin's Guidance `707661`: "Transforms your Throw Weapon into Javelin Toss and increases the critical strike chance
of Javelin Toss by `$s1`%." (`$s1` = 5). Effect[0] is aura 107 `SPELLMOD_CRITICAL_CHANCE` BasePoints 4 + 1 on family
mask (0, 4, 0): the bit of the older Javelin Toss and of Headhunter's Spear. Javelin Toss `504217`, the spell the
talent gives (`AscensionTalentReplacementData.h`), has family flags (1024, 262144, 0): 1024 is Barbed Spear's bit and
262144 that of Throw Weapon, Rapid Throw and Bonzo Axe. No bit belongs to `504217` alone, so the mask never reached it
and the talent's critical strike chance was lost. Live logs hold no talent list; Javelin Toss itself is live (1699
hits from 2 players).

## Options

- A: a `GLOBALHOOK_ON_SPELL_MOD_FAMILY_MASK` hook in Barbarian class code that marks `504217` as affected by the
  modifier of `707661` (precedent: `reaper_backswing_reach`).
- B: change the class mask of `707661`: any bit of `504217` also selects Barbed Spear or Rapid Throw.
- C: change nothing.

## Decision

A. `barbarian_senjins_guidance_javelin` (`AscensionBarbarianCompletion.cpp`) sets `affected` when the modifier's spell
is `707661` and the checked spell is `504217`. Nothing else changes; the Headhunter's Spear bit stays as it is.

## Consequences

- Javelin Toss's critical strike chance is 5 points higher with the talent; Barbed Spear and Throw Weapon are unchanged.
- Scenario `barbarian-senjins-guidance-javelin-toss-crit` (caster with 500 melee critical strike rating): baselines
  40.48 for the three spells; with `707661` Javelin Toss +5, Barbed Spear `560559` and Throw Weapon `572614` +0;
  unlearned, Javelin Toss back to its baseline.
- `classes/barbarian.json`: `707661` `javelin_crit` (0 -> 5), row 194 with `javelin_replaces`.
