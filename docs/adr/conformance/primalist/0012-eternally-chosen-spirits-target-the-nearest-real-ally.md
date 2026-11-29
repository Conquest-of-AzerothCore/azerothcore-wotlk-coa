# 0012. Eternally Chosen spirits target the nearest real ally

- Status: accepted (provisional number, numbered at merge; G-37 auto-settled alert #17, 2026-11-29)
- Date: 2026-11-29

## Context

Eternally Chosen 802888 (`Description[enUS]`): "Spirit Charge and Primal Rush now summons 2 Spirits of Life that
immediately cast a lesser Spirit Charge on the nearest ally, healing them [...] and dealing [...] Nature damage to
nearby enemies."

`spell_ascension_primordial_spirit` (`AscensionPrimalistLifeSpirit.cpp`) summons both Spirits of Life (creature 840002)
at the same destination and makes each cast Lesser Spirit Charge 572830. In `Spell.dbc`, 572830 `Effect[0]`
(`SPELL_EFFECT_CHARGE_DEST`) and `Effect[1]` (`SPELL_EFFECT_HEAL`) both use `TARGET_UNIT_NEARBY_PARTY`, and
`Effect[2]` (`SPELL_EFFECT_SCHOOL_DAMAGE`) uses `TARGET_UNIT_DEST_AREA_ENEMY`. The second spirit's nearest party unit
is the first spirit, 0 yd away (owner-controlled, same faction), so it charged and healed its twin. Conformance
measured 1 heal on the ally or caster instead of 2 and 364 / 704 Nature damage instead of 728 / 1408 (`802888`
`damage_base`, `damage_sp`, `damage_ap`, `primal_rush_summon_2`, `spirit_charge_summon_2`). Live logs (`coa-history`,
572830) show 2,816 heals on players against 241 on Spirits of Life.

`OnObjectTargetSelect` was registered on `EFFECT_0` only. `Spell::CheckScriptEffectImplicitTargets` then keeps
`EFFECT_1` out of `EFFECT_0`'s selection, so the heal chose its own nearest party unit without the script.

## Options

- Spawn the two spirits apart. Rejected: any party member closer to the second spirit than the real allies still
  includes the first spirit, and the tooltip names the nearest ally.
- Re-select, inside `OnObjectTargetSelect`, the nearest unit the engine's own party check accepts that is not a Spirit
  of Life, for both `EFFECT_0` and `EFFECT_1`. Chosen.

## Decision

`spell_ascension_lesser_spirit_charge` replaces a selected Spirit of Life (840002) with the nearest unit that passes
`Acore::WorldObjectSpellNearbyTargetCheck` (`TARGET_CHECK_PARTY`, the spell's maximum friendly range and its
implicit target conditions) and is not a Spirit of Life. The hook is registered on `EFFECT_0` and `EFFECT_1`, so the
charge destination and the heal use the same unit. No shared file, DBC or SQL change.

## Consequences

- Both spirits heal the nearest real ally and their damage lands around that ally. A cast that summons one spirit
  selects as before: the replacement only runs when the engine picked a Spirit of Life.
- Regressions: the generated `802888` entries above (prove archive `fix-wave/P3/prove-final`).
