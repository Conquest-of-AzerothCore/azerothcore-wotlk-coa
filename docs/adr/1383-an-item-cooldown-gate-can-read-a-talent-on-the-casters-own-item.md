# 1383. An item cooldown gate can read a talent on the caster's own item

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 0492](0492-an-ally-item-use-gates-an-item-cooldown.md) (item cooldown gate)

## Context

Ranger To The Skies! 301365 (claim 17): "Reduces the cooldown of Bushcraft Glider by $/1000;s1 sec." The glider is
item 835211 (spell 803648, `item_template` category 5004 with a 60000 ms category cooldown, one charge consumed per
use). `Player::AddSpellAndCategoryCooldowns` applies `SPELLMOD_COOLDOWN` to an item's category cooldown
(`Player.cpp:11874-11879`), and 301365's Effect[0] is that modifier, -30000 on the glider's family flag
(`AscensionRangerToTheSkies.cpp` loads it as a flat modifier). `item_cooldown_gate` (ADR 0492) let a grouped ally use
an item and judged the cooldown with no talent; a `metric_delta` of `cooldown_ms` is a readback (data). The claim needs
the caster to use the item twice around the shortened cooldown, with and without the talent (ranger s4a).

## Decision

- `user: "caster"` with `talent` and `base_cooldown_ms`: the caster holds and uses the item. Control before the real
  learn of `talent`: accepted, then refused `cooldown_ms + margin_ms` later. `base_cooldown_ms + margin_ms` after the
  first use the talent is learned; then accepted, refused at `cooldown_ms - margin_ms`, accepted at
  `cooldown_ms + margin_ms` after that use. Each use reads `cast_failure` and `spell_go_count` of the item spell,
  judged exactly (behaviour evidence, `behaviour_cast_condition`).
- Labels add the arms `control_first` and `control_reduced`; the scenario states its `timeout_ms`.
- A talent needs the caster as the user, no shared item, no combat route and a base cooldown beyond the shortened one
  plus its margin and read; a caster user needs a talent; `user` is `ally` (default) or `caster`.

## Consequences

- Ally entries generate as before (no `timeout_ms` added to them): classes 13, 14, 15, 19 (and 19 with `--stack`), 23,
  25 and 27 regenerate byte-identically (tool16).
- Tests (`kinds/test_item_cooldown_gate.py` `ItemCooldownGateTalentTests`): the caster alone uses the item twice before
  the real learn and three times after it, with the stated waits and expected values; a control use that goes through
  alerts; incomplete talent entries refused; an ally entry keeps its scenario.
- Ranger tool16 prove-03: see `flow/tool16/progress.md` (entry `flow/tool16/entries-to-the-skies.json`).
