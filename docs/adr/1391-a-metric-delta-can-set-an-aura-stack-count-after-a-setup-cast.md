# 1391. A metric delta can set an aura stack count after a setup cast

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-29
- Decided by: Ranger tool lane 19, under mentor decision M-r35 item 5 (gap 4); shared tool change approved under O-12
  by mentor decision M-r37

## Context

Outmaneuver 557325: "Dealing melee damage to them adds a stack to this effect, up to $u stacks." The mark (aura 271,
StackAmount 20) gains one stack per landed melee hit of the caster and lasts as long as the 8000 ms decoy window. One
Wild Strike per 1000 ms global cooldown gives about seven hits in the window, so twenty real hits never fit, and the
cap half cannot be read through the real route. Mentor M-r35 item 5 accepts a `set_aura` stacks fixture for the cap
half only, once the stacking route is proven for real. Every existing aura fixture of `metric_delta`
(`phase_auras`, `after_auras`, `setup_actor_aura`, `required_aura_stacks`) is set before the setup casts, so it would
precede the Outmaneuver cast that applies the mark: a second application then stacks or refreshes the fixture aura,
which hides the count the cap check needs. `stack_feed` (ADR 1249) re-feeds caster auras only.

## Options

- Count real hits faster (a haste fixture with auto attacks): `attack_swings` refuses `setup_casts`, so the mark could
  not be applied first.
- Extend `phase_auras` with a step position: changes a field every finished class uses.
- A sibling option that sets auras right after a named setup cast, at the existing `setup_cast_steps` point.

## Decision

The `metric_delta` option `after_setup_auras` (`{"index": i, "auras": [[spell, stacks, on, by]]}`, units `caster` or
`dummy`) emits the harness `set_aura` step of each aura right after setup cast `i` and its wait, in every phase that
makes the setup casts. It finds an aura the setup cast applied by its caster and changes its stack count only. It adds
no check and no counted read. Python only, opt-in, default off.

## Consequences

- Test: `AfterSetupAurasTests` (metric_delta_options/test_after_setup_auras.py).
- Only entries that set the option change; finished-class scenarios regenerate identical.
- Documented in `apps/coa-gameplay-test/conformance/docs/metric_delta_options/after_setup_auras.md`.
- Ranger: `557325 behaviour_metric_delta stack_cap`, paired with `after_setup_stacks` at 20 so a setup Wild Strike
  that does not land voids the run.
