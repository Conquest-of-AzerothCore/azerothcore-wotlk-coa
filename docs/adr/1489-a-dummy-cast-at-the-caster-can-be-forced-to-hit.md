# 1489. A dummy cast at the caster can be forced to hit

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Amends: [ADR 1112](1112-the-dummy-can-cast-at-the-caster-as-an-ordinary-cast.md) (`dummy_casts_at_caster`
  gains an optional field)

## Context

Venom Shield 804687 `poison_duration` has the dummy (a level-60 creature fixture) cast Poison 11918 at the level-60
caster through `dummy_casts_at_caster`. `Unit::MagicSpellHitResult` gives that cast a 96% base hit chance
(`Unit.cpp`, base table and miss roll), so about one phase in 25 loses its poison and the run is voided. The option
adds no hit bonus, and `metric_delta_scenario` builds the dummy without one.

The harness can remove the miss roll: a creature fixture's `spell_hit_bonus` sets `m_modSpellHitChance`
(`CoAGameplayTest.cpp`), which `MagicSpellHitResult` adds to the hit chance and caps at 100%. The conformance tool
already sets it to 100 on its strikers (`behaviours.py`, `after_trigger_strike`).

## Options

- Set the bonus on every dummy that casts. Rejected: Bloodmage, Cultist, Primalist, Ranger and Witch Doctor use the
  option, and their scenario bytes would move (mentor decision D-13 requires byte-identical regeneration).
- Accept the voided runs. Rejected: a measurable claim loses runs to a miss roll the tool can remove.
- An opt-in field of the option. Chosen.

## Decision

- `dummy_casts_at_caster` accepts `"hit": true`. With it, the option's `fixtures` sets the dummy creature's
  `spell_hit_bonus` to 100 and adds a contract sentence saying so. Any other value of `hit` is refused; without it
  the scenario is unchanged.
- Venomancer (29) uses it on Venom Shield 804687 `poison_duration`; no finished class does.

## Consequences

- Classes 13, 14, 15, 19 (and 19 with `--stack`), 20, 21, 23, 25, 27 and 31 regenerate byte-identically against the
  base 94a8eb4f0f.
- The residual of the dummy's cast is the target's debuff resist, which this option does not touch.
- Tests: `test_dummy_casts_at_caster` (`hit` forces the bonus and the contract sentence; without it no unit carries a
  bonus; `hit: false` and `hit: 1` are refused).
