# 0025. Brutal Form lets Born in Blood heal critically

- Status: accepted
- Date: 2026-12-08
- Mentor decision M-12-1, fix note F-bb-22 (no owner question)

## Context

Brutal Form `705235`: "Increases the tick rate of Born in Blood by `$s2`%, allows its healing to scale with your
Agility, and it can now critically heal you." Effect[0] aura 286 `SPELL_AURA_ABILITY_PERIODIC_CRIT`, class mask word 2
65536, matches Born in Blood `560521` (family 18, SpellFamilyFlags[2] 65536, Effect[0] aura 8 `PERIODIC_HEAL`).
`560521` is DmgClass 1 (magic) of the physical school. `AuraEffect::CalcPeriodicCritChance` finds the aura 286 effect
and asks `Unit::SpellDoneCritChance` with `BASE_ATTACK`, which gives 0 for a magic-class spell of the physical school:
no rating could make the heal crit, and the author's readings were 0 critical heals of 5 with a forced crit rating.

The tooltip names no stat. Live logs show 0 critical of 102,732 Born in Blood ticks from 145 players, but no recorded
player ticks faster than 1000 ms, so none shows Brutal Form: the logs are silent on the talent, not against it.

## Options

- A: in Barbarian class code, give the tick the caster's melee critical strike chance (`PLAYER_CRIT_PERCENTAGE`, the
  `BASE_ATTACK` field the engine picks for aura 286 on a non-ranged spell) when the caster holds `705235` Effect[0].
- B: change `560521`'s DmgClass or school: every other reader of the spell would change too.
- C: branch in `Unit::SpellDoneCritChance` or `CalcPeriodicCritChance`: a shared engine file for one talent.

## Decision

A. `aura_ascension_barbarian_lifecycle::Apply` (AfterEffectApply, real or reapply): for `560521` Effect[0]
`PERIODIC_HEAL` whose caster is a player holding `705235` Effect[0], the chance is the caster's
`PLAYER_CRIT_PERCENTAGE`, with `SPELLMOD_CRITICAL_CHANCE` applied and, when above 0, the target's
`SpellTakenCritChance`, as the Primalist Earthshaker and Templar Blade of Faith scripts do. Without `705235` nothing
changes (the engine value stays 0). A refresh recomputes the engine chance in `RefreshTimers` before the reapply that
runs this hook, so the chance holds through refreshes. Learning `705235` while Born in Blood is already ticking takes
effect at its next apply or refresh.

## Consequences

- Scenario `barbarian-brutal-form-born-in-blood-crit`: melee crit chance 7147.6% from the fixture rating; without the
  talent the tick's chance is 0 and 0 of 4 heals are critical; with it the chance equals the melee field and 5 of 5
  heals are critical; a second cast that refreshes the aura keeps the chance and adds no non-critical heal.
- `classes/barbarian.json`: `705235` `crit_heal` (row 168, third part; `force_crit` melee, 0 before, 5 after).
- The stat is the mentor's reading: reversible in one line if a ruling names another.
