# 1541. A metric delta trigger can be cast at an item

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

The Guardian Reinforcements (Spiked 653131, Weighted 653277, Poised 653278, Jagged 653279, Magic 653280) are
`SPELL_EFFECT_ENCHANT_ITEM_TEMPORARY` spells with `Targets` 16 (an item): the caster casts them at the worn shield.
A `metric_delta` trigger is always a `cast` at a unit, so lot S2 could not cast them (`trigger_item` uses an item,
it does not target one), and no item casts them. The harness player `cast` step already accepts `target_item`
(`CoAGameplayTest.cpp`, `targets.SetItemTarget`), and the harness already reads `item_enchantment` {item, slot}.

## Options

- A new kind for item enchants: duplicates the `metric_delta` phases for one change of target.
- A `metric_delta` option `trigger_target_item` (an item entry) that rewrites the trigger `cast` step to
  `target_item`, with `item_enchantment` added to the evidence rows as `state`. Chosen: no harness change.

## Decision

- `trigger_target_item` is a positive item entry. Every trigger `cast` of the entry carries `target_item` and no
  `target`; the contract names the item. It needs the caster as the target and refuses `trigger_item` and
  `attack_swings`.
- The option adds `item_enchantment` to `METRIC_EVIDENCE` as `state`, promised by "reinforc..." or "enchant...".

## Consequences

- Without the key every generated scenario is byte-identical; no existing behaviour reads `item_enchantment`.
- Guardian 653277 at the Ornate Buckler 17190: `shield_enchant` (slot 1: 0 -> 1017) and `ap_pct` (attack power
  408 -> 448.8 through 653409) are ok in a counted pair; the mutant expecting 1016 alerts in both runs.
- The "Lasts 1 hr." clauses stay unproven: the enchantment's remaining time has no harness read
  (`Item::GetEnchantmentDuration`), and adding one is a harness C++ change (G-39 note in the lane plan).
