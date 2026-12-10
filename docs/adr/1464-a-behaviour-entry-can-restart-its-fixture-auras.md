# ADR 1464 — A behaviour entry can restart its fixture auras

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Starcaller tool lane T6, mentor batch M-10 (M10-1: a re-set does not restart the timer); shared tool
  change under O-12
- **Extends:** ADR 1402 (a behaviour entry can refresh stats after its skills), same post-generation shape

## Context

- The harness `set_aura` step (`CoAGameplayTest.cpp:9659-9690`) finds an aura still present and only calls
  `SetStackAmount`, which keeps the running timer (`SpellAuras.cpp:961-985`). Only a missing aura is added with its full
  duration; `stacks 0` removes it.
- A fixture aura re-set before every trial therefore expires whenever its duration is shorter than the time since its
  first set, and comes back only at a later re-set. The trials in between read without it. Scattering Blades 806738
  read 25% instead of 30% for that reason (M10-1); lane F fixed that entry by hand with a `stacks 0` item first.
- The short-aura scan of lot T5 (`c2/lot-t5/short-aura-scan.md`) found 189 entry groups across the class files with a
  re-set less than 1500 ms after the aura expired, in `hit_ratio`, `taken_hit`, `crit_rate`, `energize_range`,
  `script_hit`, `pushback_reduction`, `flat_chance_rate`, `metric_delta`, `cost_gate` and `stack_chance_rate`
  entries; 11 of them are Starcaller entries.

## Options

- A: a per-kind arm or entry field (as `crit_rate` and `taken_hit` arms already have with `refresh`). One field per
  kind and per aura source (arm auras, `target_auras`, `attempt_auras`), about ten generators to change.
- B: one entry field applied to the written scenario, whatever the kind, the way `refresh_stats` is.
- C: a tool guard that refuses short auras. It finds the problem but does not repair an entry.

## Decision

- Option B: a behaviour entry may set `restart_auras` to a list of distinct aura spell ids. `add_behaviour`
  (`conformance.py`) inserts, right before every `set_aura` step with stacks above 0 of one of those auras, a
  `set_aura` step with stacks 0 on the same recipient (`actor`, `pet`, `owned_entry`, `target` and `caster` copied), so
  every set adds the aura with its full duration. No removal is added when the step before is already a `set_aura` of
  the same aura on the same recipient (an arm `refresh`, an `attempt_auras` stacks 0 item, or a consecutive set).
- The contract names the restarted auras. A value other than a non-empty list of distinct positive ids, or a named aura
  that no `set_aura` step of the scenario sets, is refused. Absent, the scenario is unchanged. The judges are unchanged.
- Only the behaviour scenario changes; the entry's expiry scenario, if any, is written as before.

## Consequences

- Tests (`test_restart_auras.py`, `RestartAurasTests`, run by `test_behaviours.py`): for a `hit_ratio`, a `taken_hit`
  and a `pushback_reduction` Starcaller entry, a replay of the written steps with the Spell.dbc duration shows a lapse
  without the field and none with it; each set follows its removal on the same recipient and nothing else moves; the
  contract names the field; an existing arm `refresh` is not doubled; wrong values are refused.
- No other class file sets the field, so finished classes' snapshot digests do not move. The other 178 scanned groups
  at risk (other class files) stay an observation for their own re-checks, not a rerun.
- A removal fires the aura's remove handlers. An entry should name only fixture auras whose removal has no effect the
  scenario reads (the Starcaller lifecycle `Remove` handler acts on none of 804378, 504630, 504631 or 33143).
- Documented in `apps/coa-gameplay-test/conformance/docs/reference-character.md`.
