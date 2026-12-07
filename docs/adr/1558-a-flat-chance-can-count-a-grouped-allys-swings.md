# 1558. A flat chance can count a grouped ally's swings

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

Hero's March 801774: "In addition, allies within $803524a1 yds of you have a $803524h% chance to trigger a Sound of
War on any damage dealt." The cast applies 803524 to the caster (`AscensionGuardianCompletion.cpp:167-168`), a
`SPELL_EFFECT_APPLY_AREA_AURA_RAID` of 10 yd with ProcChance 5 that leaves with 801774
(`AscensionGuardianCompletion.cpp:196`). Its handler rolls only for an owner other than the aura's caster, on that
owner's damage (`AscensionGuardianEvents.cpp:106-108`), and the ally casts Sound of War 572612 on itself. The trials
are a grouped ally's hits and the events that ally's casts. No chance kind had an ally actor: the `procs` triggers
(cast, attack, taken_hit, avoided, minion) and `flat_chance_rate` all read the caster's or its creature's counts
(Guardian lane T7, claim 331).

## Options

- A harness read of the aura's procs on any unit: a C++ change for one claim.
- A new `procs` trigger for an ally's swings: `procs` learns the aura, while 803524 comes from a cast and needs a
  group, so most of its trigger code would not apply.
- An opt-in `ally` option of `flat_chance_rate`: its cycles already cast a real trigger and its streams give the trial
  count. Chosen; the harness already has `group`, `attack` by any player and per-actor counts.

## Decision

- `flat_chance_rate` accepts `ally: {"source": text}`. Every stream adds an ally player with the caster's fixture and
  weapons, moved onto its caster's place; the placement is asserted (0.5 yd from the caster, the dummy distance from
  the own dummy) and judged `unmeasured` when off.
- A layout step `ally_attack` with `wait_ms` has every ally auto attack its own dummy for that time, then stop.
- A read may name `"actor": "ally"`; the trial can then be `melee_damage_count` with no other key. `aura` and
  `spell_charges` events stay on the caster.
- The contrast is the group: the control arm keeps the allies ungrouped, each ally joins its own caster's group
  between the arms, the control is named `ungrouped` and a held control stamps the `condition` contrast.
- Refused: talents (the group is the arm contrast), `out_of_combat_control`, `charge_slots`, `rating_bonus`,
  `also_spells`, a single stream, an ally read or `ally_attack` without the option, and the option without both.
  Crossing reads assert no ally damage of the trigger spells on another stream's dummy.
- Opt-in: without the key the steps, contract and model are unchanged. No harness change.

## Consequences

- Every finished class regenerates byte-identical.
- Guardian Hero's March 801774 `ally_sow_rate`: 8 streams, 4 parts of 32 cycles of 15500 ms (cast, swings from 1000
  to 14500 ms, the expiry at 15000 ms waited out), 6144 trials per run against the 4706 flip-proof size of 5%. The
  ungrouped control gave 0 events; the treatment rates were 0.0498 and 0.0492, ok in a counted pair. A first pair that
  swung past the expiry read 0.0460 and 0.0424, the 7 in 8 swings inside the aura (0.04375).
- Test: `FlatChanceAllyTests` in `kinds/test_flat_chance_rate.py`.
