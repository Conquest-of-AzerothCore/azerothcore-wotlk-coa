# 0003. Liberation breaks and dispels on the ally

- Status: accepted (mentor M-3-1b, 2026-12-03)
- Date: 2026-12-04

## Context

Liberation `803963` (claims 397 and 398): "Instantly breaks an ally free of any stun, fear, or polymorph effects and
grants immunity to such effects for $d." and "Dispels $807140s3 harmful magic effects from the ally." In Spell.dbc
(`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba...`) `803963` has three aura 77 SPELL_AURA_MECHANIC_IMMUNITY effects,
MiscValue 12 (stun), 5 (fear) and 17 (polymorph), all TARGET_UNIT_TARGET_ALLY, and AttributesEx 0. The helper
Freedom `807140` has Effect[2] SPELL_EFFECT_DISPEL, MiscValue 1 (Magic), TARGET_UNIT_TARGET_ALLY, BasePoints 1 with
DieSides 1 (`$s3` = 2); its Effect[0] and Effect[1] are DUMMY with no target and no handler.

Lot I pass 2 counted pair p06 (both runs) cast Liberation at an ally holding Stun `56` and Frostbolt `116`: the
immunity aura landed on the ally, yet it stayed stunned and kept Frostbolt. Two causes in Guardian code:

- `AscensionGuardianAbilities.cpp` cast `807140` at the caster after Liberation, so the dispel never reached the ally.
- A mechanic immunity aura removes the existing auras of its mechanics only with `SPELL_ATTR1_IMMUNITY_PURGES_EFFECT`
  (`SpellInfo::ApplyAllSpellImmunitiesTo`), which `803963` lacks.

## Options

- Break: give `803963` `SPELL_ATTR1_IMMUNITY_PURGES_EFFECT` in the Guardian spell contracts, so the engine removes
  the auras of the spell's own DBC mechanics on apply; or remove mechanics 12, 5 and 17 from the target in the
  Liberation script.
- Dispel: cast `807140` at Liberation's explicit target.

## Decision

`AscensionGuardian::ApplyContracts` adds `SPELL_ATTR1_IMMUNITY_PURGES_EFFECT` to `803963`; the mechanic list stays in
the DBC. The Liberation script casts `807140` at its explicit unit target, and at the caster when there is none.

## Consequences

- An ally under a stun, fear or polymorph is freed when Liberation lands, and two harmful Magic effects are dispelled
  from it instead of from the Guardian.
- With the attribute, `Spell::CheckCast` also lets a Guardian under those mechanics cast Liberation, which its
  AttributesEx5 (usable while stunned, fleeing or confused) already allowed; claim 399 stays proven.
- Regression: the class-file behaviours `803963 metric_delta breaks_stun` (Stun `56`, Dispel 0, so the dispel cannot
  explain a pass), `803963 metric_delta dispels_ally` (Frostbolt `116`) and `803963 dispel_count dispel_two_magic`
  (Frostbolt `116`, Shadow Word: Pain `589`, Hunter's Mark `1130`: Magic, none of mechanics 5, 12 or 17; 0 removed
  without a cast, exactly 2 per cast over three casts), proven with `803963 cast_state` in counted pair f01 (both
  runs, level 60). Fear and polymorph arms are left out: Fear `5782` and Polymorph `118` are Magic, so the dispel
  alone could pass them; the stun arm exercises the same purge path.
