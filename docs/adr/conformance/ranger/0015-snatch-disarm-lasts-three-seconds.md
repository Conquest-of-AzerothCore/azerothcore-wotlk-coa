# 0015. Snatch's disarm lasts 3 seconds

- Status: accepted (owner ruling Q-rg-3 `follow_3s`, 2026-11-27)
- Date: 2026-11-27

## Context

Snatch `803115` (server Spell.dbc): "Snatch an enemy's melee weapons, disarming them for $d." The token reads
`803115` DurationIndex 35 = 4000 ms. Its Effect[2] triggers the disarm `803123` (aura 254
`SPELL_AURA_MOD_DISARM_OFFHAND`, aura 67 `SPELL_AURA_MOD_DISARM`), whose own DurationIndex 27 is 3000 ms. The live
logs hold one disarm, applied and removed 2.94 s apart (`coa-history spell 803123`, 1 log of 186).

`ApplyAscensionRangerTalentContracts` (`AscensionRangerTalents.cpp`) copied the DurationEntry of `803115` onto
`803123` at load, so the disarm lasted 4000 ms (tool lane run `20261127-173612`: 4000 ms right after the cast, present
at 3.8 s, absent at 4.0 s).

The owner ruled: the disarm lasts 3 s like the live log and the data; the client text is corrected in the
end-of-class text pass.

## Options

- Drop the load-time copy, so `803123` keeps its own 3000 ms.
- Keep 4000 ms (the text and a community snapshot): not the ruling.

## Decision

The Ranger contracts no longer touch `803123`'s duration; the disarm uses its DBC value of 3000 ms. No shared file
changes.

## Consequences

- Snatch disarms for 3 s; the tooltip still says 4 sec until the text pass.
- Regression `apps/coa-gameplay-test/scenarios/ranger-snatch-disarm-lasts-3-sec.json`: on an armed dummy (entry 38)
  the disarm reads 2500-3000 ms right after the cast, is present 2 s later and absent at about 3.3 s; the same cast
  on the unarmed entry 36 leaves no disarm (control). The `ranger_passives` harness checks the contracts keep
  `803123`'s own DurationEntry.
- Conformance claim 357 expects 3000 ms.
