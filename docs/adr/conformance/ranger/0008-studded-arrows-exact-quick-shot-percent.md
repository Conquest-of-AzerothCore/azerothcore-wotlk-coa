# 0008. Studded Arrows raises Quick Shot damage by exactly its percent

- Status: accepted (owner ruling Q-rg-5 `exact_20`, 2026-11-27)
- Date: 2026-11-27

## Context

Studded Arrows `301359` (server Spell.dbc, Description[enUS]): "Increases the ranged weapon damage dealt by Quick
Shot by $s1%." (`$s1` = 20; rank `300706`: 10). Effect[0] is aura 107 `SPELL_AURA_ADD_FLAT_MODIFIER`, MiscValue 12
(`SPELLMOD_EFFECT2`), class mask (0,1,0) = Quick Shot's `SpellFamilyFlags`. Quick Shot `572732` Effect[1] is
`SPELL_EFFECT_WEAPON_PERCENT_DAMAGE` 90, which `Spell::EffectWeaponDmg` applies to the weapon damage plus its flat
bonus (`SpellEffects.cpp:4682-4766`). The talent made it 110: x110/90 = +22.2%. lot-a measured +22.58% (99% interval
+21.53..+23.64, 166 trials per arm) for the 20% rank and +11.1% for the 10% rank. No live evidence exists (passive,
0 events in 186 logs).

The owner ruled: exactly +20%.

## Options

- Turn Effect[0] into aura 108 `SPELL_AURA_ADD_PCT_MODIFIER` with `SPELLMOD_DAMAGE` in the Ranger's
  `OnLoadSpellCustomAttr`: `Player::ApplySpellMod` multiplies damage percent modifiers (`Player.cpp:10630-10633`),
  and `Unit::MeleeDamageBonusDone` applies them to the whole Quick Shot hit (`Unit.cpp:11700-11702`).
- Scale the flat points to 18 and 9: exact only while no other modifier touches Quick Shot's weapon percent.
- Keep 20 points (the owner's recommended option, not chosen).

## Decision

`ranger_archery_contracts::OnLoadSpellCustomAttr` (`AscensionRangerArchery.cpp`) runs
`ApplyStuddedArrowsDamageModifier`: for `300706` and `301359` only, when Effect[0] is still aura 107 with
`SPELLMOD_EFFECT2` on mask (0,1,0), it sets aura 108 and `SPELLMOD_DAMAGE`, keeping the DBC base points (20 and 10).
Any other record shape is logged and left as it is. No shared file changes.

## Consequences

- Quick Shot deals x1.20 (x1.10) with the talent, on the whole hit, multiplied with other damage modifiers.
- Regression `apps/coa-gameplay-test/scenarios/ranger-studded-arrows-quick-shot-exact-percent.json`: one level-60
  Ranger, 24 Quick Shots per phase at one dummy (no rank, 20% rank, 10% rank alone); the phase totals over the
  control total must lie in [1.19, 1.21] and [1.094, 1.106]. Run `20261127-212635` read 1.2004 and 1.0997 (two
  earlier 12-shot runs: 1.1994 and 1.2016, 1.0993 and 1.1030).
- The client receives a damage percent modifier instead of a weapon percent one, so a Quick Shot tooltip that
  renders `$s2` with modifiers shows 90% (not checked in a client).
