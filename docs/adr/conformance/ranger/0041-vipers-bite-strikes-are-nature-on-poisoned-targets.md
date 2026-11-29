# 0041. Viper's Bite strikes are Nature damage on poisoned targets

- Status: accepted (owner Q-r29-1 `engine_hook`; mentor decision M-r46, claim 349)
- Date: 2026-11-29

## Context

Viper's Bite `803104` (server Spell.dbc, sha256 4e4ed9ba…): "If the target is poisoned, each strike deals Nature damage
instead of Physical damage." Effect[0] is aura 23 `PERIODIC_TRIGGER_SPELL`, amplitude 250, trigger spell `803105`
(Effect[0] 31 `WEAPON_PERCENT_DAMAGE`, 110%, SchoolMask 1, DmgClass 2). No code converted the strike: the school is set
in the `Spell` constructor (`m_spellSchoolMask = info->GetSchoolMask()`, wand case, `GetAscensionSchoolOverride`) before
any target exists, the member is protected and `Spell.h` has a getter only.

Measured before the change (flow author s6b, prove-01, both runs): -0.25% and -0.53% against +100.5% expected for a
poisoned dummy behind Lesser Armor `673` (5000); the positive control `92115 armor_poison_arm` read +14.44% and +14.24%,
so the dummy was Poisoned.

`803105` is not private to Viper's Bite: eight ranks of Hydra's Bite `503106` to `503113` (family 27, aura 23,
amplitude 250) trigger it too. Their tooltip says Physical and names no poison clause.

## Options

- (A) `Spell::SetSpellSchoolMask`, an inline setter beside the getter, and a `SpellScript` on `803105` that calls it in
  `BeforeCast` for strikes triggered by `803104` on a poisoned target.
- (B) Re-add the lost armor reduction in a Ranger script after the Nature conversion. Rejected: it keeps the school
  Physical for the crit roll, the log and the resistance, and duplicates engine arithmetic.
- (C) A caster `SPELLMOD_SCHOOL_OVERRIDE` carrier aura. Rejected: the override is read in the constructor, before the
  target is known, so it cannot depend on the poison.
- (D) A new `ScriptMgr` hook. Rejected: the owner asked for no shared engine change beyond an additive setter.

## Decision

Option A.

- `src/server/game/Spells/Spell.h`: one added inline member function `SetSpellSchoolMask(SpellSchoolMask)`. No data
  member, no existing line changed, no `.cpp` change.
- `spell_ascension_ranger_vipers_bite_strike` (`AscensionRangerAssault.cpp`, bound by
  `rev_20261129_02_ranger_vipers_bite_nature_strike.sql`): `Validate` accepts only `803105` (family 27, Physical,
  `WEAPON_PERCENT_DAMAGE`), `Load` only a Ranger player. `BeforeCast` acts when the triggering aura is `803104` and
  the explicit target has `AURA_STATE_ASCENSION_POISONED`. The trigger gate keeps Hydra's Bite Physical.
- `BeforeCast` runs after `InitExplicitTargets` and the triggered-by-aura setup and before `SelectSpellTargets` and the
  launch phase, so damage, armor (the Normal school bit), resistance, the crit roll in `DoAllEffectOnLaunchTarget` and
  the combat log school all see Nature. A Nature strike also loses the weapon `TOTAL_PCT` (`CalculateDamage` with
  `addTotalPct` false), which the diagnostic read shows is 1.0 for the reference character (main-hand damage 61.717 to 78.717 = weapon plus 291 / 14 x 1.6).

No shared engine risk, by five facts:
1. One non-virtual inline function; `sizeof(Spell)`, member offsets and the vtable are unchanged.
2. `grep -rn SetSpellSchoolMask src/ modules/ apps/` finds the definition and one call, in the Ranger script.
3. One `spell_script_names` row (`803105`); `Validate` refuses any other record, `Load` any non-Ranger caster, and the
   script acts only for strikes of `803104` on a poisoned target.
4. `803104`, `803105` and `803106` appear in no class file other than Ranger, in no snapshot of another class and in
   none of the shared class file spells of the class map.
5. Every translation unit that includes `Spell.h` recompiles: a build cost only.

## Consequences

- Against a poisoned target each strike is Nature: armor does not reduce it, Nature resistance does, Nature modifiers
  apply; an unpoisoned target keeps Physical strikes. The bleed rider `803106` stays Physical.
- School immunity is not converted: `IsImmunedToDamage` reads the `SpellInfo` school, which stays Physical, exactly as
  with the engine's own `GetAscensionSchoolOverride`. A poisoned target immune to Physical but not to Nature (Blessing of
  Protection type) still avoids the strike, and a Nature-immune but not Physical-immune target takes it.
- Hydra's Bite stays Physical (its tooltip says so); its obtainability was not checked.
- Regression `ranger-vipers-bite-poisoned-strikes-nature`: the strikes' damage against a poisoned and an unpoisoned
  dummy behind the same armor, with a control that leaves the dummy clean. Class file entry
  `803104 poisoned_nature` proves claim 349.

## References searched

- Spell.dbc (`coa-dbc-viewer links --id 803105`): nine triggering spells, listed above.
- Code reading: `Spell.cpp` constructor, `prepare`, `DoAllEffectOnLaunchTarget`, `Unit.cpp` armor and resistance paths.
  Combat logs and videos: not searched, the tooltip states the school.
