# ADR 1622 — An item enchantment can show its remaining duration

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Runemaster mentor ruling M-6-4 (lane T item T-13); read-only harness extension reported under G-39
- **Extends:** ADR 1541 (`trigger_target_item`)

## Context

- The six Runemaster Weapon Engravings (653022 Fire, 653213 Water, 653218 Earth, 653222 Air, 653264 Ice,
  653265 Arcane; claims 134 139 143 145 149 156) say "Engrave ... onto your weapon for 1 hour".
- Their Spell.dbc rows have Effect[0] 54 SPELL_EFFECT_ENCHANT_ITEM_TEMPORARY and no duration field.
  `Spell::EffectEnchantItemTmp` gives 3600 s to every spell outside the shaman family and its listed
  exceptions; EffectBasePoints 1800 is not a duration.
- `item_enchantment` reads the enchantment id only. Guardian proved "Lasts 1 hour" by waiting an hour of accelerated
  game time (ADR 1552), which costs a two-hour scenario per spell.

## Decision

- New harness metric `item_enchantment_duration` {item, slot}: the remaining duration in milliseconds of the
  enchantment in that slot of the first carried copy of the item (0 without one).
- The item field holds the applied duration until a save. The read first calls the native
  `Player::UpdateEnchantmentDurations`, which copies the player's running enchantment timers into the item fields
  (the sync `_SaveInventory` performs), then returns `Item::GetEnchantmentDuration`. It casts nothing and changes
  no timer.
- run.py accepts the metric with `item` and `slot` (0 to 11), as for `item_enchantment`.
- The `trigger_target_item` option classes the read as `state`, promised by "hour" or "hr". The `item_enchantment`
  promise also accepts "engrave".

## Consequences

- Claims 134 139 143 145 149 156 are judged by three `metric_delta` entries per spell, cast at the worn Riftblade
  2529: the enchantment id (0 before, 1000 / 1001 / 1002 / 999 / 1004 / 1006 after), the equip aura of the
  SpellItemEnchantment row (653211 / 653214 / 653219 / 653223 / 653266 / 653267, 0 before, 1 after) and the
  remaining duration 1 s after the instant cast (expected 3599000 +- 1000 ms). Prove p13 read 3598994 ms in each of
  the six spells, in both runs.
- Entries that do not name the metric generate and judge unchanged. The finished classes regenerate
  byte-identical (`snapshots.py check`).
- Tests: `metric_delta_options/test_trigger_target_item.py` (the evidence row and its promise, the read with its item
  and slot, the refusal without a slot).
