# 0006. Pyromancer percent cooldown cuts take a share of the full cooldown

- Status: accepted
- Date: 2026-12-07
- Owner ruling: O-h, card Q-py-1, answer B (mentor recommendation M-1b-1)

## Context

Four Pyromancer texts cut cooldowns by a percentage without saying of what (Spell.dbc,
`/srv/coa/server-data/dbc`, sha 4e4ed9ba):

- Echo of Nozdormu 802174: "reducing all spell and ability cooldowns by `$802804s1`%" (802804 BasePoints 4, 5%).
- Black Magic 520381: "Generating Heat now reduces the cooldown of Draconic Invocation and Essence of Malygos by
  `$520824s1`%. Can only occur once per sec." (520824 BasePoints 2, 3%).
- Rapid Incineration 504394: "Consuming Embers now reduces the cooldown of Lava Shard and Pillar of Flame by
  `$572807s1`%." (572807 BasePoints 9, 10%).
- Expediting Power 704814: "Your Echo of Nozdormu now reduces the cooldown of Aspect's Blessing by an additional
  `$s1`%." (BasePoints 4, +5%).

The server took each percentage of the time left (`Player::GetSpellCooldownDelay`): `ReducePercent`
(`AscensionPyromancer.cpp`, Black Magic and Rapid Incineration) and the Echo of Nozdormu loop in
`pyromancer_spells::OnSpellCast` (`AscensionPyromancerAbilities.cpp`, Echo and Expediting Power). Live logs (R-1,
mentor M-1b-1): 31 gaps of Draconic Invocation 802119 under its 180 s cooldown, 3 players, 7 logs. The remaining-time
reading is contradicted on two players under every variant tried; the full-cooldown reading fits 31 of 31 in the ideal
case and 30 of 31 with the logged Heat gains. The owner chose the full cooldown.

## Options

- Keep the remaining time: rejected by the owner.
- Take the percentage of the spell's DBC `RecoveryTime`: ignores the player's cooldown modifiers (Flames of Fate
  707325 doubles Aspect's Blessing to 120 s) and category cooldowns.
- Take the percentage of the cooldown the cast started with: the engine stores it as `SpellCooldown::maxduration`
  when the cooldown starts (`Player::_AddSpellCooldown`), modifiers included, and `ModifySpellCooldown` leaves it
  unchanged.

## Decision

The third option. A new class helper `ReduceShareOfFullCooldown(player, spell, percent)` (`AscensionPyromancer.cpp`)
removes `percent` of the running cooldown's `maxduration` through `Player::ModifySpellCooldown`; a spell without a
cooldown entry is left alone, as before. `ReducePercent` (Black Magic, Rapid Incineration) and the Echo of Nozdormu
loop (Echo, Expediting Power) call it. Every Pyromancer caller of a percent cut uses it; the flat `Reduce` and the
other classes' own `ReducePercent` are untouched. The once-per-second gate of Black Magic and the skip of triggered
casts (Aspect of Time echoes, #13859) are unchanged.

Limit: a cooldown restored at login is stored with the time left at logout as its `maxduration`, so after a relog a
cut takes the share of that time until the spell is cast again.

Regression: `scenarios/pyromancer-percent-cooldown-cuts-full-cooldown.json`, level 60 (Echo cast as rank 567590 through
talent 520937). Four Pyromancers start Draconic Invocation (180 s) together; a control never cuts it. Echo right after
the start and Echo at about half time each remove 9000 ms; one Black Magic cut at the start and two at half time remove
3 x 5400 ms. The old reading gives about 4500 ms and 10600 ms at half time. The contracts of
`pyromancer-fix-1390-expediting-power.json`, `pyromancer-echo-of-nozdormu-single-cut.json` and
`pyromancer-5555-echo-of-nozdormu-cooldown.json` now describe the full cooldown; their bounds hold under both readings.

## Consequences

- Every Draconic cooldown comes back faster than before, closer to the live logs.
- Claims 52, 77, 78, 95 and 178 leave status 5 and are judged against the full cooldown.
- The four texts stay as they are; "of the full cooldown" is not added.
- Only Pyromancer class files change; no engine file and no other class.
