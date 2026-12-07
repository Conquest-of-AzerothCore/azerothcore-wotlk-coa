# 0039. Pyromancer an Ember generated at the cap still counts as generated

- Status: accepted
- Date: 2026-12-07
- Mentor decision: M-2-4 (lane F39)

## Context

Three talents act on "generating an Ember": Lifebinder's Fire 704862 ("Generating an Ember now increases your
healing done ..."), Fire and Brimstone 704849 ("Generating an Ember now increases the damage and healing of Ember
spenders ...") and Superheated 681196 ("Consuming or generating an Ember now has a `$h`% chance ..."). The class
casts their buffs from `Generated()`, which `Resource()` called only when the Ember stack count rose
(`after > before`). At 5 Embers (the cap of 807533) a generation leaves the count at 5, so none of the three fired.

Live logs (mentor M-2-4, own parse of the 76 logs holding these auras): 430 Lifebinder's Fire gains came without an
Ember gain, 380 of them while the player held 5 Embers; 115 Fire and Brimstone gains came without one, 106 of them
at 5 Embers. A generation at the cap logs no Ember event and still gives the buff.

## Options

- Call `Generated()` for the Embers a positive change asks for, whatever the stack does.
- Keep counting stack rises: contradicts the three texts and the live logs.

## Decision

In `Resource()`, a positive Ember change calls `Generated()` with the Embers asked for (`delta`, at most 5 by
`Generated()`'s own loop); `Spent()` still follows the stack fall, unchanged.

Heat roll-over: Heat still wraps at 100 (`total % 100`) and asks for `total / 100` Embers (at most 5). At 5 Embers
that request now calls `Generated()`, so a Heat roll-over at the cap gives the generation buffs while the Ember
count stays 5 and the extra Ember is still lost.

Superheated 681196 is rolled in the same loop (`$h` = 10%): it follows the same call; no regression asserts a 10%
roll.

Regression: `scenarios/pyromancer-ember-generation-at-cap.json`: one real Lava Shard 503237 ("Generates 1 Ember")
per arm on creature 36. Without either talent at 5 Embers: Embers 5, neither buff. With Lifebinder's Fire at 5
Embers: 680367 0 -> 1, 707480 0, Embers 5. With both talents at 5 Embers: 680367 0 -> 1, 707480 0 -> 1, Embers 5.
With both at 4 Embers: Embers 5 and one stack of each (unchanged behaviour). The stored regressions of ADR 0014
(`pyromancer-lifebinders-fire-ember-only.json`) and ADR 0016 (`pyromancer-alexstraszas-gift-all-ember-spenders.json`)
keep every assertion.

## Consequences

- A Pyromancer who sits at 5 Embers keeps the generation buffs up while generating, as on live.
- The Ember spell's own script path (`spell_ascension_pyromancer_resource::After`, a direct cast of 807533) still
  counts the stack rise; this lane does not change it (the generators measured here go through `Resource()`).
- No engine file, no SQL and no other class.
