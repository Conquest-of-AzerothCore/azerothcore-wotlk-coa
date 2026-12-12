# 0037. Slipstream's second activation through a temporary spell replacement

- Status: accepted
- Date: 2026-12-08
- Mentor ruling: M-3-7 (row 214 confirmed defect, item F36, lane LG)
- Issue: #12006 ("Cannot use secondary spell effect": the second press answers "Spell is not ready yet")
- Claim: row 214, behaviour entries `707555 slip_relocate` and `707555 slip_again`

## Context

Slipstream `707555`: "Target an enemy and slip them into a pocket dimension for $d, banishing them and making them
immune to damage. Activate this ability again before the duration expires to choose a new location to place that
enemy within 20 yds." Server `Spell.dbc` (sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`):
stun, school immunity 127 and a dummy (MiscValue 2) on the enemy, 5000 ms (DurationIndex 28), RangeIndex 3 (20 yd),
RecoveryTime 120000.

The data holds the second stage but nothing linked it to the button:

- `707566` "Slipstream" (rank "Summoner"): summon `52119` at `TARGET_DEST_DEST`, a persistent area dummy aura of
  2 yd, RangeIndex 3 (20 yd), RecoveryTime 10000; its text says "within 30 yds".
- `707567` "Slipstream" (rank "Allower"): a 5000 ms dummy aura on the caster, "You may now pick the location to place
  your target!".
- `707565` (rank "Debuff") and the pull chain `725392` -> `707568` -> `712436` (teleport the marked enemy onto the
  summoned dummy), built like the Stormbringer's Raging Zephyr.

No class code named any of these ids. A second press of the button sent `707555` again, which its own 120 s cooldown
refused (`SPELL_FAILED_NOT_READY`, "Spell is not ready yet"): the reported symptom. `52119` has no `creature_template`
row in the world database, so the summon and pull chain cannot run without SQL. The live combat logs hold no event of
`707555`, `707565`-`707568`, `712436` or `725392` (0 in 279 logs; Wand of Time `520707` as positive control in 11).

Other CoA "use again" spells (Hemal Excision `803681` -> `803733`, Outmaneuver `557325` -> `557328`) teach the second
spell for a window and put it in the first one's place with `Player::SetTemporarySpellReplacement`, which sends
`SMSG_SUPERCEDED_SPELL` so the client's buttons cast the second spell, and redirects a cast of the first id to it.

## Options

- A: window aura `707567`, `707566` taught for the window and put in Slipstream's place; `707566` places the banished
  enemy at its ground point from class code. Chosen.
- B: summon `52119` and run the pull chain. Not chosen: needs a `creature_template` row (SQL, outside the lane).
- C: delay Slipstream's cooldown until the window ends and redirect its second cast. Not chosen: `707555` targets a
  unit, not a ground point, and nothing says when live started the cooldown.

## Decision

In `AscensionChronomancerMovement.cpp`:

- When a Chronomancer's `707555` aura lands on another unit, the caster gets `707567` holding that unit's GUID, learns
  `707566` temporarily when it does not know it, and `707566` replaces `707555` on the bars.
- `707566` is refused (`SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW`) unless the caster's window names a living unit in the
  same phase that still carries the caster's `707555`. The engine keeps its own range check: a point beyond 20 yd is
  refused out of range.
- A successful `707566` moves that unit to the ground point and closes the window. The banish keeps running.
- `707566` is also refused for a unit on a transport, a passenger of a vehicle, in flight or being teleported
  (`CanRecordPosition`) or immune to forced movement (`Unit::IsImmuneToForcedMovement`); scenario
  `chronomancer-slipstream-forced-movement-immune` (Lava Annihilator `11665`). Stock `Spell::EffectTeleportUnits` does
  not refuse a target that carries a vehicle kit: it moves the vehicle through `Vehicle::TeleportVehicle`. Slipstream
  has no such branch: it calls plain `NearTeleportTo` on the target, which keeps its seat
  (`AscensionChronomancerMovement.cpp` `SlipstreamTarget` and the teleport call). No defect is proven: whether a
  passenger of a mounted two-seat target misbehaves is untested.
- The window closes when the banish ends; closing it gives the button back and removes the temporary `707566`.
- The spell contract drops `707566` effect 0 (the summon of the missing `52119`); effect 1 stays.

Slipstream's cooldown still starts on the first cast, as the DBC gives it.

No live event exists for these four choices (0 in 279 logs); each has its basis in the DBC:

- The banish continues after the placement: nothing in the chain removes `707555` (`712436` Effect[2] removes the
  marker `707565`).
- One placement per banish: `707566` RecoveryTime 10000 against a 5000 ms banish.
- The window ends with the banish: `707567` has the same DurationIndex 28, and the text says "before the duration
  expires".
- The cooldown starts at the first cast: `707555` RecoveryTime 120000 with Attributes 0 (no cooldown-on-event bit).

## Consequences

- The second press reaches the server as `707566` with a ground point (or as `707555`, redirected), inside the
  20 yd range; the "within 30 yds" text of `707566` stays a text-only divergence.
- One placement per banish. A dispel or death that ends the banish also ends the window.
- Regressions: class entries `707555 slip_relocate` (`707566` cast at the caster's place) and `707555 slip_again`
  (Slipstream pressed again with its cooldown running), and the scenario
  `chronomancer-slipstream-second-activation-12006` (button swap packets, out-of-range refusal at 26 yd, placement
  at 18 yd, the button given back, refusal without a banish).
- What the client draws after `SMSG_SUPERCEDED_SPELL` was not observed in a client.
- If `52119` and its pull chain are added later, the contract on effect 0 and the class placement are replaced
  together.
