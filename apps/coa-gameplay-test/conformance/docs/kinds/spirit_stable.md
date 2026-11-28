# Spirit stable (`behaviour_metric_delta`, `kind: "spirit_stable"`, ADR 1330, provisional)

ADR 1330 has a provisional number and is renumbered at merge (guide 14.4).

Proves a remote-stable aura spell (`SPELL_AURA_OPEN_STABLE`, aura `292`) end to end using the existing C++ harness
stable actions and metrics (`client_packet` opcodes `626`, `624`, `629`, `stable_result`, `stabled_pet_count`,
`pet_entry`, `pet_rows`). Zero C++ harness changes.

## Scenario and judgement

- **Setup:** Optional specialization switch (default `59`), learn `tame_spell` (default `574301`) and `active_spell`
  (defaults to `spell`; pass both `active_spell` and embedded `quote_spell` when the clause lives on a parent passive
  like `573365`), tame `first_beast` (`first_entry`, default `1188` lvl `19`), grant `slot_copper` (default `100000`),
  buy a stable slot (`CMSG_BUY_STABLE_SLOT` `626` at `stable_master` entry `6749` faction `35`, assert
  `stable_result == 10`), stable `first_beast` (`CMSG_STABLE_PET` `624`, assert `stabled_pet_count == 1`,
  `pet_entry == 0`, and `pet_rows` `slot: 1 == 1` `within_ms: db_wait_ms` so the async DB save lands before swap),
  and tame distinct `second_beast` (`second_entry`, default `299` lvl `1`).
- **Pre-control baseline:** Reads `pet_entry == second_entry`, `stabled_pet_count == 1`, `aura(active_spell) == 0`.
  Any mismatch returns `unmeasured`.
- **Stage 1 (negative control):** Sends `CMSG_STABLE_SWAP_PET` (`629`, `[{'actor_guid': 'caster'}, {'stabled_pet': 0}]`,
  `consumed: false`) without `active_spell`. Must be refused (`stable_result == 6`, `pet_entry == second_entry`,
  `stabled_pet_count == 1`); otherwise alerts.
- **Stage 2 (treatment swap & lifetime):** Casts `active_spell` (`cast_failure == 0`, `aura == 1`, optional
  `aura_duration_ms` in `[duration_ms - duration_tolerance_ms, min(duration_ms, duration_ms - cast_margin_ms + 200)]`
  with `duration_tolerance_ms * 10 < duration_ms` so `±10%` mutants alert), then sends `CMSG_STABLE_SWAP_PET` (`629`,
  self-GUID). Must succeed (`stable_result == 9`, `pet_entry == first_entry`, `stabled_pet_count == 1`).
- **Stage 3 (optional expiry, `check_expiry: true`):** Waits past `duration_ms + expiry_margin_ms` (default `1000`),
  reads `aura == 0`, sends `CMSG_STABLE_SWAP_PET` (`629`) again, and asserts refusal (`stable_result == 6`,
  `pet_entry == first_entry`).
- **Evidence rows:** Registers `stable_result` (`event`) and `stabled_pet_count` (`state`,
  `STATE_PROMISES: r'stabl\w*'`) on the module (`pet_entry` is registered in `metric_delta_options/tamed_pet.py`).

Primalist: Spirit Stable `573310` / Level 40 Passive `573365`.
