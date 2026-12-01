# 0003. Primalist spell power and deflection exceptions in Unit.cpp

- Status: accepted (provisional number, numbered at merge)
- Date: 2026-11-29
- Owner decisions: OD-01 A, OD-02 A, OD-03 A (2026-11-29)

## Context

Three Primalist (family 37) tooltip promises failed in the shared engine, measured under a real spell power aura
(Twilight Flames 1175473, +861 SP on every magic school) or a real deflection aura (Deterrence 19263):

- OD-01. `Unit::SpellDamageBonusDone` let seven Physical Primalist chains read Nature spell power, only on effect 0, a
  `SPELL_EFFECT_SCHOOL_DAMAGE` effect 0 and `DmgClass` Magic (Judgement of The Three Hammers 520468 at any class).
  Six more chains whose tooltips add spell power read the Physical school's, which no magic aura raises: Mountain
  Hammer 681130 (681424: 549 measured against [775, 795]), Mountain Fury's damage helper 806186 (effect 1, `DmgClass`
  Melee; 806185: 795 against [1200, 1235]), Boulder Dash 500693 (`DmgClass` Melee; 500692: 50 against [707, 723]),
  Geode 804002 (706220: 140 against [365, 381]), Seismic Spike 804433 (582532: 744 and 808 against [1638, 1778]) and
  Seismic Crash 803981 (a `SPELL_AURA_PERIODIC_DAMAGE` effect 0; 503264: 1675 against [2395, 2425]), with its ranks
  503265 and 503266 outside the chain.
- OD-02. Magma Fissure 802793 (ranks 803826-803829, Fire): "100% of your higher Fire or Nature Spell Power". Only
  Magma Geode 803140 took the higher of the two; +10000 Nature SP gave 803829 1938 and 1974 against [10210, 10652].
- OD-03. Terrasurge 681119 (ranks 681223-681227, 574160-574162): "Pierces through absorption, deflection, and
  reflection effects." `Unit::MagicSpellHitResult` rolled `SPELL_AURA_DEFLECT_SPELLS` for it (`DmgClass` Magic), so
  Deterrence deflected every cast (574162 `pierce_deflect`: 0 hits against 1).

The owner chose option A on all three cards. `Unit.cpp` is a shared engine file (ADR 0591), so every change stays
gated on family 37 and the named chains.

## Options

- OD-01: redirect the 13 chains to Nature spell power (A), or leave the engine (B, the six keep +0 from real spell
  power). OD-02: extend max(Fire, Nature) to Magma Fissure (A), or keep Fire and rewrite the text (B). OD-03: let
  Terrasurge pierce deflection (A), or keep the deflection and rewrite the text (B).
- For OD-03, also: exempt every `SPELL_ATTR0_NO_IMMUNITIES` spell from deflection, or add a `SpellInfo` flag. Both
  change other classes' deflection (Cultist Twisted Seal 525065 is deflected today) or rebuild most of the tree
  (`SpellInfo.h`); the controller ruled for Terrasurge's chain only (OQ-5).

## Decision

- `UsesPrimalistNatureSpellPower` names the 13 chains with their own effect index, effect type and damage class:
  the seven of before with their old gates unchanged; Mountain Hammer, Geode and Seismic Spike on a Magic effect 0
  `SCHOOL_DAMAGE`; Boulder Dash on a Melee effect 0 `SCHOOL_DAMAGE`; Mountain Fury 806186 on a Melee effect 1
  `SCHOOL_DAMAGE`; Seismic Crash 803981, 503265 and 503266 on a Magic effect 0 `SPELL_AURA_PERIODIC_DAMAGE` read as a
  DoT. Only the spell power school changes: the damage school, mitigation and the `spell_bonus_data` coefficients
  (681130 0.355, 806186 0.65, 500693 1.0, 804002 0.349, 804433 1.2675, 803981/503265/503266 0.2 per tick) stay.
- `UsesPrimalistHigherFireOrNatureSpellPower` adds the Magma Fissure chain, Fire school only, to Magma Geode's
  max(Fire SP, Nature SP). Magma Fissure keeps its Fire damage school: Magma Geode's Fire|Nature school
  (`AscensionPrimalistEarthshaping.cpp`) is not copied.
- `PiercesPrimalistDeflection` skips the deflection roll of `MagicSpellHitResult` for the Terrasurge chain. Its miss,
  resist and reflection handling are unchanged (it already cannot be reflected: `SPELL_ATTR0_NO_IMMUNITIES`).

## Consequences

- Conformance prove of 681424, 806185, 500692, 706220, 582532, 503264, 803829 and 574162 (two runs, fix wave P1):
  the eight alerts above pass (681424 786; 806185 1227 and 1224; 500692 718; 706220 373; 582532 1768 and 1716;
  503264 2405; 803829 10405 and 10642; 574162 `pierce_deflect` 1, with the Stoneshard deflection control still
  deflected). The four remaining alerts of that selection belong to other items of the wave.
- `primalist-physical-coefficients` now asserts the Nature spell power gain of the six added chains and Magma
  Fissure's max (not sum) of Fire and Nature; its Seismic Crash 503264 Nature aura assertion moves from 0 to 8-9.
- Item and base spell power apply to every school, so Geode's and Seismic Crash's item spell power gains do not
  change.
- ADR 0591: the finished classes' generation is unchanged and no finished class has a family-37 damage spell, so their
  reruns are expected to show no change.
