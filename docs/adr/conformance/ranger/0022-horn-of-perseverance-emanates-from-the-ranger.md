# 0022. Horn of Perseverance emanates from the Ranger

- Status: accepted (fix note F1, mentor decision M-r16-2 with amendment A1)
- Date: 2026-11-28

## Context

Horn of Perseverance `800088` (server Spell.dbc): "Generates 1 Advantage. Emanate an aura for $d that reduces the
resource costs of spells by $s1% for party and raid members within $a1 yds. While active, you generate 3 Focus every
$t3 sec. All Ranger's Horn spells share a cooldown." ($a1 = 100.) Effect[0] is 35 `APPLY_AREA_AURA_PARTY` (aura 72,
-10%) with TargetA 56 `TARGET_UNIT_CASTER_AREA_RAID` and radius index 12 (100 yd). Effect[1] is a DUMMY with the same
target; Effect[2] is the caster's Focus energize.

TargetA 56 hits every raid member in range at the cast, and each hit unit owns its own copy of the area aura
(`Spell.cpp:3172-3175`), which `UnitAura::FillTargetMap` spreads from that owner (`SpellAuras.cpp:2927-2942`). Measured
(t11a prove-02, runs `20261127-221727` and `20261127-221856`): an ally 150 yd away held the aura while another ally
stood at 95 yd, and did not hold it alone. An ally also kept its own copy after leaving the radius.

A `Spell.dbc` scan of area-aura effects (35/65) finds no stock spell with TargetA 56; the only ones are the two
Ranger Horns `800087` and `800088`. Stock area auras (157 party and 222 raid) use TargetA 1.

## Options

- TargetA to `TARGET_UNIT_CASTER` alone: the party area aura then spreads only to the caster's subgroup
  (`IsInPartyWith`), so a raid member of subgroup 2 loses it. Rejected (A1).
- TargetA to `TARGET_UNIT_CASTER` and Effect to `SPELL_EFFECT_APPLY_AREA_AURA_RAID` (the dominant stock shape).

## Decision

`ApplyHornOfPerseveranceRaidAura` (`AscensionRangerTalents.cpp`, beside the Horn of War target contract) changes
`800088` Effect[0] to `SPELL_EFFECT_APPLY_AREA_AURA_RAID` with TargetA `TARGET_UNIT_CASTER` and an empty TargetB,
only while the record holds family 27, Effect 35, aura 72, TargetA 56 and radius index 12; any other shape logs an
error. Effect[1], Effect[2] and `800087` are unchanged. No engine file, no SQL, no client text.

## Consequences

- The aura comes only from the Ranger: no relay beyond 100 yd through other holders.
- Allies lose the aura when they leave the radius or when the Ranger's aura ends; raid members of every subgroup
  within range receive it (`IsInRaidWith`).
- The radius edge moves from 104.16 yd (100 + 2.66 cast leeway + the target's 1.5 combat reach) to 103.0 yd
  (100 + both 1.5 combat reaches, `IsWithinDistInMap`, no leeway).
- Regression `apps/coa-gameplay-test/scenarios/ranger-horn-of-perseverance-no-relay.json`. Run `20261127-232300`:
  the ally at 95 yd and the subgroup-2 raid member at 95 yd hold the aura (1, 1); ally2 at 150 yd behind the ally does
  not (0). Control: ally2 moved to 95 yd gains it (1); the ally moved to 150 yd loses it (0).
- Observation, not changed here: Ranger's Horn of Coordination `800087` has the same TargetA 56 party shape and needs
  its own claim measurement.

## References searched

coa-history: 15,462 Horn of Perseverance energize ticks, with no radius information. Nothing found elsewhere.
