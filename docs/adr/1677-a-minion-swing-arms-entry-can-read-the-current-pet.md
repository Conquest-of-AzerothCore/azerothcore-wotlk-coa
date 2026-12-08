# ADR 1677 — A minion swing arms entry can read the current pet

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-E item 1 (mentor M-14-3, gap G-P-1); shared tool change under O-12
- **Extends:** ADR 0630 (`minion_swing_arms`), ADR 0651 (`parts`)

## Context

- Claims 5, 206, 217, 238, 298 and the pet halves of 225, 292 state a percent damage bonus on the Air Elemental. The
  Air Elemental is a Pet (summon 804019, creature 500941), with no `raise_spell` and no command spell, and the aura
  must sit on the pet itself in the treatment windows only. `summoned_pet.pet_auras` sets an aura once for both
  phases, so no existing option contrasts the pet's swings with and without it.

## Considered options

1. A new kind: duplicates the judge of `minion_swing_arms`.
2. `minion_swing_arms` takes `summon` in place of `raise_spell` / `command_spell`, and `holder: "pet"`. Chosen.

## Decision

- `summon` (spell id) summons the current pet: learn, gate cast, a `pet_entry` assert equal to `minion_entry` within
  `summon_wait_ms` (default 24000), `settle_ms`, `pet_stance` (default 0) and an `attack` with `pet: true` at the dummy.
  The swings are read by the pet GUID (`pet_melee_plain_damage` and `_count` without `entry`).
- `holder` accepts `pet` with `summon`: the aura is removed and set again with `set_aura` `pet: true` in every window
  and read with `pet_aura_stacks`. `owner` with `summon` reads the aura on the caster with `aura_stacks`.
- `summon` with `raise_spell` / `command_spell`, `pet_stance` or `summon_wait_ms` without `summon`, and `holder: "pet"`
  without `summon` are refused. The judge is unchanged.

## Consequences

- Absent `summon`: unchanged scenario, model and verdict. Runemaster, Starcaller, Sun Cleric and Cultist regenerate
  byte-identical.
- Measured with Gift of Air 804033 effect 1 (+20%) on the Air Elemental: the mechanics read as designed (43 and 39
  plain swings per arm in 6 windows, +20.5% and +24.2%), but the per-swing spread of the pet's melee is large: the
  verdict is `insufficient_trials` and asks 484 to 1337 windows for the G-19 band, so the pair needs `parts` and more
  windows than a lot can run. Entry kept held (`lot-t/held/te01-gift-pet-swing-arms.json`).
- Test: `kinds/test_minion_swing_arms.py`. Docs: `docs/kinds/minion_swing_arms.md`.
