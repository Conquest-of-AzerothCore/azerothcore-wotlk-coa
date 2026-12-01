# 1350. A cast_applies_aura entry can name the dummy's creature entry

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-39; Ranger mentor decision M-r3-5 (condition 2); extends ADR 1348

## Context

Snatch 803115 triggers the disarm 803123 (`Mechanic` 3, `MECHANIC_DISARM`). `SpellInfo::CheckTarget` returns
`SPELL_FAILED_TARGET_NO_WEAPONS` for a creature without a virtual item in the disarmed slot, and
`Spell::AddUnitTarget` drops that target. The conformance dummy is entry 36, which has no `creature_equip_template`
row, so the disarm never landed: run 20261127-172233 read 803123 absent after Snatch on entry 36 and a direct 803123
cast failed with 124, while on entry 38 (equip row `(38, 1, 1896, ...)`, item 1896 in slot 1) the disarm read
present with 3988 ms left. `cast_applies_aura` had no way to choose the creature; only the multi-dummy kinds take a
`dummy_entry`.

## Decision

- `cast_applies_aura` takes an optional `dummy_entry` (a whole number above 0), refused unless the dummy is the
  entry's `target` or `cast_target`.
- The readback and the expiry scenario replace only the creature fixture's `entry`; the steps, the expectations and
  the placement are unchanged, and the contract names the entry.

## Consequences

- Claim 357 (Snatch "disarming them for $d") can run on an armed creature. Run 20261127-173612 (gameplay selection of
  a temporary class-file entry with `dummy_entry` 38, compare in the tool lane's plan folder): the readback reads
  4000 ms right after the cast (ok) and the act-anchored expiry pair reads present between 3826 and 3876 ms and absent
  between 4026 and 4126 ms (ok). This is the presence run that ADR 1348 and M-r3-5 condition 2 require.
- Mutant: the same entry without `dummy_entry` (entry 36), in the same run, alerts on both labels (readback 0 ms,
  pair 0 of 1 arms).
- Without the option nothing changes: the seven finished classes regenerate byte-identical.
- Tests: `test_expiry.CastAppliesAuraDummyEntryTest` (only the entry and the contract change in both scenarios; an
  invalid entry or one without a dummy target is refused; the unarmed 0 ms read alerts and the 3988 ms read is ok).
