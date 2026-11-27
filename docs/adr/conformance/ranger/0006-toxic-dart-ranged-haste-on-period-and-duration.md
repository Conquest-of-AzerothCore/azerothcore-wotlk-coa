# 0006. Toxic Dart's ranged haste shortens its period and its duration

- Status: accepted; the script is built but waits for its `spell_script_names` binding (owner question Q-sql-1, rows
  13-20). Mentor decisions M-r11-1, M-r11-2, M-r11-3; fix notes N20, N26, N27.
- Date: 2026-11-27

## Context

- Toxic Dart `807237` and ranks `807324`-`807330` (server Spell.dbc): Effect[0] aura 3 `SPELL_AURA_PERIODIC_DAMAGE`,
  EffectAmplitude 3000, DurationIndex 106 (24000 ms), AttributesEx5 `SPELL_ATTR5_EXTRA_INITIAL_PERIOD` (a tick at
  application, so 9 ticks), SpellFamilyFlags[0] `0x8000`. Description: "Periodic damage dealt by this benefits from
  your ranged haste".
- Fix-lane pair `20261127-191658` / `20261127-191850` (N20): period 2999.5 / 2988.5 ms at a ranged attack time of
  2077.92 ms; N26 arm 4 read amplitude 1500 and duration 23600 unchanged under the same ranged haste. No Ranger code
  delivers the clause.
- Live logs (N26, 186 logs): 17 ticks in 180 applications and 11 in 27, lifetimes 11.3-22.0 s, none at 24 s. The tick
  count stays fixed while the lifetime moves, so one live factor divides period and duration together. Ruling M-r11-1:
  ranged haste divides both; the tick count is unchanged. The owner can overturn it.
- DBC `707699` "Toxic Dart" Rank "Passive (Haste passive)": aura 316 `SPELL_AURA_PERIODIC_HASTE`, mask `0x8000`,
  MiscValueB 2, granted by nothing. The engine reads aura 316 as cast speed (`UNIT_MOD_CAST_SPEED`) for both the period
  (`SpellAuraEffects.cpp:729-730`) and the duration (`Spell.cpp:3292-3293`, `SpellAuras.cpp:856-857`, `:900-903`) and
  never reads its MiscValueB. MiscValueB 2 = ranged is an inference from the DBC text, not from code.

## Options

- A. Grant `707699` (a `ClassSpells` row) and teach the engine MiscValueB 1/2 = melee/ranged haste: a shared edit of
  `Unit.cpp`, `Spell.cpp`, `SpellAuras.cpp` and `SpellAuraEffects.cpp` that also changes every other class's
  MiscValueB 1/2 periodic-haste spell, resting on an inferred field. Rejected (G-37 criterion 4).
- A'. Grant `707699` as it stands: the period and duration would follow cast speed, not ranged haste; Light Quiver and
  Deft Hands would not move them. Rejected.
- B. A Ranger SpellScript and AuraScript pair on the eight ranks, reading the ranged attack speed factor.

## Decision

Option B, in `AscensionRangerScaling.cpp`, registered once as `spell_ascension_ranger_toxic_dart`
(`RegisterSpellAndAuraScriptPair`). `Validate` accepts `807237` and `807324`-`807330` with family 27, flags `0x8000`,
Effect[0] aura 3 and a positive duration; the spell part loads only for a Ranger caster. The factor is the caster's
`m_modAttackSpeedPct[RANGED_ATTACK]` (attack time / base attack time).

- Period: `DoEffectCalcPeriodic` on Effect[0] multiplies the amplitude by the factor. The hook runs before
  `SPELLMOD_ACTIVATION_TIME` (`SpellAuraEffects.cpp:709`, `:725`), so Razorquills, Lethal Wounds and Skirmisher apply on
  top, and `CalculatePeriodic` resets the amplitude from the DBC first, so a refresh does not compound.
- Duration: `BeforeHit` (`Spell.cpp:2712`, before `DoSpellHitOnUnit`) sets `SPELLVALUE_AURA_DURATION`, which
  `Spell.cpp:3295-3302` applies to a new aura and to a refresh. The value follows the engine's order: the spell's
  maximum duration, the caster's `SPELLMOD_DURATION` (Echoes of War `301327`), `Unit::ModSpellDuration` against the hit
  unit (target mechanic and dispel-type duration mods), then the factor. No diminishing group applies: family 27 has
  no case in `GetDiminishingReturnsGroupForSpell` and the only mechanic is bleed.
- `707699` stays ungranted. Granted, its aura would add cast speed on the stock path (`HasAuraTypeWithAffectMask`
  matches mask `0x8000`) and haste would apply twice.

## Consequences

- With the binding rows, a level-60 Ranger with Light Quiver `800261` and Deft Hands `707417` (ranged factor 0.8658)
  casts Toxic Dart with period 2597 ms and duration 20779 ms, 9 ticks as without haste; with Razorquills `705072` and
  `500022` as well, period 1298 ms and 17 ticks. A recast under haste refreshes to 20779 ms, not 24000 ms. Cast speed
  alone moves neither.
- Until the owner answers Q-sql-1 the pair is registered but bound to no spell, and the worldserver logs "Script named
  'spell_ascension_ranger_toxic_dart' is not assigned in the database." at startup. The rows are eight explicit
  `spell_script_names` entries, one per rank.
- Regression `apps/coa-gameplay-test/scenarios/ranger-toxic-dart-ranged-haste.json`, direct assertions, no checker.
  It fails until the binding rows are applied; its proving run waits for them.
- `ModSpellDuration` is reapplied by the script because the override replaces the engine's computed duration; without
  it, target-side poison and bleed duration reductions would be lost.
- Not changed: Accelerated Toxins `707700` (the same aura 316 with MiscValueB 1, melee haste on Deepwood Poison) is
  granted by nothing; recorded as an observation (M-r11-4).
