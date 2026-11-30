# 0009. Owner ruling OD-13: Heavy Handed raises total armor

- Status: accepted (owner ruling OD-13 A, 2026-11-29; provisional number, numbered at merge)
- Date: 2026-11-29

## Context

Heavy Handed 706344, "Hand of the Earthmother now increases the Armor of yourself and your target by $706345s1%":
706345 effects 0 and 1 are `SPELL_AURA_MOD_BASE_RESISTANCE_PCT` (142), MiscValue 1, 9 + 1 = 10, which raise base
(item) armor only. Alerts `706344 armor_self` and `armor_target` read a factor of 1.00769 against [1.092, 1.108].

## Options

- Total armor through `SPELL_AURA_MOD_RESISTANCE_PCT` (101). Chosen by the owner.
- Keep the base-armor aura and change the text. Rejected by the owner.

## Decision

`primalist_heavy_handed`: 706345 effect 0 `ApplyAuraName = SPELL_AURA_MOD_RESISTANCE_PCT`, MiscValue 1 unchanged
(effect 1 was already removed there).

## Consequences

Both the Primalist and the ally gain 10% of their total armor.
