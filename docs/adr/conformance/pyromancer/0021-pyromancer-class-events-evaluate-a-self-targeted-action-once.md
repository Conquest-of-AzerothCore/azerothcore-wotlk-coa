# 0021. Pyromancer class events evaluate a self-targeted action once

- Status: accepted
- Date: 2026-12-07
- Mentor record: M-2f-3 (lot W3 fix note 806736, claim 367)

## Context

Inferno 806736 reads "Direct healing critical strikes have a `$h`% chance to create an Inferno around the target.
Can only occur once every 5 sec." (ProcChance 50). Lot W3 measured 49 Infernos from 64 critical Ember Touch
self-heals (77%), twice.

The class event rows carry ProcFlags 1048575, done and taken flags together. For a heal or a hit,
`Unit::TriggerAurasProcOnEvent` collects the actor's auras with the done flags and the action target's auras with the
taken flags. When the Pyromancer acts on themselves both are the same unit, so `aura_ascension_pyromancer_event`
checked the same event twice, and `outgoing` was true both times. `Chance` sets the 5 s gate only on success: two 50%
rolls give 1 - 0.5 x 0.5 = 75%.

By code reading only, nothing measured, the same double evaluation reached the other events of the script on a
self-heal: Burning Passion 504733 (10 Heat given twice), Soothing Flames 704855 (two accumulations), Searing Speed
704800 (a periodic self-heal rolled twice), Ashen Priest 707432 and Shielded by Flames 704275 (the same buff or shield
cast twice). Heals by the Phoenix on its owner were evaluated once (actor and target differ), and the incoming branch
(504380 family, 680387, 706239) never handled a self-targeted action.

The `Unit::ProcSkillsAndAuras` call sites were read once: direct heals and damage (`Spell.cpp`) and periodic ticks
(`SpellAuraEffects.cpp`) pass done and taken flags together. Two calls pass taken flags only: the reflect path
(actor and target differ) and the healing dummy of `npcs_special.cpp`, which reports a melee hit on itself. No
self-targeted action of a player passes taken flags without done flags, so ignoring the taken side never loses a
Pyromancer's event; the dummy's self-hit no longer reaches a Pyromancer aura it carries.

## Options

- In `Check`, ignore the taken side of an action whose actor is its own action target.
- Guard 806736 alone. The other events of the script would keep the double evaluation.
- Change the `spell_proc` rows to done flags only. That needs SQL and would break the incoming events that need taken
  flags from other units.

## Decision

`Check` returns false when the actor is the action target and the event carries taken flags
(`TAKEN_HIT_PROC_FLAG_MASK`). The done side keeps its evaluation; no `spell_proc` row changes and the incoming branch
keeps its conditions.

Regression: `scenarios/pyromancer-inferno-self-heal-single-roll.json`, level 60, forced crits: a critical Ember Touch
on the damaged caster gives 0 Heat without Burning Passion and exactly 10 with it (20 under the double evaluation).
The Inferno rate arm of the mentor's brief (200 forced-crit self-heals, 5.3 s apart to pass the 5 s gate) needs about
1060 s of game time, beyond the 600 s limit of a schema 1 catalog scenario, so the rate stays with the conformance
entry of claim 367 (`rate-367.sh`, expected 50%).

## Consequences

- Each class event runs once on a self-heal or a self-hit; lot W3b replays the stored entries of 504733, 704855,
  704800, 707432, 704275 and 300932 and records one self-heal arm each for Burning Passion, Soothing Flames and
  Searing Speed. An entry that flips was resting on the double evaluation.
- The event scripts of nine other classes define `outgoing` from the actor alone (M-2f-6 item 8); whether they count
  a self-targeted action twice depends on their proc flags. Not a Pyromancer item and not changed here.
- No engine file and no other class.
