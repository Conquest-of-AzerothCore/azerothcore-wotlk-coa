# 0040. Chromatic Shard cannot be partly resisted

- Status: accepted
- Date: 2026-12-09
- Mentor ruling: M-7-1 (row 246 confirmed defect, lane F46)
- Claim: row 246, behaviour entries `567544 shard_unresisted` (regression) and `567544 shard_resist_control`

## Context

Chromatic Shard, all nine ranks (`801292`, `501836`-`501840`, `574346`, `567543`, `567544`): "Fling a shard of chaos
at an enemy, dealing ${$m1+0+$SP*2} Chromatic Damage, piercing immunities and resistances." Server `Spell.dbc`
(sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`): Attributes `SPELL_ATTR0_NO_IMMUNITIES`,
AttributesEx2 `SPELL_ATTR2_NO_SCHOOL_IMMUNITIES`, AttributesEx5 `0x00800000` (`SPELL_ATTR5_NO_PARTIAL_RESISTS`),
AttributesEx4 0, SchoolMask 124.

- The immunity half already works (`pierce_immune`, `immune_control`).
- `SPELL_ATTR5_NO_PARTIAL_RESISTS` is read nowhere in `src/server`. `Unit::CalcAbsorbResist` skips the partial resist
  roll only for `AscensionIgnoreAbsorbAndResistance` or `SPELL_ATTR4_NO_CAST_LOG` ("Cannot be resisted"):

  ```cpp
  if (spellInfo && spellInfo->AscensionIgnoreAbsorbAndResistance)
      return;
  ...
  if (!(schoolMask & SPELL_SCHOOL_MASK_NORMAL) && (...) && (!spellInfo || ((linearResistance ||
      !spellInfo->HasAttribute(SPELL_ATTR0_CU_BINARY_SPELL)) && !spellInfo->HasAttribute(SPELL_ATTR4_NO_CAST_LOG))))
  ```

  No Chronomancer file set either. Against the level-60 dummy (CoA.MonsterResistance, 12 % average resist), the
  shard was partly resisted like any other school.
- Live (mentor M-7-1, 279 logs): chromatic damage (mask 0x7c) is resisted in 0.53 % of 52,525 events against 12 % to
  35 % for every other school or school mask; Chromatic Shard 1 of 318, Shatter Echo (Arcane, no flag) 269 of 1,327.

## Options

- `SPELL_ATTR4_NO_CAST_LOG` on the nine ranks in the class contract. Chosen: the per-class precedent (Necromancer,
  Venomancer, Witch Hunter, Pyromancer, Felsworn).
- `AscensionIgnoreAbsorbAndResistance`. Not chosen: it also skips absorbs, which the text does not claim.
- Teach the engine `SPELL_ATTR5_NO_PARTIAL_RESISTS`. Not chosen here: a shared engine file, and 201 spells carry the
  flag, finished classes among them (owner card Q-ch-24).

## Decision

`chronomancer_secondary_metadata::OnLoadSpellCustomAttr` (`AscensionChronomancerSecondary.cpp`) adds
`SPELL_ATTR4_NO_CAST_LOG` to every rank `IsChromaticShardRank` names, beside the movement interrupt flag it already
sets there.

Scope: partial resistance only. The level miss roll of `Unit::MagicSpellHitResult` is untouched; the text does not say
"cannot miss". The flag's other read, `Unit::MagicSpellHitResult` (`!spellInfo->IsPositive() &&
!spellInfo->HasAttribute(SPELL_ATTR4_NO_CAST_LOG)`), adds the debuff resistance and the binary resist chance. It is
inert for this spell: the school damage effect has no aura, so the debuff resistance is not added, and `SpellMgr`
does not mark a spell of school damage and trigger effects as `SPELL_ATTR0_CU_BINARY_SPELL`.

## Consequences

- Prove `f46-shard2` runs 1 and 2 (`--behaviour 567544`): `shard_unresisted` reads 1 (landed over landed plus resisted
  damage of twelve casts without spell penetration `823764`); the control `shard_resist_control` (Shatter Echo,
  twelve casts) reads 0.885 and 0.876. The other 13 entries of `567544` stay `ok` in both runs.
- The other `567544` entries keep `823764`.
- Every other chromatic spell carrying the same DBC flag (Timerend, Unmake, Melt Reality, Anomaly Spike, ...) is still
  resisted: owner card Q-ch-24. An engine change that honours `SPELL_ATTR5_NO_PARTIAL_RESISTS` would make this line
  redundant.
