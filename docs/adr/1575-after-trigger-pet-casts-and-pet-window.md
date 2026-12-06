# ADR 1575 — `after_trigger_casts` pet casts and casts inside the pet attack window

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decision M-5-3 and designs-m5 (lane T3 item T3-c); shared tool change under O-12
- **Extends:** `metric_delta` `after_trigger_casts` (ADR 1028, 1161, 1387, 1493, 1562) and `summoned_pet`

## Context

- Tinker claim 212, Arclight Core 704449: "The next damaging ability used on this target by your pet consumes the
  mark to deal ... Fire damage." Makeshift Dynamite marks the target (524904, 6000 ms); the next non-periodic spell
  damage of a permanent device on it casts 524903 and removes the mark (`AscensionTinkerEvents.cpp:69-74`). Auto
  attacks carry no spell, so they do not consume it.
- Lot N3 found no 524903 hit: Hardwired Haymaker (the only pet spell it had) rolls 50% per swing, and every
  `after_trigger_casts` cast came before the pet was sent at the dummy and was a caster cast.
- The harness already sends pet cast requests (`cast_charm` with `pet`), and the Scrapmaw knows Missile Swarm 807386
  (skill line 10041), a deterministic damaging ability.

## Considered options

1. Rely on Hardwired Haymaker: a probabilistic consumption in a 6 s mark, refused as a coin flip.
2. A new kind for pet abilities: it would repeat the summon, engage and judge of `metric_delta`.
3. Two per-cast keys of `after_trigger_casts`: `pet` (a pet cast request) and `in_pet_window` (the cast happens after
   the pet engages, inside its attack window). Chosen.

## Decision

- `pet: true` emits `cast_charm` with `pet` at the dummy; it needs `summoned_pet` or `tamed_pet` and refuses
  `destination_unit`, `reset_cooldown`, `relocate_dx`, `set_power`, `target_owned_entry`. No cooldown reset, no
  caster fixture.
- `in_pet_window: true` (needs `summoned_pet` with `pet_attack_ms`) moves the cast after the engage; the last pet
  attack wait is `pet_attack_ms` minus the window delays (their sum must stay under it). `in_before` needs
  `pet_attack_in_before`; `relocate_dx` / `set_power` are refused.
- The contract names the pet casts and the window casts.

## Consequences

- Claim 212 gets `mark_consumed`, `mark_consumed_control` and `mark_amount` entries (the pet casts Missile Swarm 3000 ms
  after it is sent at the marked dummy).
- Entries without the keys generate unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_after_trigger_casts.py` `AfterTriggerPetCastTests`.
