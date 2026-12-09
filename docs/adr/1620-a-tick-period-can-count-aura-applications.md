# ADR 1620 — A tick period can count aura applications

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Runemaster mentor rulings M-3-6 and M-4-10 (lane T item T-9); shared tool change under O-12
- **Extends:** the `aura_tick_period` kind

## Context

- `aura_tick_period` reads a period from spell_damage, spell_heal, spell_energize or cooldown_modify events.
- Granite Shield 806996 (claim 392, "you now periodically gain Granite Shield every $t1 sec") is a 20 s
  PERIODIC_TRIGGER_SPELL of the absorb aura 520822, gated on the caster's own Runic Tattoos: Earth 801094
  (`aura_ascension_runemaster_granite_shield`). An absorb shield raises none of those events, and the tick phase
  starts at the learn, so a game-time window anchored on the cast cannot read it (lot N gap 3).
- The harness counts aura applications per unit and spell (`aura_apply_count`, `AuraApplyCounter`), new and
  refreshed (`Unit::_ApplyAura` and the refresh path both call `OnAuraApply`).

## Decision

- `aura_tick_period` takes the stream `aura_apply`, mapped to `aura_apply_count`. The count is read on the `on` unit
  (the measurement's actor), with the `event_spell` and no `target` or `power` field; the contract says it counts new
  or refreshed applications.
- The period comes from the first to the last counted application, as for the other streams, so the learn-anchored
  phase does not matter. A control arm (`control: true`) reads no application over the window.

## Consequences

- Granite Shield 806996 (claim 392) is judged: p10 three applications, the first 19857-20366 ms after the Earth tattoo
  cast and the last 59559-60068 ms, a period between 19596.5 and 20105.5 ms against 20000 +- 1000, `ok` in both runs;
  the control arm with Runic Tattoos: Air 802630 reads no application over 61595 ms.
- The stream is opt-in by name; finished classes regenerate byte-identical (`snapshots.py check`).
- Tests: `kinds/test_aura_tick_period.py` (the counted metric and its actor, the refusals, a judged period).
