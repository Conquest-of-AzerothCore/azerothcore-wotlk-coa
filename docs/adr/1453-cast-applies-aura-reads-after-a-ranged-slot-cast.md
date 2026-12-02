# ADR 1453 — Cast applies aura reads after a ranged-slot cast

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- `SpellInfo::CalcCastTime` adds 500 ms to a spell with `SPELL_ATTR0_USES_RANGED_SLOT` (outside auto-repeat, a few CoA
  family exceptions and an instant channel).
- `cast_applies_aura` refused a `read_after_ms` at or above the SpellCastTimes value plus the 500 ms band (ADR 0973).
  Starcaller Huntress Shot 680589 (2500 + 500 ms), Moon Arrow 803925 (2000 + 500) and Starfire Shot 804469
  (3000 + 500) land after that bound, so lot S's data reads `680589 ... star_duration` and `504004 ... taken_duration`
  read 0 ms while their expiry pairs read ok (counted pair f01).

## Decision

- For a cast spell with a cast time above 0 and `SPELL_ATTR0_USES_RANGED_SLOT`, the bound is the cast time plus
  500 ms plus the band. The CoA family exceptions are not modelled: the bound only refuses a read that is late for
  every spell; a late read for an exception spell still alerts in the judge.
- The contract states the 500 ms ranged-slot time only when `read_after_ms` falls past the plain band, so an entry
  inside it keeps its text.

## Consequences

- No harness change. Finished entries inside the plain band (Heartseeking Bolt 807284 at 3200 ms, the instant
  Ranger shots) generate unchanged; the source stage regenerates the finished classes against their digests.
- Tests: `test_cast_applies_aura_ranged_slot.CastAppliesAuraRangedSlotTests`.
