# 1368. A mount_block entry can state its refusal code

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: follows ADR 0202 (mount_block); `cast_state` already takes a `blocked_result`

## Context

`mount_block` judged the refused mount cast against 22 (SPELL_FAILED_CASTER_AURASTATE), the code Templar Crusader's
Brand 300513 yields. Ranger Crippling Shot 804725 "making them unable to mount again for $d" (claim 373): the
mount cast under the aura read 146 (SPELL_FAILED_DAMAGE_IMMUNE) in Ranger status3 list B prove-03, so `blocked`
alerted while the mount was in fact refused and the other five readings passed. 804725 Effect[0] is aura 77
MECHANIC_IMMUNITY with MiscValue 21; Brown Horse 458 has Mechanic 21 and is self-cast, and `Spell::CheckCast`
returns 146 for a self-cast spell whose Mechanic the caster is immune to (Spell.cpp:6288-6294). Crusader's Brand
also carries aura 77 MiscValue 21 yet reads 22, so the code cannot be derived from the DBC row alone.

## Decision

- A `mount_block` entry may carry `blocked_result`, a positive SpellCastResult code (default 22). It replaces 22 in
  the `blocked` expectation and in the contract; the steps and the other readings are unchanged.
- A value that is not a positive integer, or is 255 (`SPELL_CAST_OK`, a server-internal value never sent as a
  refusal, SharedDefines.h:1239), is refused when the scenario is generated (mentor M-r14-3, optional point).

## Consequences

- Opt-in: entries without the field, or with 22, generate byte-identical; the finished classes match their digests
  (`snapshots.py check`).
- Tests in `test_behaviours.py` (`MountBlockScenarioTests`): the stated code in the expectation and the contract,
  the same steps, a `blocked` reading of 22 or 0 alerting against 146 (mutant), 22 reproducing the default, and the
  refusals.
