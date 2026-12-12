# 0016. War Heal and Partners in Flames target the caster

- Status: accepted (mentor M-11-A1, 2026-12-03)
- Date: 2026-12-03

## Context

Claim 31: Lesser Pestilence of War `802604`, "Damage dealt by the Imp has a 20% chance to heal you for
${803254m1+803254ppl1+AP*.1} health." Claim 52: Partners in Flames `500578`, "Fire damage dealt by your Greater Imp now
has a 25% chance to empower you, increasing your damage dealt by 5% for 10 sec."

In Spell.dbc (`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`) War Heal Pet `803254` has Effect[0] SPELL_EFFECT_HEAL and
Partners in Flames `500605` has Effect[0] SPELL_EFFECT_APPLY_AURA SPELL_AURA_MOD_DAMAGE_PERCENT_DONE (MiscValue 127,
BasePoints 4 + 1 = +5%, DurationIndex 1). Both have EffectImplicitTargetA 27, TARGET_UNIT_MASTER, and TargetB 0.

The class code casts both from the player: `Cast(player, player, 500605)` for `520662` and `Cast(player, player,
803254)` for `802604` (`AscensionXorothEvents.cpp`). `Spell::SelectImplicitCasterObjectTargets` resolves
TARGET_UNIT_MASTER to `m_caster->GetCharmerOrOwner()` (`Spell.cpp:1863-1865`). A player has no charmer or owner, so the
effect selects no target. Lot E7b measured the procs at their rate (803254 cast 19 times over about 99 imp hits, 500605
cast 9 times over 32 Burning Slap hits) with no heal and no aura on the caster, and a direct cast of each spell at the
caster emitted SMSG_SPELL_GO and healed nothing or applied nothing. No live log names 803254 or 500605.

## Options

- Cast both spells from the imp, so TARGET_UNIT_MASTER resolves to the player.
- Keep the player as the caster and give Effect[0] of both spells the caster as target in the class contract.

## Decision

The contract sets Effect[0] TargetA to TARGET_UNIT_CASTER and clears TargetB for 803254 and 500605, as it already does
for `805679`. The player stays the caster: the class's spell bonus table gives 803254 an attack power coefficient of
0.10 for its caster (`AscensionXorothData.h:57`), which is the tooltip's `$AP*.1` of the player. A cast from the imp
would read the imp's attack power. A sweep of every `Cast(player, <x>, id)` in the class files found TargetA 27 only on
these two spells. Only the class code changes; the engine is right that a player has no master.

## Consequences

- A War Heal proc heals the player for 1 + 0.10 x the player's attack power; a Partners in Flames proc puts the +5%
  damage done aura on the player for 10 s.
- Regressions (lot E8a): the E7b proc forms with a heal read of 803254 and an aura read of 500605 on the caster, each
  with a control that reads 0.
