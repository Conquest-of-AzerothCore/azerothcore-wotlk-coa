# Trigger target item (`metric_delta` `trigger_target_item`, ADR 1541, provisional)

`trigger_target_item` is the entry of an item the caster carries. Every `metric_delta` trigger `cast` of the entry
targets that item (the harness player `cast` step's `target_item`, `Player::GetItemByEntry`) instead of a unit, and
the step loses its `target`. The entry needs the caster as its target and refuses `trigger_item` and
`attack_swings`. Absent, the scenario is unchanged.

The option adds the `item_enchantment` read ({item, slot}: the enchantment id in that slot of the item) as `state`
evidence, promised by "reinforce" or "enchant".

Named point: `trigger_cast` (the trigger cast step).

Guardian: Weighted Reinforcement 653277 at the worn shield 17190, `shield_enchant` (temporary enchantment slot 1:
0 before, 1017 after) and `ap_pct` (attack power 408 before, 448.8 after through 653409).
