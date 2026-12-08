# 0045. Pyromancer Draconic Invocation's Embers are not generated Embers

- Status: accepted
- Date: 2026-12-08
- Owner ruling: Q-py-11 answer A (O-n); mentor decision M-2i-3 (lane F45, external review finding I1)
- Extends: ADR 0039

## Context

Draconic Invocation 802119 reads "Invoke all of the Dragon Aspects, instantly generating 5 Embers." In Spell.dbc
(`/srv/coa/server-data/dbc`, sha 4e4ed9ba) its three effects are `SPELL_EFFECT_TRIGGER_SPELL` of Ember 807533, and
the resource rule row `{24, 802119, 802119, 807533, 2}` adds two Embers when the cast ends. Fire and Brimstone 704849
("Generating an Ember now increases ..."), Lifebinder's Fire 704862 (same words) and Superheated 681196 ("Consuming
or generating an Ember ...") hang on the class's `Generated()` call, which ADR 0039 made count generations rather
than stack rises. Read in the code: the triggered casts counted their stack rises and the row counted its two Embers,
so a cast gave the buffs 5 times at 0 Embers, 3 at 4 and 2 at 5.

Live (mentor's own parse, 92 casts of 802119 in 24 logs): Fire and Brimstone 707480 shows no event after the cast in
49 of 52 casts with the talent active, Lifebinder's Fire 680367 none in 8 of 9; single Ember gains of the same players
give one event within 0.02 s in 845 of 847 and 981 of 983. Live gives no generation buff for Draconic Invocation, at
any Ember count. The owner chose live over the text (Q-py-11 A).

## Options

- A: Draconic Invocation's Embers do not call `Generated()` (its triggered casts and its row).
- B: each of the five Embers counts, the cap included.
- C: no change.

## Decision

Option A, in the class files. `pyromancer_spells::OnSpellBeforeEffects` sets the player's `invoking` marker for
802119; `pyromancer_spells::OnSpellCast` clears it. While it is set, `Resource()` (the row's path) and the Ember
spell script's `After()` (the triggered casts' path) refresh the Ember display but do not call `Generated()`. The
row is applied by the shared resource service's `OnSpellCast`, which is registered before the class script, so the
row falls inside the marker's window. The Embers themselves are unchanged (the cast still ends at 5).

Regression: `scenarios/pyromancer-draconic-invocation-embers-not-generated.json`, level 60 with 704849 and 704862
learned: one Draconic Invocation at 0, 4 and 5 Embers leaves Embers 5, 707480 at 0 and 680367 at 0. Control on the
same character after the three casts: one Lava Shard 503237 at 3 Embers gives Embers 4 and one stack of each buff,
so the marker does not outlive the cast.

## Consequences

- ADR 0039 holds for every other Ember gain, the cap included.
- Superheated 681196 no longer rolls on Draconic Invocation's Embers (same call; not asserted, a $h% roll).
- Class entry 203 (Fire and Brimstone `stack_cap`) used Draconic Invocation as its trigger; it needs single
  generators instead (follow-up lot).
- No engine file, no SQL and no other class.
