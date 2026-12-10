# 0032. Lethargy no longer triggers Sporelord

- Status: accepted (owner ruling O-22, card Q-v-14, 2026-12-02)
- Date: 2026-12-02

## Context

Lethargy 804979 (applied by Wilt and Miasma under talent 573307) states: "Reduces an enemy's chance to hit by
$503952s1% and increases their Nature Damage taken from you by $s3% for $d. Dispelling this effect increases the
dispeller's resource costs by $801013s1% for $801013d." In server `Spell.dbc`, `804979`:

- `Effect[0]`: replaced in `AscensionVenomancerContracts.cpp` by 503952's hit-chance reduction (-3%, aura 333).
- `Effect[1]`: `SPELL_EFFECT_TRIGGER_SPELL` (64) triggering Sporelord 804990 (`SPELL_EFFECT_APPLY_AREA_AURA_RAID`,
  aura 79 `SPELL_AURA_MOD_DAMAGE_PERCENT_DONE`, all schools, +10% per stack up to 3 stacks on the caster).
- `Effect[2]`: aura 271 `SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN` misc 8 (Nature), BasePoints 4 + DieSides 1 = +5%.

No tooltip promises a damage-done buff to the caster from Lethargy, Sporelord 804990's own text describes an enemy
debuff limited to Mushroom/Fungarian damage, and 186 live logs (`coa-history`) hold 657 Lethargy apply/refresh events
with 0 Sporelord 804990 events (rootcause `c11.md`). Every Lethargy application was granting the Venomancer up to +30%
damage done in all schools and confounding the +5% Nature damage taken check (slot 129.0).

## Options

- Clear `Effect[1]` and its `TriggerSpell` in the existing 804979 contract so Lethargy no longer triggers 804990 while
  keeping `Effect[0]` (hit chance) and `Effect[2]` (+5% Nature damage taken). Chosen by the owner (O-22).
- Keep the unintended Sporelord trigger. Rejected by the owner.

## Decision

In `AscensionVenomancer::ApplyContracts` (`AscensionVenomancerContracts.cpp`), inside the existing `if (id == Lethargy)`
block, set `info->Effects[EFFECT_1].Effect = 0;` and `info->Effects[EFFECT_1].TriggerSpell = 0;`. `Effect[0]` (hit
chance from 503952) and `Effect[2]` (+5% Nature damage taken) remain untouched.

## Consequences

- Gameplay change: applying Lethargy no longer grants Sporelord 804990 (+10% per stack, up to +30% damage done) to the
  Venomancer or nearby raid members.
- Regressions (spell 573307): `nature_taken` (+5% Nature damage taken on Serpent's Fang using
  `spell_damage_with_resist_total`, [28113, 28203] vs [26775, 26860] control) and `no_sporelord` (0 stacks of 804990 on
  the caster after a Wilt tick with 573307 learned).
