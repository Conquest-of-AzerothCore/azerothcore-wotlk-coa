# 0020. Serrations' poisoned bonus reaches every Ranger ability

- Status: accepted (owner ruling Q-rg-19 all_abilities)
- Date: 2026-11-27

## Context

Serrations `705050` / `707850` (server Spell.dbc, Description[enUS]): "Increases your damage against bleeding or
Poisoned targets by $s1%." ($s1 = 5 and 10).

The bleeding half is Effect[0], aura 303 with state 18 and no class mask: every Ranger damage gains it. The poisoned
half is Effect[1], aura 112 MiscValue 20007 MiscValueB 32 (AURA_STATE_ASCENSION_POISONED), authored with the class
mask (0, 134217728, 0): the SpellFamilyFlags[1] of Skullpiercer (`501715`-`501723`, `802036`), the same mask as
Hunting Tactics `300897`. `ApplyRangerSerrationsContract` converts it to aura 303 with
`ASCENSION_CLASSMASK_AURASTATE_DAMAGE`, and `AuraEffect::IsAffectedOnSpell` (`Unit.cpp:9435`, `11605`) then gave the
poisoned bonus to Skullpiercer only.

Measured before the change (own lane prove-02, real Poison Quiver `800260` on the dummy, 648 hits per arm): Quick
Shot `572732` read 1.0004 / 0.9988 (+5% stated) and 1.0025 / 0.99857 (+10% stated); Skullpiercer read +4.76 / +5.00%
and +10.08 / +10.07% (prove-03).

The owner ruled that the poisoned bonus applies to all the Ranger's abilities, as the tooltip reads (Q-rg-19, against
the recommendation to keep the data's mask; no live evidence either way: coa-history holds 0 events of `705050`).

## Options

- (A) Keep the authored mask: the poisoned half boosts Skullpiercer only.
- (B) Clear the mask of the poisoned half in the Ranger contract: the family check alone remains, so every Ranger
  ability gains the bonus against a Poisoned target, like the bleeding half.
- (C) A mask listing the Ranger damage abilities one by one. Rejected: it would miss abilities added later and
  equals (B) for today's spells.

## Decision

Option (B). `ApplyRangerSerrationsContract` (`AscensionClassMechanics.cpp`) converts Effect[1] only when it still
holds MiscValueB 32 and the authored mask (0, 134217728, 0), and clears the mask with the conversion; any other shape
logs an error. `IsAffectedOnSpell` keeps the family-27 check, so only Ranger spells gain the bonus. No engine file,
no SQL, no client text.

## Consequences

- Every Ranger ability (weapon and spell paths) deals +5% / +10% against a target with AURA_STATE_ASCENSION_POISONED;
  Skullpiercer is unchanged. Spells of other families (items, racials) do not gain it.
- The #5421 regression `ranger-serrations-bleed-and-poison-damage.json` used Hunting Shot `801191` as the negative
  control outside the mask; it now asserts the bonus on Hunting Shot against a poisoned target.
- Regression `apps/coa-gameplay-test/scenarios/ranger-serrations-poisoned-every-ability.json`: a real Poison Quiver
  poisons one dummy; native done-damage queries from a base of 1000 against the poisoned and the clean dummy. Run
  `20261127-230100`: Quick Shot 1.05 / 1.10, Precision Shot `572113` 1.0504 / 1.1001, Skullpiercer `501721`
  1.05 / 1.10, without Serrations 1 for all three, the clean dummy 1.
- Class entries `705050` / `707850 hit_ratio poisoned` (Quick Shot against a real Poison Quiver) carry claims 205
  and 257 with the bleeding and Skullpiercer entries.
- Hunting Tactics `300897` keeps its Skullpiercer mask; the ruling covers Serrations only.

## References searched

coa-history: 0 events of `705050`. Community snapshots: the same tooltip sentence. Nothing found elsewhere.
