# 0007. Fracture and Warp break stealth

- Status: accepted (owner ruling of 2026-12-08, supersedes Runemaster ADR 0003 Q-rm-1)
- Date: 2026-12-08
- Decided by: the owner, following player report #14927

## Context

In [ADR 0003](0003-runemaster-owner-rulings-q-rm-1-to-q-rm-12.md) (Q-rm-1), Fracture `803018` kept its `Spell.dbc`
`SPELL_ATTR1_ALLOW_WHILE_STEALTHED` flag and issue #14927 ("Runemaster Abilitys that do damage to a target from stealth
not removing it.") was closed as working as intended.

Following continued gameplay problems reported by the owner on 2026-12-08, the owner reversed Q-rm-1 and decided that
both Fracture `803018` and Warpdagger's damaging teleport reactivation must remove stealth (`Runeshroud` `500288`),
matching standard offensive opener behaviour despite the DBC `SPELL_ATTR1_ALLOW_WHILE_STEALTHED` flag.

## Options

For Warpdagger, throwing the dagger (`500287`) deals 0 damage and triggers `Blade Rift` `520237` and `Shroudwalker`
`705563` ("While stealthed, using Warpdagger now increases your Magic Damage dealt...", "Your Warpdagger now incurs no
cooldown if used while your Runeshroud is active"), whereas reactivating `Warp` (`500587`) teleports the Runemaster and
casts `500495` ("Warpdagger", arrival Elemental damage).

- Break stealth on Warpdagger throw `500287` as well: rejected by the owner, because the throw deals no damage and
  would break existing `Blade Rift` / `Shroudwalker` stealth behaviour and conformance `500287 cast_state kept`.
- Break stealth only when `500495` hits an enemy: rejected, because `Warp` (`500587`) itself is the offensive
  reactivation cast (`Spell::prepare` breaks stealth before `m_caster` teleports and strikes).
- Keep client tooltips unchanged (no `coa_client_spell_description` SQL): approved by the owner; both spells remain
  usable from stealth while breaking it upon use.

## Decision

1. **`Fracture` (`803018`)**: clear `SPELL_ATTR1_ALLOW_WHILE_STEALTHED` at spell load in
   `BreakStealthOnFracture` (`src/server/coa/AscensionRunemasterTalents.cpp`, called from
   `ApplyAscensionRunemasterTalentContracts`), after verifying `Effect[0] == SPELL_EFFECT_SCHOOL_DAMAGE` and
   `Effect[2] == SPELL_EFFECT_POWER_BURN`. Because `Runeshroud` (`500288`) carries `AURA_INTERRUPT_FLAG_CAST`,
   `Spell::prepare` removes stealth when Fracture starts while `CheckShapeshift` (`Stances` form 30) still passes at
   cast check time.
2. **`Warpdagger` reactivation (`Warp` `500587` and arrival damage `500495`)**: clear
   `SPELL_ATTR1_ALLOW_WHILE_STEALTHED` in `ApplyAscensionRunemasterTravelContracts`
   (`src/server/coa/AscensionRunemasterTravel.cpp`). `Warpdagger` throw (`500287`) keeps
   `SPELL_ATTR1_ALLOW_WHILE_STEALTHED`.
3. **Client tooltips**: unchanged (no SQL changes).
4. **Regressions**: gameplay scenario `runemaster-fracture-warp-break-stealth-14927` verifies Cryobrand `807822` still
   keeps Runeshroud, Fracture `803018` breaks it, Warpdagger throw `500287` keeps it (and triggers Blade Rift `520238`
   and Shroudwalker), and Warp `500587` breaks it; `apps/coa-tests/runemaster_travel` checks the travel attribute
   contracts.

## Consequences

- Server against the DBC: `803018`, `500587`, and `500495` diverge from `Spell.dbc` `AttributesEx` (`0x20`) by explicit
  owner ruling of 2026-12-08.
- [ADR 0003](0003-runemaster-owner-rulings-q-rm-1-to-q-rm-12.md) is not rewritten; this ADR supersedes Q-rm-1.
- No non-Runemaster files or finished-class behaviour beyond Runemaster are touched.
