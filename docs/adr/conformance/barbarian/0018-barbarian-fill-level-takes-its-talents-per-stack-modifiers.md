# 0018. Fill Level takes its talents' per-stack modifiers

- Status: accepted
- Date: 2026-12-07
- Mentor decision M-10-3, fix note F-bb-18 (no owner question)

## Context

Liquid Courage `681060`: "Each Fill Level stack now reduces your damage taken by `$s1`%." (aura 107, SPELLMOD_EFFECT2,
-2). Ice Cold Bubbles `705161` and `707778`: "Each Fill Level stack now also increases Frost damage dealt by `$s1`%."
(aura 107, SPELLMOD_EFFECT3, +2 and +4). All three select Fill Level `805813` (family word 1 268435456), whose
Effect[1] (aura 87, damage taken) and Effect[2] (aura 79, Frost damage done) have an amount of 0 per stack. Fill Level
carries `SPELL_ATTR3_IGNORE_CASTER_MODIFIERS` (AttributesEx3 0x60110000), so `SpellInfo::IsAffectedBySpellMod`
refused every modifier but duration, and the recalculation of permanent auras when a modifier is learned skipped it
too. Lot B3-2 read the amount of Effect[1] at 0 with five stacks and the talent. No live reading is possible (the logs
hold no stack or talent).

## Options

- A: clear the attribute bit of `805813` in the class contract.
- B: compute the amounts in a script from the talents.
- C: change nothing.

## Decision

A. `AscensionBarbarian::ApplyContracts` clears `SPELL_ATTR3_IGNORE_CASTER_MODIFIERS` on `805813`, guarded on its three
effects' aura names (108, 87, 79). The masks and amounts already in the DBC then apply. The only other family-18
modifier whose mask covers Fill Level is Barbaric Rage's global cooldown one (`804337`), which has nothing to act on
(DBC scan of every family-18 aura 107/108 effect).

## Consequences

- Fill Level's damage taken effect reads -2 per stack with Liquid Courage, its Frost damage effect +2 or +4 per stack
  with Ice Cold Bubbles; its cooldown effect stays -10 per stack.
- Scenario `barbarian-fill-level-takes-talent-modifiers`: 5 stacks no talent 0/0; Liquid Courage learned after the
  stacks -10; 10 stacks -20; unlearned 0; Ice Cold Bubbles 707778 +20; the cooldown effect -50 throughout.
- `classes/barbarian.json`: `681060 stacks_five` (damage taken x 0.90), `705161 frost_per_stack` (1.10) and `707778
  frost_per_stack` (1.20), rows 112, 129 and 213. The contract of `barbarian-audit-2547-ice-cold-bubbles`, which calls
  the modifier inert because of the bit, is now out of date (its assertions still hold).
