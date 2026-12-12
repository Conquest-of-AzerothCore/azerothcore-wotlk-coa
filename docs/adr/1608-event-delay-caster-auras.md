# ADR 1608 — Event-delay scenario: caster auras before each cast

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker pair recovery, lane T9 (claim 43); shared tool change under O-12
- **Extends:** the `event_delay` behaviour kind (ADR 0144), the `caster_auras` option of the aura-presence,
  cast-applies-aura, immunity and source-stack kinds

## Context

- Hyperblast Barrage 500249 "applying a lesser Sticky Bomb ... that deals ... Fire damage after $504667t2 sec."
  (claim 43) is read by an `event_delay` entry: the barrage applies the lesser Sticky Bomb 504667 and its first
  periodic tick casts the explosion 801009, 3000 ms later.
- In the Tinker class-end pair, one of the two runs read no explosion after one of the two casts. The pair recovery
  reproduced it: the level 60 dummy resists the binary debuff 504667 about 12% of the time without the spell
  penetration aura 823764 (12 of 100 trials without an explosion; 60 of 60 with 823764). A resisted 504667 applies no
  aura, so no 801009 is cast.
- The other damage reads of the class carry 823764 (standing rule, Starcaller C-36), but `EventDelaySpec` has no aura
  field and `event_delay_scenario` emits no `set_aura`, so the entry cannot carry it.

## Options

1. An optional `caster_auras` list on the `event_delay` entry, set on the caster before every cast, as the five
   other kinds that take the same key.
2. More trials, judged on the trials that landed: hides a missing delayed cast, which is the failure the kind must
   report.
3. A different dummy: the resist comes from the level-based monster resistance of any hostile creature.

## Decision

Option 1: `caster_auras` `[<spell id>, ...]` (default empty). Each trial sets each aura on the caster (one stack) after
the cooldown reset, power and required auras and before the cast. When the list is not empty the contract names it
and the expectation model carries `caster_auras`; the judge is unchanged, so a cast without a stamped hit still
alerts. Tinker: 500249 `bomb_delay` carries `[823764]`.

## Consequences

- Entries without the key generate unchanged (byte-identical scenarios); no finished class uses it.
- The scenario bytes of the 500249 `bomb_delay` entry change (one added `set_aura` step per trial).
- Seeded tests in `test_behaviours.py` (`EventDelayScenarioTests`): one `set_aura` per trial before its cast, only
  those steps added against the entry without the key, and a resisted trial (no new hit) still alerts with the auras.
