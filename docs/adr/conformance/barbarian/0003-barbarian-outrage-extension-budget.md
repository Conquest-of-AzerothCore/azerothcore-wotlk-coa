# 0003. Barbarian Outrage extension budget

- Status: accepted
- Date: 2026-12-07
- Owner ruling: Q-bb-1 A (2026-12-07)

## Context

Outrage `801759` says "Physical critical strikes extend this effect by `$/1000;560016s1` sec, up to a maximum of
`$?s300497[20][10]` sec." Its duration is 10 s (DurationIndex 1); the Enrage Effect variant `803499` lasts 12 s
(DurationIndex 29). The step comes from `560016` Effect[0] (BasePoints 999, DieSides 1 = 1000 ms). Bloodthirsty
`300497` is a +100% `SPELLMOD_EFFECT1` modifier whose class mask covers `560016` and both Outrages.

The server had two defects in `src/server/coa/AscensionBarbarianEvents.cpp`:

- The limit was a total-duration cap: `ExtendLimited` subtracted the starting duration from 10 s / 20 s, so Outrage
  never extended without Bloodthirsty and stopped at +10 s with it (+8 s for `803499`).
- Bloodthirsty was applied twice: `SpellEffectInfo::CalcValue` already runs `Unit::ApplyEffectModifiers`, then
  `OutrageExtension` applied `SPELLMOD_EFFECT1` again, giving 4 s per crit instead of the tooltip's 2 s.

Live combat logs (75 Outrage applications) show 20 s totals without Bloodthirsty and up to 30 s with it, at most 10
refreshes per application although more crits fell in each window. PR #13783 restored a budget but was reverted when
the doubled step filled the new 20 s budget in five crits (scenario 12836 read +19985 against its 7000-10000 band).

## Options

- Keep the total-duration cap.
- A rolling cap that keeps extending while the remaining time is under the limit (#14546).
- A cumulative extension budget of 10 s / 20 s added to the base duration.

## Decision

Owner ruling Q-bb-1 A: Outrage's crit extensions draw on a cumulative budget of 10 s (20 s with Bloodthirsty) added
to the base duration. `ExtendBudget` tracks the extension already granted; `OutrageExtension` returns `560016`'s
value with spell modifiers applied once. A fresh application resets the budget. Ramhorn Rage `805804` keeps its total
cap (`ExtendLimited`, `805807` duration).

## Consequences

- Outrage `801759` lasts up to 20 s (30 s with Bloodthirsty); `803499` up to 22 s (32 s).
- Without Bloodthirsty Outrage now extends, keeping its +30% damage taken up to 20 s. With it the step is 2 s.
- The #13783 revert is explained; scenarios 7605 and 12836 keep their bands. Regressions:
  `barbarian-outrage-crit-extension-step-13547` (one crit: +1000 ms, +2000 ms with Bloodthirsty),
  `barbarian-outrage-extension-budget-13547` and `barbarian-bloodthirsty-outrage-extension-budget-13547` (+5 s/+10 s
  and +10 s/+20 s over two Whirling Advance charges, then a third cast adds nothing).
- Client text: none; the server aligns to the text.
- Observations, not changed: `803499`'s "$h% chance" on any Physical Damage against the crit-only proc check;
  `803499`'s text has no Bloodthirsty branch but receives the 20 s budget; live refresh spacing (about 2.4 s) hints
  at an internal cooldown nobody has ruled on.
