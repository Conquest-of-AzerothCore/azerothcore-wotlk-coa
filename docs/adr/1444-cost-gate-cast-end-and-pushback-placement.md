# ADR 1444 — Cost gates timed from the cast end; pushback dummy placement and target auras

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- `cost_gate` times every attempt of the gated spell from the priming `cast` step. A spell with a cast time starts its
  cooldown when the cast ends, so for Moonmancer 680810 (Starcall 302569, `CastingTimeIndex` 5 = 2000 ms,
  `CategoryRecoveryTime` 12000 ms, -50%) the `with` attempt 6500 ms after the cast start came 4500 ms into the 6000 ms
  reduced cooldown and was refused (`cast_failure` 67, Starcaller prove p14; p12 read 10497 ms of cooldown 3500 ms
  after the cast start). Instant gated spells pass (Night Hunter 801146, same runs).
- `pushback_reduction` always stands the dummy at the default 3 yd and sets nothing on it. For Tyrande's Vigilance
  680801, Moon Arrow 803925 was refused with `SPELL_FAILED_TOO_CLOSE` (128) and Starfire Shot 804469 with 111 (target
  aura state: it needs a Scattered Star on the target) in Starcaller proves p16 to p19, so every phase ended
  `unmeasured`.
- Finished classes use both kinds; their generation must not change.

## Decision

- `cost_gate` takes an opt-in `cooldown_from_cast_end: true`. The lead is the gated spell's `SpellCastTimes` cast time
  plus 500 ms when it has `SPELL_ATTR0_USES_RANGED_SLOT` (`SpellInfo::CalcCastTime`); the class exceptions there
  (artificer wand, tinker and witch hunter shots) and caster haste are not modelled. Every `cooldown wait` and every
  arm's `global cooldown` wait grow by the lead, so the attempt lands at the stated level after the cast end and an arm
  whose attempt went through has finished that cast before the next arm primes. Levels, arms and expectations are
  unchanged. An instant gated spell, `resets`, `after_casts`, a `strike`, `charges` or a cooldown started on aura
  removal are refused.
- `pushback_reduction` takes opt-in `dummy_distance` (as `dummy_placement`, (0, 100] yd) and `target_auras`
  (`[[spell, stacks]]`, set on the dummy with no `caster` right before each cast). The model and the judge are unchanged.

## Consequences

- Without the new fields every scenario is byte-identical; the source stage regenerates the finished classes against
  their digests.
- Lot A can return 680810 to a `cost_gate` entry and retry the 680801 pushback clause at range or with a star.
- Tests: `test_cost_gate_cast_end.CostGateCooldownFromCastEndTests`,
  `kinds/test_pushback_reduction.PushbackReductionTests` (target auras, dummy distance, refusals).
