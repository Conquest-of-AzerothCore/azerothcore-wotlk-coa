# 0030. Poison Quiver ticks for its displayed points, without the per-level term

- Status: accepted (owner ruling O-37, mentor decision 16, M-r24-1)
- Date: 2026-11-28

## Context

Poison Quiver `800260` (server Spell.dbc): "Ranged abilities fire a poisoned arrow, dealing $500104o1 Nature damage
over $500104d, stacks $500104u times." The class code casts `500104` on the target of each ranged ability while the
quiver is up (`AscensionClassMechanics.cpp`, `SPELL_RANGER_POISON_QUIVER_DAMAGE`), with the Ranger as caster.

`500104` Effect[0]: aura 3 SPELL_AURA_PERIODIC_DAMAGE, EffectBasePoints 5, EffectDieSides 1,
EffectRealPointsPerLevel 0.636364, Amplitude 3000 ms over 15000 ms, BaseLevel and SpellLevel 14, MaxLevel 0,
EquippedItemClass -1, SpellFamilyName 27. It has no SkillLineAbility row, so the client displays its points at skill
rank 0 ([ADR 0014](../../0014-level-scaled-tooltip-values-use-the-skill-rank.md)): `$500104o1` = 5 ticks of 6 = 30.

Stock `SpellEffectInfo::CalcValue` adds `int((60 - 14) x 0.636364) = 29` at level 60, so each tick is 35. Measured
before the change (m24 prove-01, entry `poison_tick`, both runs): one Quick Shot `572732` with the quiver held dealt
five ticks totalling 140 to a level 60 creature, i.e. 5 x 28 = 5 x 35 x 0.8 after the class tuning `887009`.

Owner ruling O-37: when a tooltip borrows a `$m` token without `ppl`, the server follows the displayed value. Its
applications so far:

- Sun Cleric ADR 0044: foreign tokens of 704931 and 704911 (no ability row), RealPointsPerLevel cleared in the class
  contracts.
- Felsworn ADR 0002: foreign token of 805241 (no row), by mentor derivation.
- Bloodmage ADR 0014: own `$m1` tokens, only after a fresh owner confirmation.

`$500104o1` is a foreign token on a spell with no row and no weapon branch, the case O-37 covers. Mentor decision 16
(M-r24-1) separated it from triage group B (weapon-requiring spells, whose display depends on the weapon) and
pre-approved this change once a level 60 creature tick read 35, which it did.

## Options

1. Clear EffectRealPointsPerLevel on 500104 Effect[0] in the Ranger spell contracts, guarded on the effect, the aura,
   BasePoints 5, DieSides 1 and the current per-level value, as Sun Cleric ADR 0044 option 1.
2. Cast 500104 with custom base points from the class code. Rejected: it rebuilds CalcValue at one call site and
   leaves any other caster of 500104 on the per-level value.
3. Keep the per-level term and change the client text. Rejected by O-37.

## Decision

Option 1, in `ranger_secondary_contracts` (`AscensionRangerSecondary.cpp`), keyed to spell 500104 (SpellFamilyName
27). A data change to any guarded field makes the contract skip it. The engine is untouched.

## Consequences

- Each Poison Quiver tick is 6 before modifiers, 30 over the five ticks at every level. Against a creature the class
  tuning `887009` makes it 6 x 0.8 = 4.8, truncated to 4 by `Unit::SpellDamageBonusDone`, so 20 over five ticks.
- Gameplay change for the owner page: the poison drops from 35 to 6 per tick at level 60.
- Regression `ranger-poison-quiver-ticks-the-displayed-points` (level 60 dummy, 823764 removing the partial Nature
  resists): one Quick Shot with the quiver held deals 5 ticks totalling 20; the control Toxishot `681293`, another
  Ranger Nature poison with a per-level term (BasePoints 4, 0.21 per level, BaseLevel 25), still deals 6 ticks of
  int((5 + 7) x 0.8) = 9, 54 in all. Passed twice (verify runs 20261128-021651 and 20261128-022944 at e3f45b3698).
- Class file entry `800260 poison_tick` (expected 20) proves claim 292: 20 in both runs of prove owner11/prove-01.
- The earlier read of 12 per tick on an enemy player (s5b) is a different path and stays unexplained; this change
  does not depend on it.

## References searched

- Combat logs (coa-history, 186 logs): 6545 SPELL_PERIODIC_DAMAGE events of 500104 from players in 18 logs, no crits,
  1 to 528 per tick, mean 159; the only player-target rows (log 74) read 9 to 14. They are aggregates without level,
  stack count, gear or talents, so they reproduce neither 6 nor 35 per stack. Under the G-11 trust order the owner
  ruling ranks above them; the gap stays an observation for the mentor.
- Snapshots and CoA Knowledge: not searched for this change beyond the tooltip and the server DBC.
