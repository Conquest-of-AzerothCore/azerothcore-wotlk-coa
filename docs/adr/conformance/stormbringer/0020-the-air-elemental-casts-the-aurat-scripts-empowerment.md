# 0020. The Air Elemental casts the Aurat Scripts empowerment

- Status: accepted
- Date: 2026-12-08
- Mentor ruling: M-17-3 (2026-12-08)

## Context

Aurat Scripts 712431 says "Your pet damage has a $500032h% chance to empower your next Gale, increasing its damage by
200%." In the DBC, 712488 Effect[1] is `ASCENSION_APPLY_AURA_TO_SUMMONS` with `PROC_TRIGGER_SPELL` 500019 and
ProcChance 15, and 500019 has one effect, APPLY_AURA 108 (+200% on Gale, BasePoints 199 + 1), with TargetA 27
`TARGET_UNIT_MASTER`, 15 s, no ProcCharges. The record is built to be cast by the pet at its owner.

`aura_ascension_air_invigoration::Invigorate` rolled the 15% and had the owner cast 500019 on itself, then set one
charge on the owner's own 500019. `Spell::SelectImplicitCasterObjectTargets` resolves `TARGET_UNIT_MASTER` as
`m_caster->GetCharmerOrOwner()` (`Spell.cpp:1870-1871`) and adds a target only when that is not null; a player has
neither, so the cast ran, was counted and applied nothing. Measured before the fix (lane T, fix note tf01): tf01, the
Air Elemental attacked the dummy for 90 s of game time and 500019 was never on the owner, 4 of 4 scenarios; tf02,
4 casts of 500019 counted in two attack windows while the aura read 0 in 6 of 6 windows. With a fixture aura (tf03)
the Gale values are right, so only the aura was missing. Live: 0 events of 500019 in 186 logs (`coa-history`); a
passive talent does not log, so the logs say nothing for or against.

## Options

- Change 500019's target in the spell data: an SQL or DBC override for a record that is already correct for a
  pet caster.
- Have the Air Elemental cast 500019, so `TARGET_UNIT_MASTER` resolves to its owner, and set the charge on the owner's
  aura cast by the pet.

## Decision

The second option. `Invigorate` keeps its roll, its conditions and its one charge; the Air Elemental casts 500019,
and the charge is set on the owner's 500019 looked up with the pet's GUID as caster. No engine file and no SQL.

A 500019 from another caster cannot sit beside it: `Aura::CanStackWith` finds no spell group, specific or stacking
attribute for 500019, reaches the same-rank-chain rule with a non-passive (not multi-slot) aura and returns false, so
`Unit::_RemoveNoStackAurasDueToAura` removes the older one (an earlier Air Elemental's, after a resummon).

## Consequences

- A player with Aurat Scripts gets the empowered Gale from a real proc of the Air Elemental's damage.
- The class file's `712431 chance` counts the casts of the Air Elemental (`owned_creature_spell_cast_count`, entry
  500941) instead of the owner's; `gale_real_proc` and `gale_next_only` observe the real proc and its consumption.
