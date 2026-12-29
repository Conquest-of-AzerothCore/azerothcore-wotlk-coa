# 0036. Carve applies the live uniform (0.5 + 0.5 / N) target-count split

- Status: accepted (supersedes [0031](0031-owner-ruling-o-37-carver-falloff-keeps-its-floor.md) for Carve `800206` / `803715`; Hellfire Carver `707444` / `801312` was already superseded by [0035](0035-tyrant-live-parity-fixes.md))
- Date: 2026-12-19

## Context

`Carve` (`800206`) states: "Upon ending the channel, slash in front of you, dealing increased Weapon Damage with both weapons based on how long you channel, dealing less damage with each target struck."

Previously, `AscensionFelswornAuras.cpp` applied a per-target-rank falloff `max(0.2, 1.0 - 0.1 * rank)` capped at 25 targets, which was kept under owner ruling Felsworn O-37 ([ADR 0031](0031-owner-ruling-o-37-carver-falloff-keeps-its-floor.md)) because no live log breakdown was available when that ruling was made.

Investigation of `SpellCustomAttr.dbc` bit `f4 = 0x80000000` (shared by only four spells: Necromancer `505229` and `801411`, and Felsworn `803715` / `807422`; see [Necromancer ADR 0086](../necromancer/0086-bone-smash-target-split-and-colossus-scaling.md)) together with archived live Ascension combat logs (`coa-log-history`) shows that `Carve` has **no per-target-rank falloff**: every target struck by one release receives the same uniform damage scaled by `(0.5 + 0.5 / N)` across all `N` struck targets, plus the `10 / N` AoE soft cap above 10 targets, with no 25-target break.

## Live evidence

1. **Archived live combat logs (`2026-08-11-17.43.00`, `2026-08-10-20.41.40`, `2026-08-20-22.03.04`, `2026-08-25-10.03.29 WoWCombatLog.txt`):**
   - `Hellaheis` (`803715`, `803716` stacks = 10): `N = 1: 751.4 (n = 12)`, `N = 2: 571.6 (n = 26, 76.1%)`, `N = 3: 483.9 (n = 18, 64.4%)`, `N = 11: 271.0 (n = 18)`, `N = 12: 335.2 (n = 19)`, `N = 15: 215.0 (n = 23)`, `N = 21: 152.1 (n = 18)`, `N = 34: 132.5 (n = 24)`, `N = 35: 126.4 (n = 32)`, `N = 36: 123.1 (n = 27)` (exceeding the old 25-target loop cap).
   - `Ntzxbro` (`803715`, stacks = 10): `N = 1: 573.3 (n = 15)`, `N = 2: 409.4 (n = 9, 71.4%)`, `N = 3: 335.2 (n = 5)`, `N = 10: 247.3 (n = 33)`, `N = 13: 206.0 (n = 48)`, `N = 15: 162.4 (n = 27)`, `N = 16: 165.8 (n = 15)`. Sample `N = 10` cast: `[230, 206, 220, 222, 228, 204, 209, 228, 197]` (`803715`) and `[152, 155, 148, 144, 131, 155, 145, 151]` (`807422`) — flat across targets, no rank decay.
   - `Smokiih` (`803715`, stacks = 10): `N = 1: 258.9 (n = 65)`, `N = 2: 188.0 (n = 64, 72.6%)`, `N = 3: 172.4 (n = 30, 66.6%)`, `N = 4: 160.3 (n = 33, 61.9%)`, `N = 6: 151.5 (n = 10, 58.5%)`, `N = 8: 140.2 (n = 5, 54.2%)`. Sample `N = 9` off-hand cast: `[63, 67, 69, 65, 70, 67, 60, 63, 67]`.
   - `Solhyfel` (`803715`, normalized by `f`): `stacks = 10: mean 246.7 (n = 249)`, `stacks = 7: mean 203.8 (n = 3)`, `stacks = 5: mean 130.9 (n = 10)`, `stacks = 2: mean 67.0 (n = 14)`.
2. **DBC:** `SpellCustomAttr.dbc` marks `803715` and `807422` with `f4 = 0x80000000`. `803715` has no `MaxAffectedTargets` cap. `Hellfire Carver` (`707444` / `801312`) does **not** carry this bit and was already updated to `no_falloff` under [ADR 0035](0035-tyrant-live-parity-fixes.md).

## Owner ruling (2026-12-19)

Owner superseded O-37 / ADR `0031` for `Carve` (`800206` / `803715`) only (`"ok, on applique pour les deux classes, mon ruling a été décidé car je n'avais pas l'information qu'on vient de trouver grace aux logs live"`).

## Decision

- `src/server/coa/AscensionFelswornAuras.cpp`: collect all valid visible frontal cone targets within `8.0f` (`HasInArc(M_PI)`) into a vector (removing the 25-target break), compute `factor = 0.5f + 0.5f / count` (multiplied by `10.0f / count` when `count > 10`), round `percent = lround((20.0f + ticks * (15.0f + 0.265306f * level)) * factor)`, and cast `803715` uniformly with that `percent` for each hand on every collected target.
- `apps/coa-gameplay-test/conformance/classes/felsworn.json` & `felsworn_clauses.json` & `snapshots/felsworn.json`: replace `800206 behaviour_metric_delta target_order` with `single_target` (`N = 1`, expected `726`, `[640..820]`) and `multi_target_falloff` (`N = 9`, expected `403`, `[340..470]`), keeping `channel_lengths` and ADR `0035`'s `707444` (`Hellfire Carver`) `no_falloff` intact.
- `apps/coa-gameplay-test/scenarios/felsworn-carve-target-count-split.json`: verify hit counts (`2` per dummy for both hands) and damage ratios across `N = 1`, `N = 2` (`0.75x`, uniform on both targets), and `N = 12` (`(0.5 + 0.5/12) * (10/12) = 0.4514x`, uniform on nearest and farthest targets, proving the `>10` soft cap).

## Consequences

- `Carve` deals full `1.00x` channel damage on a single target, `0.75x` on 2 targets, `0.5556x` on 9 targets, and `(0.5 + 0.5 / N) * (10 / N)` above 10 targets, uniformly across every target struck with no 25-target cutoff.
- `Hellfire Carver` (`707444` / `801312`) remains unchanged under [ADR 0035](0035-tyrant-live-parity-fixes.md) (`no_falloff`).
- Cross-reference: [Necromancer ADR 0086](../necromancer/0086-bone-smash-target-split-and-colossus-scaling.md).
