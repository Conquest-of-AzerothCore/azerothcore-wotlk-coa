# 0038. Pyromancer Shielded by Flames adds 30% of the caster's Spirit

- Status: accepted
- Date: 2026-12-07
- Mentor decision: M-2e-1 (lane F18)
- Owner answer: Q-py-7 A, k = 0.30 (owner page answers, 2026-12-07 20:24)

## Context

Shielded by Flames 704275 reads "Healing critical strikes now apply an absorption shield to allies equal to `$s1%` of
the healing done for `$704277d`" (`$s1` = 30). Neither the text, the shield 704277's own text nor the DBC carries a
Spirit term: 704277 effect 0 is a school absorb with BasePoints -1, DieSides 1 and 1.5 points per level from level 29
(46 at level 60, ruling Q-py-2 A). Since ADR 0013 the class event handler casts 704277 with 30% of the whole critical
heal and the engine adds the level term.

Live logs (research R-2 and its counter-review: 3,810 single-hit broken shields, 13 of 13 caster-days reproduced; the
mentor's own check of one more log in M-2e-1) show the shield as `int(30% x whole heal) + 46 + int(k x caster total
Spirit)`. The constant above 30% of the heal moves only with Spirit buffs (+12.5% and +20% all stats, +100% Spirit,
a +10 Spirit buff), never with spell power, healing done, Intellect or Stamina. The logs give `k` times the healer's
permanent Spirit multiplier (between 0.343 and 0.378), so `k` itself is not readable: 0.30, 0.33 and 0.36 all fit,
depending on the logged healer's Scorching Spirit points. The mentor classified the value as an uncertain expectation
and asked the owner (card Q-py-7, recommendation A, k = 0.30, the talent's own 30% and a Spirit coefficient the class
already prints in Roaring Pyre `$SPI*.3`).

## Options

- A: k = 0.30.
- B: k = 0.36.
- Keep the shield without a Spirit term: contradicts the live logs.
- Add a `PyromancerCoefficients` row for 704277: that table feeds the effect base value through the shared stat-term
  reader and truncates the level term and the Spirit share together, while live truncates them separately.

## Decision

Owner answer A. For 704275 the amount given to 704277 is `CalculatePct(whole heal, 30) + uint32(0.30 x
GetStat(STAT_SPIRIT))` (total Spirit, percent auras included, two separate truncations); the 46 level points stay with
the engine. The coefficient is one named constant in `AscensionPyromancerEvents.cpp`.

Regressions:

- `scenarios/pyromancer-shielded-by-flames-spirit-share.json`: a forced critical heal on a grouped damaged ally at
  Spirit 130.x gives `int(30% x heal) + 46 + 39`; with +1000 Spirit (1160.x) it gives `... + 46 + 348`; with +1000
  spell power the part beyond 30% of the heal stays `46 + 39`; each within 1.
- `scenarios/pyromancer-shielded-by-flames-overheal.json` (ADR 0013) now subtracts `46 + 39` instead of 46; its three
  arms are kept.

## Consequences

- The shield grows with the caster's Spirit, as on live. Spell power changes it only through the heal.
- The talent text names neither the level term nor the Spirit share: the class-end text lane aligns it (M-2e-4).
- No engine file, no SQL and no other class.
