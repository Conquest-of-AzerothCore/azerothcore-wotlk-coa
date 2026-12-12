# 0017. Every Renewal tick heals 25 % of the Epoch heal, as on live

- Status: accepted
- Date: 2026-12-08
- Renumbered: 0005 -> 0017 at integration (lane FC wrote it as 0005; commit 7b77377195 cites it as ADR 0005)
- Owner ruling: Q-ch-1 = B (follow live), answered 2026-12-08
- Mentor rulings: M-1b-1 (scope of the fix for answers A and B, the id-guarded engine line)
- Engine impact: one id-guarded line in `SpellAuraEffects.cpp` (`AuraEffect::HandlePeriodicHealAurasTick`); it
  matches Renewal `560355` (SpellFamilyName 28) only and reaches no other spell.

## Context

Aeon of Renewal `806290` (server `Spell.dbc`, sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`) says: "`Epoch` now heals for an additional 75% of
the amount healed over `$560355d`." Its Effect[0] (aura 354, TriggerSpell `560355`) carries EffectBasePoints 24 with
DieSides 1, so 25. Renewal `560355` is a periodic heal (aura 8) with a 1000 ms amplitude and DurationIndex 27
(3000 ms). Time Beacon `574310` / `574362` add 4000 / 8000 ms to the duration of effects applied by the Aeons
(SPELLMOD_DURATION), so Renewal lasts 3, 7 or 11 seconds.

The server split the heal and then reduced it a second time:

- `ApplyEpochAeon` (`AscensionChronomancerTime.cpp`) cast Renewal with a per-tick amount of
  75 % of the gross Epoch heal divided by the tick count of the modified duration, so the total stayed 75 % whatever
  the Time Beacon rank.
- `AuraEffect::HandlePeriodicHealAurasTick` multiplied each tick by the caster's
  `SPELL_AURA_MOD_HEALING_DONE_PERCENT` total. The class aura `887010` (Effect[2] aura 136, -0.4 per level from level
  10, -20 % at level 60) already reduced the Epoch heal Renewal copies, so it reached the tick twice. Lot H1 measured
  a tick event of 0.8 x the aura amount (97 for 122, 41 for 52, 26 for 33): 0.6 of the heal in total.

Live (three independent readings of the raw logs, mentor M-1b-1): 29 of 29 applications run 11 ticks (Time Beacon
rank 2), and 9 of 9 applications at level 60 tick for exactly floor(25 % of the gross Epoch heal), 275 % in total.
No 3-tick or 7-tick application exists in the 279 logs, so the case where text and live would agree (3 x 25 % = 75 %)
is not observed. The tooltip and live disagree on whether the Time Beacon seconds heal; the owner chose live
(G-44 puts live first).

## Options

- A: keep the 75 % total spread over the duration, remove only the second reduction. Not chosen by the owner.
- B: every tick heals floor(gross Epoch heal x `806290` Effect[0] / 100), the duration decides the tick count, no
  second reduction. Chosen (owner answer Q-ch-1 = B).

## Decision

- `ApplyEpochAeon` casts Renewal with `floor(healing x Amount(806290, EFFECT_0) / 100)` as base point 0, `healing`
  being the Epoch heal including overheal; the value comes from the DBC (25), not from code. The duration (and so the
  tick count) is Renewal's own, with the Time Beacon modifier the aura already receives. A heal too small to give a
  1-point tick casts nothing.
- `ApplyTimeContracts` sets `AscensionInheritsResolvedAmount` on `560355`, as it does on Overcorrection `561231`, and
  `HandlePeriodicHealAurasTick` lists `560355` in the id list that skips the caster's healing done multiplier for
  owned heals that copied a resolved source heal (same shape as `561231`).

What the flag changes for `560355` besides the engine line (each call site read):

- `Unit::SpellHealingBonusTaken` (`Unit.cpp`) returns the amount unchanged: the target's healing taken modifiers
  (`SPELL_AURA_MOD_HEALING_PCT`, `SPELL_AURA_MOD_HOT_PCT`, `SPELL_AURA_ASCENSION_MOD_HEALING_RECEIVED_PCT`, flat
  healing taken, Tenacity) no longer apply to the ticks. The Epoch heal Renewal copies already passed through them
  when it landed; a debuff applied to the target after that Epoch no longer lowers its remaining ticks.
- `AscensionBattlegroundCombat::CatchUpSkipReasonOf` returns `InheritedAmount`: in battlegrounds the catch-up heal
  scale (`OnBeforeHealAbsorb`) is no longer applied to the ticks; the Epoch heal they copy already carries it.
- `AuraEffect` construction (`SpellAuraEffects.cpp`, resilience), `Unit::CalculateSpellDamageTaken`,
  `Unit::SpellDamageBonusTaken`, `AscensionPvePower`'s `AttackingPlayer`, the Templar battleground damage scale
  (`IsTemplarDerivedDamageCopy`) and the Bloodmage, Tinker and Pyromancer readers act on damage or on their own
  class's auras only; a Renewal heal never reaches them.

## Consequences

- Renewal heals 25 % of the gross Epoch heal 3, 7 or 11 times (75 %, 175 %, 275 %); at Time Beacon rank 2 this is
  live's 275 %. A caster's healing done auras move the tick once, through the Epoch heal.
- Regression `chronomancer-aeon-of-renewal-live-tick`: aura amount / gross heal in [0.2475, 0.2501] for no beacon, a
  full-health ally with Blessing of Eonar `520537` on the caster, Time Beacon rank 1 and rank 2; the first two ticks
  sum to twice the aura amount (the old second reduction reads 1.6); 3, 7 and 11 ticks, or one less.
- Observation, not changed here: the final Renewal tick is sometimes not logged before the aura ends (6 of 7 in one
  run of the regression, 3 of 3 and 7 of 7 in others; lot H1 saw one tick under the count on the old build too). The
  cause is not established; it is recorded for the mentor, and the regression accepts one tick less.
- `chronomancer-aeon-of-renewal-single-hot-13445` keeps its rolling-HoT checks with the new per-contribution amount
  (bounds scaled by 11 / 3, the ratio of the new to the old per-tick amount at 11 ticks).
- A refreshed Renewal still rolls the remaining amount into the new one (`AscensionRenewalContributions.h`: remaining
  pool plus the new pool over the remaining ticks); live may do the same (one example, unverified). Recorded for M-2,
  not changed here.
- Claims 333 (Aeon of Renewal), 125 and 128 (Time Beacon, amount part) follow this rule; the Aeon text's "75%" is a
  text-align note for the class end.
- Reversible by restoring the division and removing the flag and the id-list line.
