# 0008. Warpdagger breaks stealth only on arrival damage

- Status: accepted (owner ruling of 2026-12-12, supersedes the Warpdagger part of Runemaster ADR 0007; owner exception against the DBC)
- Date: 2026-12-12
- Decided by: the owner

## Context

In [ADR 0007](0007-fracture-and-warp-break-stealth.md) (PR #15278), `Warp` (`500587`) and its arrival damage
`Warpdagger` (`500495`) had `SPELL_ATTR1_ALLOW_WHILE_STEALTHED` cleared at spell load so reactivating `Warp` always
broke `Runeshroud` (`500288`) stealth, even when teleporting into empty space without hitting an enemy. Meanwhile,
throwing `Warpdagger` (`500287`) preserved `Runeshroud`.

In `Spell.dbc`, `500287`, `500587`, and `500495` all carry `SPELL_ATTR1_ALLOW_WHILE_STEALTHED` (`0x20`), and live
Ascension combat log 12 (`2026-05-17`, player `Nightelfish`) kept `Runeshroud` active even when `500495` damaged
enemies. Removing stealth unconditionally on `Warp` (`500587`) also broke stealth mid-keyhold on non-damaging
teleports and exposed a main-bar `holdToCast` auto-reactivation bug (tracked alongside #15439).

On 2026-12-12, the owner specified the exact intended behaviour: throwing `Warpdagger` (`500287`) and teleporting with
`Warp` (`500587`) without dealing arrival damage must keep `Runeshroud` stealth, whereas `Warpdagger` arrival damage
(`500495`) dealing damage to an enemy must break stealth, while keeping `Fracture` (`803018`), `Spellfire Runes`
(#15271), and `Leyfrost + Frost Spectre` (#15274) intact.

Because `SPELL_WARP_DAMAGE` (`500495`) is cast as a triggered spell at arrival (`Spell.cpp` skips cast-start stealth
removal when `TRIGGERED_IGNORE_AURA_INTERRUPT_FLAGS` is set) and clearing `SPELL_ATTR1_ALLOW_WHILE_STEALTHED` on
`500587` would break stealth even with zero enemies hit, an explicit hit-result hook is needed.

## Options

- Keep stealth even on arrival damage (pure `Spell.dbc` / combat log 12): rejected by the owner on 2026-12-12;
  arrival damage hitting an enemy must break stealth.
- Keep `SPELL_ATTR1_ALLOW_WHILE_STEALTHED` on `500287`, `500587`, and `500495`, and strip stealth auras in
  `AllSpellScript::OnSpellHitResult` only when `500495` actually deals damage to a non-friendly target: selected.

## Decision

1. **`Warpdagger` (`500287`, `500587`, `500495`)**:
   - Remove the `AttributesEx &= ~SPELL_ATTR1_ALLOW_WHILE_STEALTHED` overrides for `SPELL_WARP` (`500587`) and
     `SPELL_WARP_DAMAGE` (`500495`) in `ApplyAscensionRunemasterTravelContracts`
     (`src/server/coa/AscensionRunemasterTravel.cpp`), so throwing `500287` and teleporting via `500587` without
     damaging an enemy keep `Runeshroud`.
   - Add `runemaster_warp_damage_stealth` (`AllSpellScript` hooked on `ALLSPELLHOOK_ON_HIT_RESULT`) in
     `src/server/coa/AscensionRunemasterTravel.cpp` to remove `AURA_INTERRUPT_FLAG_CAST` and
     `AURA_INTERRUPT_FLAG_SPELL_ATTACK` auras on the Runemaster caster when `SPELL_WARP_DAMAGE` (`500495`) hits a
     non-friendly target with `damage > 0` and `miss == SPELL_MISS_NONE`.
2. **Companion auto-reactivation fixes (#15439)**:
   - Refuse queuing spells in recovery category `233` (`StartRecoveryCategory == 233`, exclusive to Warpdagger/Warp in
     `Spell.dbc`) while their 500 ms global cooldown lockout is running (`Player::CanRequestSpellCast` in
     `src/server/game/Entities/Player/PlayerUpdates.cpp`).
   - Resend the remaining category-233 global cooldown for `SPELL_WARP` (`500587`) on the next update when
     `ApplyShroudwalker` clears `500287`'s cooldown via `SMSG_CLEAR_COOLDOWN`.
3. **Regressions**:
   - `apps/coa-tests/runemaster_travel/harness.cpp` asserts `500587`, `500495`, and `500287` preserve
     `SPELL_ATTR1_ALLOW_WHILE_STEALTHED`.
   - `apps/coa-gameplay-test/scenarios/runemaster-fracture-warp-break-stealth-14927.json` verifies `Fracture` still
     breaks `Runeshroud`, throwing `Warpdagger` (`500287`) keeps `Runeshroud`, reactivating `Warp` (`500587`) when
     `500495` damages `warp_enemy` removes `Runeshroud`, and reactivating `Warp` (`500587`) into empty space (`500495`
     deals 0 damage) keeps `Runeshroud`.
   - `apps/coa-gameplay-test/scenarios/runemaster-warpdagger-no-auto-reactivation-15439.json` and
     `SpellCastFailureResponseTest::WarpdaggerCategoryGcdIsNotQueuedForAutoReactivation` cover the category-233
     lockout and `ApplyShroudwalker` GCD resend.

## Consequences

- `Warpdagger` (`500287`) throw and empty-space `Warp` (`500587`) keep `Runeshroud`, while `Warp` arrival damage
  (`500495`) hitting an enemy breaks stealth as ruled by the owner (2026-12-12, exception against the DBC).
- [ADR 0007](0007-fracture-and-warp-break-stealth.md) is kept unmodified; this ADR supersedes only its Warpdagger
  decision and leaves `Fracture` (`803018`) breaking stealth.
