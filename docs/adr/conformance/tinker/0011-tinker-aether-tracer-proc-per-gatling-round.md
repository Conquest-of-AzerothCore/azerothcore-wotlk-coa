# 0011. Tinker Aether and Tracer Augmentations proc on each Gatling Gun round

- Status: accepted
- Date: 2026-12-06
- Owner ruling: Q-tk-5 B (2026-12-06); mentor ruling M-10-1 (fix note F-tk-9)

## Context

Aether Augmentation 653130 ("an additional ... Arcane damage with each shot") and Tracer Augmentation 653245 ("causing
your ranged attacks to mark enemies") put their passives 653232 and 653246 on the gun. Lot G1 measured one Gatling
Gun 500213 channel (4 rounds of 500577, 500 ms amplitude over 2000 ms, Mechsuit 801384): Piercing 653268 4 hits,
Explosive 2 (1 s internal cooldown), Aether 653274 0 hits, Magic 653276 0 hits, Tracer mark 653247 0 stacks, while
Scrap Shot gave 1 and Auto Shot 3 for all five augmentations.

The round is cast triggered by the channel tick (`AscensionTinkerAuras.cpp:154-159`, `TRIGGERED_FULL_MASK` without
`TRIGGERED_DISALLOW_PROC_EVENTS`). `Aura::GetProcEffectMask` lets a triggered spell proc only auras whose `spell_proc`
row carries `PROC_ATTR_TRIGGERED_CAN_PROC` (0x2). Step 0 read the effective `spell_proc` rows of the verification
databases: `AttributesMask` 653232 0, 653235 2, 653237 2, 653243 0, 653246 0 (`rev_1796411901192830600.sql`,
`rev_1793136169132801319.sql` set the two 2s). The owner ruled that Aether and Tracer proc per Gatling round like
Piercing and that Magic stays as live (0 procs on 8 live Gatling rounds).

## Options

- A C++ contract that lets the two passives proc off the round: a new code path where the repository already changes
  this attribute in data.
- A `spell_dbc` change: `AttributesMask` is a `spell_proc` column, not a DBC field.
- `AttributesMask | 2` on 653232 and 653246 in `spell_proc`, as for 653235 and 653237.

## Decision

`rev_20261206_10_tinker_aether_tracer_gatling_procs.sql` runs
`UPDATE spell_proc SET AttributesMask = AttributesMask | 2 WHERE SpellId IN (653232, 653246)`. Magic 653243 is left
unmarked. No C++ change. The SQL change needs the maintainer's `sql-change-authorized` label; the owner's ruling names
this exact change.

Regression (class file, claims 160, 174, 177): `arm_gatling` of 653130 (hits of 653274 on the dummy 0 -> 4 per
channel), of 653245 (stacks of 653247 0 -> 4) and of 653242 (hits of 653276 0 -> 0, the control that keeps the Magic
exception visible). Each is ok in both runs after the change; `arm_scrap` stays 1 and `arm_auto` 3 for both ruled
augmentations.

## Consequences

- The attribute is not limited to 500577: Aether and Tracer may also proc off any other triggered spell that matches
  their `spell_proc` flags. Every class-file entry that names 653130, 653245, 653242 or the passives was re-proved
  for this.
- Magic Augmentation does not proc on Gatling rounds, as live; its `arm_gatling` entry expects 0.
- Observation, not in scope: by filename order, `rev_1793...` and `rev_1796...` sort before
  `rev_20260907_20_tinker_augmentations.sql`, whose DELETE + INSERT of `spell_proc` could reset their `AttributesMask`
  on a database built from scratch. The new file sorts after it.
