# 0013. Pyromancer Shielded by Flames counts the whole critical heal

- Status: accepted
- Date: 2026-12-07
- Mentor approval: M-2c-5 (lane F12)

## Context

Shielded by Flames 704275 reads "Healing critical strikes now apply an absorption shield to allies equal to `$s1%` of
the healing done for `$704277d`" (`$s1` = 30). The class event handler (`AscensionPyromancerEvents.cpp`) read the
heal through `HealInfo::GetEffectiveHeal()` in both the proc test and the amount, and the proc test returns early when
both damage and healing are zero. Live logs (M-2c-5) show 4,844 single-hit broken shields, 2,334 of them after a
critical heal that was entirely overheal, sized on the whole logged heal.

Measured on the unmodified tree (exploratory scenario, not committed): a critical Ember Touch 572894 on a grouped
full-health ally healed 925 with 0 effective heal, and 704277 was absent (amount 0).

## Options

- Keep the effective heal: contradicts the live logs.
- Read `HealInfo::GetHeal()` for every heal event of the class: changes other talents whose text or logs were not
  checked.
- Read `HealInfo::GetHeal()` for 704275 only, in the proc test and the amount.

## Decision

The third option. `HealAmount` returns the whole heal for 704275 and the effective heal for every other event. The
704277 per-level points stay as they are (ruling Q-py-2 A).

Regression: `scenarios/pyromancer-shielded-by-flames-overheal.json`: a forced critical heal on a full-health ally
applies 704277 with 30% of the whole heal plus the level term (within 1); the same heal on a damaged ally gives the same
ratio; a non-critical heal gives no shield.

## Consequences

- Other heal events of the class keep the effective heal; the ones whose text says "healing done" are listed as
  observations in the lane report, not changed.
- No engine file, no SQL and no other class.
