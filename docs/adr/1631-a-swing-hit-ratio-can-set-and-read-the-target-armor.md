# ADR 1631 — A swing hit ratio can set and read the target armor

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Runemaster mentor rulings M-17-1c and M-17-3c (lane T item T-D2); shared tool change under O-12
- **Extends:** ADR 0695 (`target_aura_amounts`)

## Context

- Claim 216, 706520: aura 280 (armor penetration percent), EquippedItemClass -1, counted for white swings by the
  player branch of `Unit::CalcArmorReducedDamage`. The swing read measured +0.043% / +0.022%, which fits an
  effective dummy armor far below its `armor` read of 528 (mentor hypothesis, not measured).
- `CalcArmorReducedDamage` replaces the creature's armor base by the viewer's version when a level view is installed
  (`LocalLevelScaling::ViewArmorFor`, mod-destiny-weaver), keeping flat total modifiers. The `armor` metric reads
  `GetArmor()`, not that view.
- `hit_ratio` `target_aura_amounts` (ADR 0695) set an armor aura on the cast target, but swings refused them.

## Considered options

1. A harness metric for the viewer's armor: harness C++, needs a mentor note first.
2. Accept `target_aura_amounts` on swings, and add an opt-in `armor_probe_spell` that reads the existing
  `armor_reduced_damage` metric (damage per 1000 after armor, from the caster at the target) at the end of each arm.
  Chosen.

## Decision

- A swing `hit_ratio` arm takes `target_aura_amounts`: before every swing of that arm the caster sets each aura on
  the dummy with its effect amount; after the arm it removes them. Refused with `versus`.
- `armor_probe_spell` (a physical spell id, SchoolMask 1) adds `<label> <arm> target armor armor_reduced_damage`
  (caster, `armor_reduced_damage` of that spell at the target) after the `armor` read of each arm, while the arm's
  auras are still held; the model lists them as `target_armor_probe_reads`. Refused without a `target_aura_amounts`
  fixture. It is a diagnostic: the expectation is written from the formula at the read armor.

## Consequences

- Claim 216 can use Lesser Armor 673 at about 5500 in both arms, 706520 in the treatment only (M-17-1c).
- Without the keys the swing and cast steps are unchanged; finished classes byte-identical (`snapshots` check).
- Test: `test_hit_ratio_swing_target_armor.py`.

## Known limits (mentor M-18-5c, 2026-12-07)

- A harness `set_aura` keeps an aura that is still held and does not renew its duration (`CoAGameplayTest.cpp`
  `set_aura`: `AddAura` only when `GetAura` finds none; `Aura::SetStackAmount` leaves the duration). An arm fixture
  shorter than the arm therefore lapses: Fire Carving 706520 (6 s) set once lasted only the first swings of a
  four-minute arm (+0.12% against +5.26%), and `refresh: true` still left 66 of 399 treatment intervals at the
  control level (+4.39%), lot D-1 pass 3 runs z01 and z02.
- A short buff used as a swing fixture is cast for real instead: the arm `learn`s the spell and `casts` it on the
  caster before every swing interval (claim 216, runs z03 and z05). No code was changed for this limit.
