# 1355. summon_lifetime reads the count before the cast for a summon at the cast instant

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-39; Ranger lot B gap T3; extends ADR 0544

## Context

`summon_lifetime` brackets the spawn between polls inside `spawn_window`, which starts above 0 ms after the cast. A
creature summoned inside the cast (Ranger Dragonhawk Tamer 573056: a Horn cast procs 573058, which summons NPC 52393
for 15 s) is already present at the first poll, so the spawn edge is never held and the verdict is `unmeasured` (lot B
prove-03 and prove-04: "the first poll, 1 ms after the cast, already sees the Dragonhawk").

## Decision

- `spawn_at_cast: true` reads the owned creature count right before the treatment cast and puts that read, stamped
  with the treatment start, first in the spawn polls, the shape the baseline form already uses. Nothing else changes.

## Consequences

- Run 20261127-180446 (temporary class-file entries, Horn of War 800086 as the trigger, compare in the tool lane's plan
  folder): with the option the Dragonhawk appears in (0, 8] ms and is gone in (14974, 15008] ms, a lifetime of 14966
  to 15008 ms against 15000 (ok, claim 150). The same entry without it (the mutant) stays `unmeasured` ("the polls do
  not hold the edge").
- Claims 65, 159, 226 and 238 summon a War Falcon from other triggers (a kill, Falconstrike, Phoenix Plumes, a
  Falconstrike crit); the option applies to them, but their trigger shapes were not run here.
- Without the option nothing changes; the seven finished classes regenerate byte-identical.
- Tests: `kinds/test_summon_lifetime.SummonLifetimeSpawnAtCastTests`, including the judged path alerting on a creature
  gone at 13000 ms against 15000 with the read before the cast (mentor M-r6-8).
