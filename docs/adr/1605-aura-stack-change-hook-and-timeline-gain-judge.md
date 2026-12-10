# ADR 1605 — Aura stack-change hook and the aura timeline gain judge

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m9, lane T7 item T7-a (claim 426, amount); owner go Q-tk-11 for the core hook (G-39);
  shared tool change under O-12
- **Extends:** ADR 1580 (`aura_timeline`), ADR 1598 (resource gains per event)

## Context

- Combat Crafter 807499 "a $h% chance to grant you $707579q1 Scrap" (claim 426): the grant 707579 Effect[0] 175
  SPELL_EFFECT_ASCENSION_MODIFY_AURA_STACKS on Scrap 801816, MiscValue 5. The rate is proven (`807499 proc_rate`); the
  amount is not.
- The proc rolls only while the Mechsuit aura 801384 is on (`AscensionTinkerEvents.cpp:40`), and that aura removes
  1 Scrap every 200 ms (Effect[2] aura 23, `AscensionTinkerAuras.cpp:149-153`). A Scrap read before and after a window
  holds 5 x grants minus an unknown number of drain ticks: ADR 1598's stack delta cannot give the amount (lane T6
  gaps.md, designs 1 and 2).
- Scrap changes through `Aura::SetStackAmount` (`AscensionTinker::Resource`), which called no script hook. The
  encounter timeline recorded `aura_applied` from `UNITHOOK_ON_AURA_APPLY` only (a new aura or a refresh through
  `Unit::_AddAura`), never a stack change made in place.

## Options

1. A core `UnitScript` hook on every stack-count change, recorded by the gameplay timeline as a new event with the
   count before and after; an `aura_timeline` judge on the steps.
2. Record stack changes as `aura_applied`: the `cap` judge of ADR 1580 would then see extra events for the
   refreshes it already receives through `Unit::_AddAura`, and its "further application at the cap" count would change
   for finished classes.
3. Slow the suit's drain with a spell-mod mutant (lane T6 design 3): at the 10000% ceiling a tick still comes every
   20.2 s, so a window still needs the drain phase.

## Decision

Option 1.

- Core: `UNITHOOK_ON_AURA_STACK_AMOUNT_CHANGE` and `UnitScript::OnAuraStackAmountChange(Unit* unit, Aura* aura,
  uint8 oldStackAmount)` (ScriptMgr plumbing in the AzerothCore style). `Aura::SetStackAmount` calls it right after
  storing the new count, once per application target not being removed, only when the count changed.
  `Aura::ModStackAmount` reaches it through its own `SetStackAmount` call; its removal path (stacks at or below 0)
  stays `OnAuraRemove`.
- Harness: `CoAGameplayTestTimelineUnits` records the hook as the timeline event `aura_stack` (`TimelineEventKind::
  AuraStack`, appended, so the existing kinds keep their values): source the aura's caster, target the carrying unit,
  `value` the new count and `previous` the count before (a new `TimelineEvent` field, written to the run result for
  `aura_stack` only). `run.py` accepts `aura_stack` in timeline metrics.
- Tool: `aura_timeline` judge `gain` `{aura, holder, judge: "gain", amount, ignore_steps?, source}`. Each recorded step
  (`value - previous`) of the aura on the holder that is not in `ignore_steps` must equal `amount`; one other alerts,
  none is `unmeasured`. The cap and expiry judges and their model keys are unchanged.
- Tinker: `807499 scrap_grant`. The caster wears the suit aura with Scrap set to 80 and auto-attacks the dummy; the
  bound Sentry Turret carries Molten Grenade Turret 706692 (four damage events a shot, as `z15_cap`); 807499 is learned
  between the phases. Control: no grant cast. Treatment: every step other than the drain's -1 is +5. Scrap 80 keeps
  the grants under the 100 cap and the drain off zero for the 15500 ms phase.

## Consequences

- No gameplay effect: the only listener, `CoAGameplayTestTimelineUnits::OnAuraStackAmountChange`, returns at once
  unless a gameplay test has opened an encounter timeline (`TimelineRecorder::Active()`), which only the harness's
  `encounter_start` step does. Outside a test the hook costs one application-list walk per stack-count change.
- `Aura::SetStackAmount` (`src/server/game/Spells/Auras/SpellAuras.cpp`) is an engine file: the source stage's
  conformance rerun for every finished class is run at the class-end pair, not in this lane.
- No C++ unit test: the unit-test tree has no pattern for driving a `UnitScript` hook from a live aura; the event is
  checked through the Tinker scenario's recorded timeline, and the judge by seeded tests and mutants in
  `metric_delta_options/test_aura_timeline.py`.
- No finished class uses the gain judge, and the cap and expiry models are unchanged, so their scenarios regenerate
  unchanged.
