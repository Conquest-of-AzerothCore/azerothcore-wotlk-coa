# ADR 1598 — Resource gains per event in flat_chance_rate

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m9, lane T6 item T6-a (claims 72 and 426, amounts); shared tool change under O-12
- **Extends:** ADR 1012 (`flat_chance_rate`)

## Context

- The closing check (start-a-class step 11) needs the exact Scrap amount and number of gains of every generator
  (M-1-6). Two generators gain on a chance: Cogmaster 504525 "ranged critical strikes a $h% chance to generate 3
  Scrap" (claim 72, 706535 Effect[0] 175 ASCENSION_MODIFY_AURA_STACKS on Scrap 801816, MiscValue 3) and Combat
  Crafter 807499 "a $h% chance to grant you $707579q1 Scrap" (claim 426, 707579 MiscValue 5). Their rates are proven
  (`scrap_rate`, `807499 proc_rate`) by counting casts of the granting spell, which says nothing of the amount.
- `flat_chance_rate` read an event as a count or an aura's presence (0 or 1), not its stacks (lot L-END1 gaps.md).
- designs-m9 proposed a gain judge on the `aura_timeline` encounter timeline. It cannot see a gain: Scrap changes by
  `Aura::SetStackAmount` (`AscensionTinker::Resource`, `AscensionTinker.cpp:261-276`), which calls no unit hook, and
  the timeline records `aura_applied` only from `UNITHOOK_ON_AURA_APPLY` (`CoAGameplayTest.cpp:11411-11420`), so only
  the first application at 1 stack appears. Recording stack changes needs a core hook (G-39), outside this lane.
- The rate form needs 15851 flip-proof trials, far above the 32 a lane prove may run per scenario.

## Considered options

1. A gain judge on `aura_timeline`: no event to judge (above).
2. An `aura_stacks` event read at each cycle's start and end, gains judged as whole multiples of the stated amount.
   Chosen.
3. A `metric_delta` stack read around one forced proc: neither roll can be forced (Cogmaster's `roll_chance_i(50)` is
   a script constant, Combat Crafter reads `ProcChance` directly in `AscensionTinker::Chance`), so the read cannot
   wait for exactly one gain.

## Decision

- `event: {"metric": "aura_stacks", "spell", "reset"}` reads the aura's stacks on the caster at every start and end
  read; `reset` sets them (harness `set_aura`) right before each start read, refused when the gains of one cycle
  would reach the aura's `StackAmount`. `events_per_proc` is the stated gain. A segment rising by other than whole
  gains, or by more gains than trials, alerts; falling stacks or an end read at the cap leave the part unmeasured.
- `amount_only: true` judges only the gain (one trial per cycle, chance below 100%): each arm needs
  `ceil(ln 0.001 / ln(1 - chance))` trials; a gain without the talents alerts, none with them alerts.

## Consequences

- Claim 72 gets `504525 behaviour_metric_delta scrap_gain` (16 + 12 trials, ok in both runs of prove a1: 7 and 6
  gains of exactly 3).
- Claim 426 stays open on its amount: in the Mechsuit Scrap drains 1 every 200 ms (801384 Effect[2] aura 23,
  `AscensionTinkerAuras.cpp:149-153`), so a stack delta between two reads mixes drains and gains; see the lane T6
  gaps (a stack-change timeline event needs a core hook, G-39).
- Entries without the new keys generate unchanged; finished classes regenerate byte-identical.
- Tests: `kinds/test_flat_chance_rate.py` (`FlatChanceAuraStacksTests`, with mutant gains of 2, 4 and 6).
