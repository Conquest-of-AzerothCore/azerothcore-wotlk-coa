# 0034. Corrosive Shot deals double damage to Poisoned targets

- Status: accepted (mentor decision 21, M-r29-2)
- Date: 2026-11-28

## Context

Corrosive Shot `572372` (server Spell.dbc, sha256 4e4ed9ba…): "Gives a $h% chance to shoot an additional shot when
doing damage with your auto shot, dealing $572419s1% Ranged Weapon damage as Nature damage, doubled against Poisoned
targets." Effect[0] is aura 112 `SPELL_AURA_OVERRIDE_CLASS_SCRIPTS`, MiscValue 20007
(`ASCENSION_CLASSMASK_AURASTATE_DAMAGE`), MiscValueB 32 (`AURA_STATE_ASCENSION_POISONED`), BasePoints 99 + 1 = +100%,
class mask (0, 0, 131072). Effect[1] is aura 42 on the extra shot `572419` (Effect[0] 31 weapon percent damage 100%,
SchoolMask 8, SpellFamilyFlags[2] 131072).

Measured before the change (flow author s6b, prove-01, both runs): the extra shot gained +0.81% and -1.09% against a
dummy holding Quel'dorei Poison `586212`, against +100% expected. The positive control `92115 armor_poison_arm`
(Skirmisher, 25% armor ignored on a Poisoned target) read +14.44% / +14.24% against +14.33% on the same fixture, so
the dummy was Poisoned.

Cause. The engine reads MiscValueB 20007 only from aura 303 `SPELL_AURA_MOD_DAMAGE_DONE_VERSUS_AURASTATE`
(`Unit::SpellDamageBonusDone`, `Unit::MeleeDamageBonusDone`); the class-script loops have no case for aura 112 with
MiscValue 20007. The Ranger load contracts convert this shape to aura 303 for Ravager, Hunting Tactics and
Serrations, but not for Corrosive Shot.

The class mask (0, 0, 131072) is not unique to the extra shot: a Spell.dbc scan (family 27, SpellFamilyFlags[2] &
131072) also returns Quills `560966`, `561184`, `561185`, `561186` and `561187` ("Launch darts at up to $i nearby
enemies, dealing ${$m1+0+$AP*0.3} Ranged Physical damage."). Every bit of the three family-27 flag words is used by
some spell, so no fresh bit can narrow the mask.

## Options

- (A) Convert Effect[0] to aura 303 with its mask, as the other Ranger contracts do. It would also double Quills
  against every Poisoned target, which no tooltip states (rejected by the mentor; G-38 would send it to the owner).
- (B) A Ranger spell script on `572419` only that applies the talent's amount to the hit when the target is
  Poisoned, leaving Effect[0] unconverted.

## Decision

Option (B). `spell_ascension_ranger_corrosive_shot` (`AscensionRangerTalents.cpp`) runs on the extra shot's `OnHit`,
before `Unit::CalculateSpellDamageTaken` applies armor, the critical bonus, resilience, absorbs and resists. When the
caster holds `572372` and the hit target has `AURA_STATE_ASCENSION_POISONED`, it raises the hit damage by the
talent's Effect[0] amount (100), read from the aura after checking its aura type, its MiscValueB and that its class
mask matches the hit spell. `rev_20261128_03_ranger_corrosive_shot_poisoned.sql` binds the script to `572419` (no
earlier binding, no rank chain).

## Consequences

- Against a Poisoned target the extra shot deals double damage; Quills and every other spell keep their damage.
- The amount follows the talent record, so a data change of Effect[0] changes the bonus without code.
- 572419's own Description ("Proc chance doubled against poisoned targets") is not part of the claim and is not
  implemented here (observation).
- Regression `ranger-corrosive-shot-doubled-against-poisoned` (10 extra shots at a Poisoned and at a clean dummy):
  the poisoned total over the clean total lies in [1.95, 2.05], and in [0.98, 1.02] after the talent is unlearned
  (control). The poison is removed and set again before each shot: a fixture aura already present keeps its old
  duration, and an early version of the scenario lost one doubled hit of ten when the poison expired while the shot
  was in flight. Verify run 20261128-033022 (PASSED, 2.006 and 1.000).
- Class file entries `572372 poisoned_double` (expected 2.0, unpoisoned control arm) and the positive control
  `92115 armor_poison_arm` prove claim 145.

## References searched

- Combat logs (coa-history `spell 572419`): 1016 SPELL_DAMAGE events by players in 20 logs (school 8), aggregates
  only; the target's poisoned state is not indexed, so the doubling cannot be checked there. `572372`: 0 events.
- CoA Knowledge MCP search "Corrosive Shot": client DBC records only (572372, 572419), nothing beyond the tooltip.
- Snapshots and videos: not searched.
