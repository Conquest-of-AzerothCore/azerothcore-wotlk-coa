# ADR 1342 — Spirit stable kind (`spirit_stable`) and stable metrics

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-11-28

## Context

Primalist's *Spirit Stable* (`573310`, granted by Level 40 Passive `573365`) applies `SPELL_AURA_OPEN_STABLE` (aura
`292`, `10000 ms`) so the player can swap their active animal spirit with a stabled spirit via `CMSG_STABLE_SWAP_PET`
(`629`) using their own player GUID (`WorldSession::CheckStableMaster`, `PetHandler.cpp:652-673`). The C++ gameplay
harness already implements `client_packet` (`stabled_pet`, `actor_guid`) and metrics `stable_result`,
`stabled_pet_count`, `pet_entry`, and `pet_rows` (`CoAGameplayTest.cpp:6135-6154,7642-7645`), but no conformance
behaviour kind exposed them.

## Decision

1. Add an additive behaviour kind `apps/coa-gameplay-test/conformance/kinds/spirit_stable.py` (`ORDER = 66`,
   `KIND = 'spirit_stable'`, `METRIC = 'stable_result'`).
2. Setup tames two distinct beasts (`first_entry` default `1188`, `second_entry` default `299`), buys a stable slot
   (`CMSG_BUY_STABLE_SLOT` `626` -> `stable_result == 10`), stables the first beast (`CMSG_STABLE_PET` `624` ->
   `stabled_pet_count == 1`, `pet_entry == 0`, and `pet_rows` `slot: 1 == 1` within `db_wait_ms` so the async DB write
   commits before `LoadPetFromDB`), and tames the second beast.
3. Prove three chronological stages:
   - Negative control without `active_spell` active: self-GUID `CMSG_STABLE_SWAP_PET` (`629`) is refused
     (`stable_result == 6`, `pet_entry` stays `second_entry`).
   - Treatment with `active_spell` cast: `cast_failure == 0`, `aura == 1`, remaining `aura_duration_ms` inside a strict
     `< 10%` band around `duration_ms` (catching `±10%` mutants), and self-GUID `629` swaps pets (`stable_result == 9`,
     `pet_entry == first_entry`, `stabled_pet_count == 1`).
   - Optional expiry (`check_expiry: true`): waits past `duration_ms + expiry_margin_ms`, verifies `aura == 0`, and
     confirms self-GUID `629` is refused again (`stable_result == 6`, `pet_entry == first_entry`).
4. Support optional `active_spell` and embedded `quote_spell` (`@s:<id>:`) so both active `573310` and parent passive
   `573365` can claim the behaviour.
5. Register `METRIC_EVIDENCE = {'stable_result': 'event', 'stabled_pet_count': 'state'}` and
   `STATE_PROMISES = {'stabled_pet_count': r'stabl\w*'}` on the module (`pet_entry` stays in `tamed_pet.py`).

## Consequences

- Zero C++ harness edits, zero SQL edits, and zero changes to existing class snapshots.
- Unlocks *Spirit Stable* (`573365` / `573310`) end-to-end behavioural conformance proof.
