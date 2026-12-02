# 1493. Parasite state claims read a damage probe, a refused recast and the critically-strike words

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Rulings: ADR 1407 (after_trigger_auras), ADR 1028 and ADR 1161 (after_trigger_casts), ADR 0553 (promised state)

## Context

Three Parasite 800921 claims stayed data in wave c5-B17 (Venomancer 365.2, 369.0, 372.0):

- "becoming immune to all damage" read `spell_immune` (Unit::IsImmunedToSpell, a readback). A strike cannot be used:
  a Skulking caster cannot be targeted (cast failed 12) and a landed strike puts the caster in combat, which refuses
  Parasite.
- "Unable to critically strike." read `melee_crit_chance_refreshed` (a state), but its promise words are the
  critical-strike-chance words, which the sentence does not use.
- "This ability goes on cooldown upon exiting your target." read `cooldown_ms` (a readback). A recast at the caster
  was refused with 12 (BAD_TARGETS), not the cooldown.

## Decision

- New option `probe_auras` (`{"auras": [[spell, stacks, on, by]], "wait_ms"}`): at the trigger point of every phase
  (after the trigger cast, or where the cast would be in an uncast before phase) the harness sets each aura with a
  refusable `set_aura` (an immune unit refuses it and the run goes on) and waits; right after each judged reading the
  auras are removed. A periodic damage aura set on the caster is a damage probe that needs no target selection. It
  comes from the hostile dummy: the engine ignores a school immunity against a friendly caster, the caster itself
  included (`Unit::IgnoresSchoolImmunityFromFriendlyCaster`, Unit.cpp:11257-11267; a self-cast probe read 8 then 16
  in an exploratory run).
- `after_trigger_casts` takes `target: "ally"` on an entry with `ally_arm` or `grouped_ally`.
- `STATE_PROMISES['melee_crit_chance_refreshed']` adds `critically strike` (as `melee_crit_taken_chance` has).

## Consequences

- The promise words change no finished-class claim: no finished ledger claim whose labels resolve to a
  `melee_crit_chance_refreshed` entry says "critically strike" (checked over classes 13 to 31). No finished class uses
  the option or the ally target, so classes 13, 14, 15, 19 (and 19 with `--stack`), 20, 21, 23, 25, 27, 30 and 31
  regenerate byte-identically.
- Venomancer `immune_probe` (Shadow Word: Pain 589 on the caster by the dummy: damage in the control, none while
  embedded; a 10000 ms expiry wait ends the control's combat before Parasite) and `cooldown_refused` (a recast at the ally 2000 ms after the exit is refused with
  SPELL_FAILED_NOT_READY 67).
- Tests: `metric_delta_options/test_probe_auras.py`, `metric_delta_options/test_after_trigger_casts.py`,
  `test_coverage.py`.
