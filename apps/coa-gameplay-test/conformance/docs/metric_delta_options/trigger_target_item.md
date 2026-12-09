# Trigger target item (`metric_delta` `trigger_target_item`, ADR 1541, provisional)

`trigger_target_item` is the entry of an item the caster carries. Every `metric_delta` trigger `cast` of the entry
targets that item (the harness player `cast` step's `target_item`, `Player::GetItemByEntry`) instead of a unit, and
the step loses its `target`. The entry needs the caster as its target and refuses `trigger_item` and
`attack_swings`. Absent, the scenario is unchanged.

The option adds the `item_enchantment` read ({item, slot}: the enchantment id in that slot of the item) as `state`
evidence, promised by "reinforce", "enchant" or "engrave". It also adds `item_enchantment_duration` ({item, slot}:
the remaining milliseconds of that enchantment, ADR 1622) as `state` evidence, promised by "hour" or "hr".

Named point: `trigger_cast` (the trigger cast step).

Guardian: Weighted Reinforcement 653277 at the worn shield 17190, `shield_enchant` (temporary enchantment slot 1:
0 before, 1017 after) and `ap_pct` (attack power 408 before, 448.8 after through 653409).

Runemaster: the six Weapon Engravings (653022 653213 653218 653222 653264 653265) at the worn Riftblade 2529,
`engrave` (slot 1: 0 before, the enchant id after), `grants_engraving` (the equip aura 0 -> 1) and `engrave_duration`
(3599000 +- 1000 ms remaining 1 s after the instant cast).
