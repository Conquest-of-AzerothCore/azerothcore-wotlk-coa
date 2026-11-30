# 0004. Primalist earth tooltip contract fixes

- Status: accepted (provisional number, numbered at merge)
- Date: 2026-11-29

## Context

The Primalist (class 31) conformance pass left seven alerts whose tooltips state one reading only (G-37, settled
without an owner question: `owner-page/cards.json` `auto_settled`). Values below are from the server `Spell.dbc`.

- Quakeformer 680419, "Casting Wildclaw and Seismic abilities now has a $h% chance to refresh a charge of Quake":
  the `spell_proc` mask `(81, 4194304, 262144)` covered Wildclaw, Seismic Crash, Spike, Tremor and Grasp but not
  Seismic Smash 300693 (`SpellFamilyFlags[2]` 0x400) or Seismic Wave 805462 (`SpellFamilyFlags[1]` 0x100).
- Terrasurge (ranks 681119, 681223-681227, 574160-574162), "Pierces through absorption, deflection, and reflection
  effects": nothing set `SpellInfo::AscensionIgnoreAbsorb`, so absorbs took the damage.
- Heavy Earth 706160, "grant you Heavy Earth per each stack of Earthshaping consumed": the script added one stack of
  560142 (`StackAmount` 15, effect 0 base 5) and raised its amount to `5 * stacks`, so the buff showed one stack.
- Earthquake (chain head 520412), "`${$m1+0+$spn*0.3+$AP*.15}` Nature damage every $T1 sec": no `spell_bonus_data`
  row, so the periodic ticks dealt their base only.
- Stonefaced 706201 grants Earth's Rage stacks through 573215, whose effect 1 (`TRIGGER_SPELL_DELAYED`) casts Call of
  the Mountain 680472 without the 680406 talent. `mountain_talent_metadata` already removed the same leak from 806068.
- Spiritbound 681364, "reduces the cooldown of your Seismic abilities by 1 sec": 681365 lists Crash, Spike and Smash;
  the script added Grasp but not Seismic Tremor 680442 or Seismic Wave 805462.
- Earth's Embrace 806143, "healing you for `${$m2+0+$SP*.5}` every $t2 sec": no `spell_bonus_data` row.

## Options

- Fix each spell on the Primalist side (SQL rows and the Primalist scripts). Chosen: every change is gated on the
  spell ids or family 37, so no other class is touched.
- Change the shared engine paths (proc masks, absorb rules, aura stacking). Rejected: the defects are in the
  Primalist data, and engine changes would rerun the finished classes for no gain.

## Decision

1. `rev_20261129_20_primalist_earth_procs_and_coefficients.sql`: Quakeformer 680419 mask `(81, 4194560, 263168)`,
   the Earth's Guidance six-spell Seismic set plus Wildclaw; `spell_bonus_data` 520412 (dot 0.3, ap_dot 0.15) and
   806143 (dot 0.5).
2. `AscensionPrimalistSecondary.cpp`: `AscensionIgnoreAbsorb` on the nine Terrasurge ranks (deflection stays in the
   engine packet).
3. `AscensionPrimalistHeavyEarth.cpp`: `Aura::SetStackAmount` to the consumed Earthshaping stacks (capped at the
   buff's `StackAmount`); `AuraEffect::CalculateAmount` multiplies the 5% by the stack count.
4. `AscensionPrimalistMountain.cpp`: effect 1 of 573215 removed when it triggers 680472.
5. `AscensionPrimalistGuidance.cpp`: Spiritbound's effect 0 also reduces the Seismic Tremor and Seismic Wave chains.

## Consequences

- Flipped alerts: `680419 seismic_smash_charge_refresh`, `574162 pierce_absorb`, `706160
  heavy_earth_stacks_per_consumed`, `520745 damage_base/damage_sp/damage_ap`, `706201 no_call_of_mountain_leak`,
  `681364 seismic_tremor_cd_ready/seismic_wave_cd_ready`, `806143 heal_sp_magic_aura`.
- Call of the Mountain is still granted at five Earth's Rage stacks with 680406 (`aura_ascension_mountain_threshold`).
