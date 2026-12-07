# 0021. Honor the Ancestors heals the Honored Ancestor

- Status: accepted
- Date: 2026-12-08
- Mentor decision M-11, fix note F-bb-21 (no owner question)

## Context

Honor the Ancestors (`804729` `@ext` text of `500534`): "Your Honored Ancestor receives `$500061s2`% of your healing
taken." (30). `500061` Effect[1] (aura 354) procs on the heals the Barbarian takes; the class code casts `500534`
(Effect[0] `SPELL_EFFECT_HEAL`, `TARGET_UNIT_PET`) at the Ancestor `51265` with a base point of 30% of the
effective heal (the part that is not overhealing), and only when that part was above 0.

`500534` and Sustaining Swings' heal `524675` are bound to `spell_ascension_barbarian_conversion`, which set the heal
with `SetHitHeal` in `OnEffectLaunchTarget`. The launch phase keeps only the damage of a target
(`Spell::DoAllEffectOnLaunchTarget`) and the hit phase restarts from `m_healing = -target->damage`, so the value was
lost and neither spell healed anything (lane TL-C: `500534` heal total 0 in every run, the Ancestor stayed at 2000).

Live logs share the full heal, overhealing included: Born in Blood 37 (37 over) -> 11, Shared Blessing 14 (14 over)
-> 4, Radiant Cascade 175 (164 over) -> 52 (`2026-05-25-00.20.16 WoWCombatLog.txt`); 6818 of 6819 pairs of
`undated-1275210c-23.txt` equal floor(0.3 x full amount). The text does not choose between the two bases.

## Options

- A: keep `PreventHitDefaultEffect` at launch and set the heal in an `OnEffectHitTarget` handler of the same script
  (precedent: `spell_ascension_sun_cleric_lights_of_absolution`).
- B: drop the script binding of the two heal spells: their DBC base points do not carry the computed amount.
- C: change nothing.

## Decision

(a) Option A. The launch handler prevents the default effect and sets the damage only for a non-heal effect; a
second handler on `OnEffectHitTarget` (`EFFECT_0`, `SPELL_EFFECT_ANY`, so the damage spells bound to the script raise
no load error) sets the heal of a `SPELL_EFFECT_HEAL` effect with the same value as before.

(b) The share follows live: the `500061` check asks for a heal above 0 and the proc casts `500534` with 30% of
`HealInfo::GetHeal()` (the full heal) instead of `GetEffectiveHeal()`.

## Consequences

- `500534` heals the Ancestor: 76 for 256 taken by the caster at 50% health (0.2969 against 0.30, both runs), and
  the same 76 with the caster's health left untouched (no damage, no `caster_health_pct`), where the ticks taken are
  overhealing (b; the caster's health is not read).
- Sustaining Swings `524675` (cast at `case 520539` with a tenth of the melee damage) now heals the Barbarian for 10%
  of the damage, as `520539`'s text says; it healed nothing before by the same lost value.
- `classes/barbarian.json`: `500534` `ancestor_share`, `ancestor_share_pet`, `ancestor_share_overheal` and
  `ancestor_share_overheal_pet` (row 306), `520539` `heal_proc`
  (row 34, `forced_roll` with `forced_percent` 1200: `$h` 8 x 13 = 104%).
