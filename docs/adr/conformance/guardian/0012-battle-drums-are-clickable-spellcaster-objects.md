# 0012. Battle Drums are clickable spellcaster objects

- Status: accepted (owner ruling G6 C, Guardian batch 1, 2026-12-13).
- Date: 2026-12-13

## Context

Battle Drums `803683`: "Place down 3 Battle Drums around you for $d. Allies within $570759a1 yards of the drums have
their critical strike chance, haste, damage, and healing done increased by $570759s1%". #8978 reports that live allies
click a drum to get the buff.

The local reconstruction (`docs/coa/guardian-completion.md`, 2026-09-08) made the drums a generic object (type 5)
whose script made the Guardian cast `570759` every 250 ms on every friendly player-controlled unit within 12 yd,
refreshing it below 15 s left. `570759` was forced to `TARGET_UNIT_TARGET_ALLY` for that loop.

Live evidence:

- Client gameobject cache (AscensionDB WDB captures of 2026-09-04, CoA and free-pick realms; Exiles DB export row
  `9000117,22,...,1032401,...,Battle Drum`): entry `9000117` is type 22 (spellcaster) with `Data0` 570759, `Data1` 25
  (charges), `Data2` 1 (party only), `Data3` 0 (not usable mounted), `Data4` 0.
- Combat logs (`coa-history`, 14 placements in 4 logs): every `570759` cast is a `SPELL_CAST_SUCCESS` by the player
  who then holds the aura, with no target; four placements with a full 60 s window produced no `570759` at all, and
  the Guardian's own buff came 14.7 to 35.4 s after placement. Players who never cast `803683` cast `570759`
  themselves. One player cast it three times in one placement. All observed users were in the recorder's party.
  The two failures read "Not yet recovered" and "You are in shapeshift form".

Spell.dbc: `570759` targets `TARGET_UNIT_CASTER` on all three effects, ProcCharges 5, DurationIndex 9 (30000 ms),
`SPELL_ATTR0_NOT_SHAPESHIFTED`, global cooldown category 133 (1500 ms). `803683` lasts 60000 ms.

## Options

- A: keep the proximity buff (tooltip wording).
- B: proximity buff once per ally and placement.
- C: clickable drums, as live.

## Decision

Option C. A pending world update turns `9000117` into the stock type 22 spellcaster with the live cache values
(570759, 25 charges, party only). The engine's `GameObject::Use` then makes the clicker cast `570759` on themselves,
spends one charge per successful cast, refuses a player outside the owner's group, and despawns the drum after 25
uses. The proximity loop is removed from `go_ascension_guardian_drum`, which keeps only its owner and lifetime checks;
the `TARGET_UNIT_TARGET_ALLY` override of `570759` is removed so the DBC caster target applies.

Values from live: the object type, spell, 25 charges, party-only use and not usable mounted (cache record); the
clicker as caster and recipient and repeat clicks by one player (combat logs). Values from Spell.dbc: three drums for
60 s, buff values, 5 charges, 30 s, shapeshift refusal and the global cooldown.

Reconstructions (no live source found):

- The 5.5 yd click distance (engine `INTERACTION_DISTANCE` for type 22); the tooltip's 12 yd is not a gate.
- A raid member outside the Guardian's party may click (engine `Group::IsMember`); live showed only party members.
- Clicking again while the buff is active refreshes it and spends a charge (never seen live: no aura refresh event).
- The drums disappear when the Guardian dies, leaves the world or changes map, and a new placement removes the
  previous one (existing local policy).

## Consequences

- Allies near the drums no longer receive the buff without clicking.
- The harness `use_gameobject` and `use_nearby_gameobject` take an optional `nearest` (the owned object nearest to the
  actor, as a placement has three drums); conformance `use_gameobject_after` passes it through and takes `first` to
  run its uses ahead of `after_trigger_casts`, and accepts an `ally_arm` ally as the user.
- Behaviours `ally_crit`, `ally_haste`, `ally_charges`, `ally_duration` and `next_five` click a drum; scenarios
  `guardian-raid-buff-attribution-and-icd` and `guardian-heros-march-multiplayer-interactions` click before their
  Battle Drums checks and assert the clicker as the aura caster.
- Regression: `guardian-battle-drums-clickable-8978`.
- A client that cached `9000117` as type 5 may need its `Cache/` folder cleared (not verified).
