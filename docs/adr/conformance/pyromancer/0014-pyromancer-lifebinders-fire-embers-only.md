# 0014. Pyromancer Lifebinder's Fire stacks only when an Ember is generated

- Status: accepted
- Date: 2026-12-07
- Mentor approval: M-2d-1 (lot W1 fix note 704862, claim 199)

## Context

Lifebinder's Fire 704862 reads "Generating an Ember now increases your healing done by `$680367s1`% for `$680367d`,
stacking `$680367u` times." The text names one source. The class already delivers it: `Generated()`
(`AscensionPyromancer.cpp`) casts 680367 once per Ember generated while the caster has 704862.

The server DBC row (`/srv/coa/server-data/dbc`, Spell.dbc sha 4e4ed9ba) still holds `ProcFlags` 4 (melee auto attack
done), `ProcChance` 100 and effect 0 aura 42 (proc trigger spell) -> 680367, and `spell_proc` has no row for it.
704862 was in neither `PyromancerEvents` nor `PyromancerDrivers`, so the contract loop that neutralises such DBC procs
skipped it and the stock proc stayed live beside the class rule. Lot W1 measured 4 stacks after 4 staff swings with
the talent, 0 without it.

Live (mentor's parse of the raw logs): of 32 melee swings by casters with the talent, none is followed or preceded by
a 680367 gain within 4.3 s, although the 6 landed swings near a gain would each have logged one at a 100% proc.

## Options

- A `spell_proc` row with an Ember-only filter: SQL, and the class code already owns the Ember rule.
- Remove the class cast and keep the DBC proc: contradicts the text and live.
- Add 704862 to `PyromancerDrivers`: the class's existing mechanism for 45 drivers whose effect class code delivers.

## Decision

The third option. `ApplyContracts` now turns effect 0 of 704862 into a dummy and zeroes its `ProcFlags`; the aura
itself stays, so `HasAura(704862)` and the Ember rule are unchanged.

Regression: `scenarios/pyromancer-lifebinders-fire-ember-only.json`, level 60, War Staff, creature 36, Heat, Ember,
Flamecasting and 680367 cleared before each arm. With the talent at least 4 landed swings leave 0 stacks and generate
no Ember; then one Ember (helper 572806) gives exactly 1 stack and a second exactly 2. Without the talent swings and
an Ember give 0.

## Consequences

- Claim 199 is judged on Ember generation only; staff swings no longer stack the buff.
- No text change; no engine file, no shared CoA file and no other class.
