# 0019. Soul Strike sends the Spectral Scythes to its target

- Status: accepted (mentor M-r9-3, 2026-11-30)
- Date: 2026-11-30

## Context

Spectral Scythe `500484` (claim 45): "Striking enemies with Soul Strike causes the Spectral Scythe to attack that
enemy and 5 nearby enemies." The "5 nearby enemies" part follows the DBC (Scythe Sweep `500489`, 2 targets) by the
owner rule, text-align. For "attack that enemy", `npc_ascension_reaper_spectral_scythe` kept its victim while it was
alive and attackable and only assisted the owner's victim when it had none, and nothing reacted to Soul Strike. Lot C
reproduced it: a Soul Strike on enemy B while the Scythes fought A gave 0 Scythe Sweep hits on B. Live logs are silent
(one Domination log; in the 4 Soul Strikes on a new target the Reaper's own swing also moved, so the two readings
cannot be separated). The CoA rule takes the tooltip when live does not contradict it.

## Options

- Keep the Scythes on their victim (current behaviour).
- Let the Scythes always assist the owner's victim.
- On a Soul Strike hit, send the Reaper's Spectral Scythes to the struck enemy.

## Decision

`HandleAscensionReaperSoulStrikeHit` calls `SendAscensionReaperScythesToSoulStrikeTarget`
(`AscensionReaperSpectralScythe.cpp`) after its own filter (a landed Soul Strike of any rank by the Reaper on a hostile
unit). Every living Scythe `250305` the Reaper controls that Spectral Scythe `500484` or its rank `500576` created
and that is not already on that enemy starts attacking it (`AttackStart`, which chases it). `Unit::Attack` interrupts
the pending Scythe Sweep on the old target. Deathchaser `560351` Scythes are left alone: their tooltip is not this
clause.

## Consequences

- After a Soul Strike on another enemy the Scythes leave their victim, chase the struck enemy and sweep it; Scythe
  Sweep is a melee-range next-swing attack, so a far target is reached after the chase.
- Without Soul Strike the Scythes keep their victim, as before.
- Catalog scenarios `reaper-spectral-scythe-follows-soul-strike.json` and its `-control` (B 45 yd away on ground
  level with the fixtures; at +x the ground lies 2.7 yd below the fixture height and the chasing Scythes could not
  settle in melee under B). Pair `20261130-162735` / `20261130-162810` (both runs): the first Scythe Sweep on B lands
  5196 / 5256 ms after the Soul Strike (the chase), the three Scythes sweep B, and no Sweep lands on A after the strike;
  without Soul Strike the Scythes add 15 Sweeps on A in 10 s and none on B.
