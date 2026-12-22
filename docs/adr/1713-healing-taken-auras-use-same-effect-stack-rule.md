# ADR 1713 — Healing-taken class auras use same-effect stack rule (2113011)

- **Status:** accepted (provisional number, numbered at merge)
- **Date:** 2026-12-19
- **Decided by:** owner ruling A3 (2026-12-19)
- **Supersedes:** ADR 1709 Q4 for `spell_group 2113011` (`healing_taken_pct`) only

## Context

`spell_group 2113011` groups the six always-on class auras that grant `+6%` healing received (`SPELL_AURA_MOD_HEALING_PCT`) to nearby party/raid members:

- `804705` Ring of Life (Primalist) — `Effect[1]`: personal `-10%` Magic damage taken
- `300515` Fortified Body (Templar) — `Effect[1]`: personal `+6%` max Health (`AscensionTemplarContracts.cpp:219-220`)
- `504348` Shadra's Presence (Venomancer) — `Effect[1]`: personal spell modifier
- `560547` Sun Disc (Sun Cleric) — `Effect[1]`: personal spell modifier
- `704623` Rejuvenating Shadows (Bloodmage) — `Effect[1]`: personal secondary effect
- `705811` Cybernetic Revivification (Tinker) — `Effect[1]`: personal secondary effect

Under `stack_rule = 1` (`SPELL_GROUP_STACK_RULE_EXCLUSIVE`), any aura in the group stripped the others off affected targets. In production fight `38990`, Templar `Fortified Body` (`300515`) stripped `Ring of Life` (`804705`) from all three Grovekeeper Primalists for 41%–88% of the encounter, erasing their personal `-10%` Magic damage taken mitigation.

Under `stack_rule = 3` (`SPELL_GROUP_STACK_RULE_EXCLUSIVE_SAME_EFFECT`):
- `Aura::CanStackWith` lets both auras coexist, so every class keeps its personal `Effect[1]` bonus.
- `Unit::SpellHealingBonusTaken` calls `Unit::GetMaxPositiveAuraModifier(SPELL_AURA_MOD_HEALING_PCT)` (`Unit.cpp:7403-7417`), which directly takes `std::max` across active `SPELL_AURA_MOD_HEALING_PCT` auras, so the `+6%` healing-received bonus still does not stack.

## Decision

- `data/sql/updates/pending_db_world/rev_20261219_02_coa_class_buff_healing_taken_same_effect.sql` moves `spell_group 2113011` from `stack_rule = 1` (`EXCLUSIVE`) to `stack_rule = 3` (`EXCLUSIVE_SAME_EFFECT`).
- `tools/coa_class_buffs.py` defines `EXCLUSIVE_SAME_EFFECT = 3` and `SAME_EFFECT_AURA_SIGNATURES = frozenset({frozenset({'healing_taken_pct'})})`, assigning rule 3 to `healing_taken_pct` aura categories while keeping rule 1 for all other always-on aura categories (including `2113015`).
- `tools/test_coa_class_buffs.py` asserts rule 3 assignment in `apply_plan` and checks that the migration sets `(2113011, 3, ...)` and sorts strictly last.
- `apps/coa-gameplay-test/scenarios/class-buff-group-skips-stronger-15288.json` moves its Q4 rule-1 control from `2113011` (`560547` / `704623`) to `2113015` (`680709` Vigil of the Watchers / `300888` N'zoth's Cunning), the pair sharing `2113015` with no lower `2000xxx` rule-3 group.

## Consequences

- All six classes in `2113011` retain their personal `Effect[1]` secondary bonuses when grouped together, while raid/party healing received stays `+6%` (never `+12%`).
- `class-buff-group-skips-stronger-15288` keeps verifying ADR 1709 Q4 on `2113015`, while `primalist-ring-of-life-coexists-2113011` proves coexistence of `804705` and `300515` with non-stacking `+6%` healing received.
- The other seven always-on aura categories (`2113002`, `2113003`, `2113006`, `2113007`, `2113010`, `2113012`, `2113015`) remain on rule 1 (`EXCLUSIVE`).
