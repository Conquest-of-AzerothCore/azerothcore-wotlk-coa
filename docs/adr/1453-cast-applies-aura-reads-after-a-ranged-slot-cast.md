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

- `cast_applies_aura` takes an opt-in `ranged_slot_cast: true`: the `read_after_ms` bound becomes the cast time plus
  500 ms plus the band, and the contract states that cast time. Refused without a `read_after_ms`, for a cast spell
  without `SPELL_ATTR0_USES_RANGED_SLOT` or without a cast time, and for a non-boolean value.
- Opt-in rather than automatic: `CalcCastTime` skips the 500 ms for some CoA shots chosen by rank chain (Witch Hunter
  804179 / 805754, Tinker 500549 / 500235) and the Artificer's wand ids, which the DBC alone cannot tell; Heartseeking
  Bolt 807284 lands at about 2950 ms and keeps its plain bound (a first automatic version broke its test).

## Consequences

- No harness change. Entries without the key generate unchanged; the source stage regenerates the finished classes
  against their digests.
- Tests: `test_cast_applies_aura_ranged_slot.CastAppliesAuraRangedSlotTests`.
