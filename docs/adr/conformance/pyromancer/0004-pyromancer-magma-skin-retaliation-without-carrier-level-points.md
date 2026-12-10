# 0004. Pyromancer Magma Skin retaliation deals its tooltip amount without the carrier's per-level points

- Status: accepted
- Date: 2026-12-07
- Mentor rulings: M-2a-2 (fix note C2/01, confirmed defect, G-37); owner ruling O-37 points the same way

## Context

Magma Skin 680387 (Pyromancer claim 137): "causing melee and ranged damage taken to deal `${$m2+0+$SP*.05}` Fire
damage to the attacker" (Spell.dbc, `/srv/coa/server-data/dbc`, sha 4e4ed9ba). Effect 1: aura 15, BasePoints 1,
DieSides 1, RealPointsPerLevel 0.4, BaseLevel 1, so `$m2` is 25 at level 60. Player-cast damage carries the class aura
887012 (-20% PvE damage done at level 60): 20 per hit at 0 spell power, 4020 at 100000.

`ApplyContracts` turns effect 1 into a dummy and `aura_ascension_pyromancer_event` (`AscensionPyromancerEvents.cpp`)
deals the hit with `Copy(player, target, 524623, Amount(680387, 1) + 0.05 x Fire spell power)`, a `CastCustomSpell`
with `SPELLVALUE_BASE_POINT0`. The carrier 524623 "Lucifron's Rage" (the damage spell of the talent 524624) has
RealPointsPerLevel 0.25 (BaseLevel 1, SpellLevel 1) on effect 0, and `SpellEffectInfo::CalcValue` adds the level
bonus to a custom base too: int(59 x 0.25) = 14 at level 60. Lot C2 measured 31 and 4031 ((25 + 14) x 0.8) in both
runs of its pair. Live logs (2 events in 186 logs) show the retaliation as `DAMAGE_SHIELD` of 680387 itself, so
524623's per-level points cannot be part of it.

## Options

- Change 524623's DBC-loaded fields: forbidden, the talent 524624 casts 524623 with its own points.
- Deal the hit without a carrier (a direct damage call or another carrier spell): a new damage path, new attribution
  and new modifier behaviour for the hit; a larger change than the defect.
- Keep the carrier and hand it the amount minus its own level bonus, computed from 524623's `SpellInfo` at the
  caster's level with the engine's rule (level clamped to MaxLevel/BaseLevel, minus max(BaseLevel, SpellLevel)).

## Decision

The third option, the smallest diff: a class helper `LevelPoints(caster, id, slot)` (`AscensionPyromancer.cpp`)
returns the per-level points the engine will add for that spell effect, and the 680387 event subtracts
`LevelPoints(player, 524623)` from the amount it hands to `Copy`. The value comes from the carrier's `SpellInfo`, not
a literal, so it follows the caster's level and any DBC change. The same level rule is already written in class code
for Cultist's 500748 (`AscensionCultistEvents.cpp`). Nothing else in the hit changes: the carrier, the target, the
Heat gain, the event gate, the class aura and the log attribution stay as they were.

Regression: `scenarios/pyromancer-magma-skin-retaliation-amount.json`, level 60, creature 36 strikes the caster with
Night Slaughter 23583 four times per arm under Blessed Resilience 33143 (no critical hit against the striker): the
average retaliation hit is 20 at 0 spell power and 60 with QA Test +1000 SP 10030 ((25 + 50) x 0.8). Control arm: the
talent 524624 on the caster casts 524623 after Fire Blast 2136 with its DBC points, (4 + 1 + int(59 x 0.25)) x 0.8 =
15 (no coefficient row exists for 524623). The defect reads 31 and 71 and fails both discriminating assertions.

## Consequences

- Claim 137 (`680387 retaliation_damage`, `retaliation_sp`) expects 20 and 4020; lot C2b re-proves both.
- Only Pyromancer class files change; 524623 keeps its DBC fields for the talent 524624.
- Not changed, recorded for the mentor: the hit is still logged as `SPELL_DAMAGE` of 524623 "Lucifron's Rage" where
  live logs show `DAMAGE_SHIELD` of 680387. Shielded by Flames 704277, the only other `Copy` carrier with per-level
  points (effect 0, 1.5 per level from level 29), gets the same engine addition on its absorb (+46 at level 60, read
  from the code path, not measured).
