# 0011. Thunder Wave's bonus against Volt is applied at damage time

- Status: accepted
- Date: 2026-12-08
- Mentor decision: M-11-2 (F-25), confirmed defect, no owner card

## Context

Thunder Wave 707220 states "Deals $504900s1% increased damage to enemies affected by Volt". 504900 "Volt" holds
Effect[0] aura 271 (SPELL_AURA_MOD_DAMAGE_FROM_CASTER), BasePoints 49 + DieSides 1 = 50, class mask word 2 = 4, which
Thunder Wave matches (SpellFamilyFlags[2] 36), and has Volt's duration index (85, 18 s). Nothing in the server or the
pending SQL applied 504900, and every Volt rank (500928, 501403-501411) carries its own aura 271 at 0 with no class
mask, so Thunder Wave hit a Volt target for x1.0047 (lot L fix note 04, 200 trials); with 504900 cast by hand it hit
for x1.5085. In family 22 only Razorwind 806223 shares the mask bit, and Razorwind deals no damage (three dispel
mechanic effects). Thunder Wave also refreshes Volt to 18 s (Effect[1] 173, `Spell::EffectAscensionRefreshAura`,
which calls `Aura::SetDuration`/`RefreshDuration` and runs no script hook). No live combat log holds a 504900 or a
Thunder Wave event.

Thunder Wave's school mask is Nature + Arcane (72) while its text names Arcane spell power (`$spa*.65`); its
`spell_bonus_data` row (F-24) takes the engine's school-mask spell power, which counts a spell power aura whose school
meets either school.

## Options

- Apply 504900 as a companion aura beside Volt from an AuraScript on the ten Volt ranks: Thunder Wave's refresh of
  Volt runs no aura script hook, so the companion's own 18 s would end before a refreshed Volt, or would need an
  unlimited duration that the client shows on the target as a second, timerless Volt.
- Write 504900's amount and class mask into Volt's empty Effect[2] at load: Volt's effects are also targets of talent
  spell modifiers, and the change alters every Volt readback.
- A damage-taken UnitScript: when a spell that 504900's family and Effect[0] class mask affect hits a target holding a
  Volt rank from the attacker, multiply the damage by 1 + 504900's Effect[0] value for that attacker.

## Decision

The third option, `stormbringer_volt_damage_from_caster` in `AscensionStormbringerLightning.cpp`. The bonus follows
the presence of the attacker's Volt at the hit, so it lasts as long as that Volt, every refresh included, and ends
with it; 504900's value and mask come from the DBC through `SpellEffectInfo::CalcValue` with the attacker, as an
applied aura would compute them. No talent check: Thunder Wave is only cast through its talent 705692.

## Consequences

- Scenario `stormbringer-thunder-wave-volt-bonus` reads the damage-taken hooks on a fixed 1000 (1000 without Volt,
  1500 with it and after Thunder Wave's refresh, 1000 once Volt is gone, Forked Lightning 1000 as a control) and the
  landed-hit ratio; the class file holds lot L's `volt_bonus` hit ratio.
- 504900 is never applied, so no aura reads 504900 on the target; a hand cast of 504900 would add its own 50% on top.
