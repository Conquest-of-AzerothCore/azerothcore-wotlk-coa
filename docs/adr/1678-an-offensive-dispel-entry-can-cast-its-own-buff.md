# ADR 1678 — An offensive dispel entry can cast its own buff

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-E item 2 (mentor M-14-2, claim 373, design 3b); shared tool change under
  O-12
- **Extends:** ADR 1294 (`offensive_dispel_resist_rate`), ADR 1672 (`gate_renew_every`)

## Context

- Stormcloak 804833 "has a $805161s2% chance to resist dispel effects": the buff that resists is the spell's own
  companion aura 805161, put on the caster by the cast. T-D could not express it: `learn` refuses the entry's `spell`
  and the control arm cast the gate before the spell was learned. A dispel picks one candidate at random
  (`Spell::EffectDispel`), so the survival of a third buff next to the pair is not the resist chance.

## Decision

- `cast_buff: true` with `control_buff` (a Magic buff, another spell than `buff_spell` and `spell`): the control arm
  applies `control_buff` alone and expects it dispelled; each treatment trial removes `spell` and `buff_spell`, sets
  the caster's power to `cast_power` (optional, for a percent-cost spell), resets the cooldown, casts `spell` afresh at
  the caster, waits `gate_settle_ms`, reads `buff_spell` (it must be present or the verdict is `unmeasured`), has the
  striker dispel once and reads `buff_spell` (judged) and `spell` (recorded in the verdict detail, not judged).
- Refused: `cast_buff` with `gate_cast`, `gate_auras`, `control_buff_spell` or an ally target, a missing or repeated
  `control_buff`; `control_buff` and `cast_power` without `cast_buff`.

## Consequences

- Absent keys: unchanged scenario, model and verdict (Cultist, Tinker). Test:
  `kinds/test_offensive_dispel_resist_rate.py`
  `CastBuffTests`. Docs: `docs/kinds/offensive_dispel_resist_rate.md`.
- Probe (Stormcloak, expectation 100% on purpose, verdicts/te02): the companion survived 25 of 50 and 32 of 50 and the
  cast aura itself was present in 41 and 42 of 50, so the hypothesis "0.80 if the companion is a candidate" holds;
  a first run without `cast_power` had the companion before the dispel in 10 of 50 trials (Stormcloak costs 21% of
  base mana, ManaCostPercentage 21); with `cast_power` it was there before every dispel.
- The counted entry `804833 resist_cast` (40 parts of 245 trials, 9800 treatment trials) is in the class file and
  has not been proved here: its pair is longer than 10 minutes; `lot-t/prove-te.sh te06 804833` runs it.
