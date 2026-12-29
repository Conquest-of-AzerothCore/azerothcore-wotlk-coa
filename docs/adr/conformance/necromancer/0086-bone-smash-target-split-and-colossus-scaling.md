# 0086. Command: Bone Smash and Bonestorm target-count scaling, Colossus damage weight, and minion haste inheritance

- Status: accepted (amends [0061](0061-bone-smash-is-read-over-the-colossus-swing-after-its-armored-flat.md))
- Date: 2026-12-19

## Context

Investigation of Animation Necromancer's `Raise: Decaying Colossus` (`500989`, creature `50115`), `Command: Bone Smash` (`505229`), and `Animate: Bone Wraith` (`805032`, `Bonestorm` `801411`) uncovered four discrepancies against archived live Ascension combat logs (`coa-log-history`) and `SpellCustomAttr.dbc`:

1. **Owner spell haste shrank minion weapon damage per hit.** `Scale()` (`src/server/coa/AscensionNecromancerSummons.cpp`) called `SetAttackTime(BASE_ATTACK, uint32(2000 * speed))` and `RANGED_ATTACK`. Because `Unit::SetAttackTime` writes `UNIT_FIELD_BASEATTACKTIME = val * m_modAttackSpeedPct[att]`, `Unit::GetAttackTime()` returned `2000 * speed`. `Creature::CalculateMinMaxDamage` multiplies both base weapon damage and `AP / 14` by `Unit::GetAPMultiplier()`, which for creatures returns `GetAttackTime() / 1000.0f`. Owner spell haste therefore reduced both melee swing damage and weapon-based Command damage proportionally.
2. **Unhandled `SpellCustomAttr.dbc` `f4 = 0x80000000` AoE target-count split.** Only four spells in `Spell.dbc` carry `f4 = 0x80000000`: Necromancer `Command: Bone Smash` (`505229`) and `Bonestorm` (`801411`), and Felsworn `Carve` (`803715` / `807422`). In live Ascension logs, every one of them applies a uniform `(0.5 + 0.5 / N)` target-count split across all `N` struck targets (with the `10 / N` AoE soft cap above 10 targets, since core `Spell.cpp:8822` only applies that soft cap when `m_caster->IsPlayer()`), with `Command: Bone Smash` carrying an additional `2.0x` base multiplier (`2.0 * (0.5 + 0.5 / N) = 1.0 + 1.0 / N`) while `Bonestorm` and `Carve` stay at `1.0x` at `N = 1`.
   - `Command: Bone Smash` (`505229`): scales the combined hit (`Weapon Damage + 100`) by `1 + 1 / N` (`2.0x` at `N = 1`, `1.5x` at `N = 2`, `1.333x` at `N = 3`, `1.25x` at `N = 4`, `1.167x` at `N = 6`) and `10 / N` above 10 targets.
   - `Bonestorm` (`801411`, `MaxAffectedTargets = 5`): scales each pulse hit by `0.5 + 0.5 / N` (`1.0x` at `N = 1`, `0.75x` at `N = 2`, `0.667x` at `N = 3`, `0.625x` at `N = 4`, `0.60x` at `N = 5` post-cap).
3. **Under-scaled Decaying Colossus baseline melee damage.** `Scale()` used `weight = 3` (`cost`) for both Attack Power and base weapon damage, whereas live Ascension logs show the Decaying Colossus dealing roughly `4.3x–4.5x` Greater Skeletal Warrior (`51065`) plain swing damage and `1.5x` our pre-armor baseline at level 60.

## Live evidence

1. **Decaying Colossus & `Command: Bone Smash` (`2026-08-31-18.59.52 WoWCombatLog.txt`, Dynamic Training Dummies):**
   - Plain non-critical, unblocked, unglanced, unabsorbed Colossus swings: `n = 180`, mean `646.08` (`606..681`).
   - `Command: Bone Smash` (`505229`) non-critical unblocked hits clustered by caster GUID within 250 ms (`N` = distinct targets including misses):
     - `N = 1`: `n = 7`, mean `1370.29` (`1347..1389`), `mean / (1 + 1/N) = 685.14`
     - `N = 2`: `n = 31`, mean `1019.13` (`999..1050`), `mean / (1 + 1/N) = 679.42`
     - `N = 3`: `n = 2`, mean `916.50` (`904..929`), `mean / (1 + 1/N) = 687.38`
     - `N = 4`: `n = 48`, mean `854.29` (`832..878`), `mean / (1 + 1/N) = 683.43`
     - `N = 6`: `n = 98`, mean `813.08` (`777..1278`, including three simultaneous `1216..1278` hits on `20:29:59.557`), `mean / (1 + 1/N) = 696.93`
   - Clustered linear fit `obs = a * (1 + 1/N) + b` yields `a = 675.70`, `b = 14.73`, matching scaling the full combined hit (`Weapon Damage + 100`) by `(1 + 1 / N)`.
2. **Decaying Colossus vs Greater Skeletal Warrior & `>10` target cap (`2026-08-15-03.36.09` and `2026-08-15-04.35.58 WoWCombatLog.txt`):**
   - `03.36.09`: Colossus plain swings `n = 242`, mean `1024.9` vs Greater Skeletal Warrior `n = 3256`, mean `233.9` (ratio `4.38`). `505229` hits: `N = 1: 2318.7 (n = 203)`, `N = 2: 1736.1 (n = 39)`, `N = 3: 1674.2 (n = 55)`, `N = 18: 764.5 (n = 13)`, `N = 20: 638.6 (n = 18)`, `N = 21: 607.3 (n = 20)` — demonstrating the `>10` target AoE soft cap (`10 / N`).
   - `04.35.58`: Colossus plain swings `n = 293`, mean `967.1` vs Greater Skeletal Warrior `n = 2703`, mean `222.7` (ratio `4.34`). `505229` hits: `N = 1: 2215.7 (n = 125)`, `N = 2: 1679.0 (n = 89)`, `N = 3: 1594.1 (n = 40)`.
3. **`Bonestorm` (`801411`, uniform per-tick hits across struck targets):**
   - `2026-08-15-02.48.55` (`Murmandamus`, level 60, `Lichfrost 501978` mean `1151.0`): `N = 1: 191.6 (n = 62)`, `N = 2: 138.9 (n = 46, 72.5%)`, `N = 3: 119.0 (n = 6, 62.1%)`, `N = 4: 112.1 (n = 27, 58.5%)`, `N = 5: 110.2 (n = 29, 57.5%)`.
   - `2026-08-20-00.38.40` (`Kashmyyr`/`Sinistrose`, `Lichfrost 501975` mean `525.0`/`512.4`): `N = 1: 73.6 (n = 285)`, `N = 2: 57.2 (n = 84)`, `N = 3: 50.6 (n = 133)`, `N = 4: 47.2 (n = 55)`, `N = 5: 46.4 (n = 1282)`.
   - `2026-08-19-22.51.36` (`Sinistrose`): `N = 1: 61.2 (n = 180)`, `N = 2: 43.8 (n = 112)`, `N = 3: 41.2 (n = 113)`, `N = 4: 37.8 (n = 114)`, `N = 5: 36.0 (n = 660)`, with identical values across targets inside each pulse (e.g., `[39, 39, 39, 39, 39]`).
4. **DBC & creature templates:**
   - All 31 Necromancer summon entries in `NecromancerSummons` already define `BaseAttackTime = 2000` and `RangeAttackTime = 2000` in `data/sql/updates/pending_db_world/rev_20260909_01_necromancer_completion.sql`.
   - Both `505229` and `801411` already bind `spell_ascension_necromancer_command_area` in `data/sql/updates/pending_db_world/rev_20261121_11573_coa_necromancer_command_area_shade.sql`.

## Considered options

1. **Apply legacy DBC aura `525070` (`+200` flat damage done):** rejected — it does not scale down at levels 20–59, under-shoots level 60, risks bleeding `MiscValue 127` into non-melee damage, and sibling `525046` does not match Abomination live swings.
2. **Scoped Necromancer + Felsworn fixes without engine edits (chosen):**
   - Replace `SetAttackTime` in `Scale()` with reversible `ApplyAttackTimePercentMod` guarded on `speed != inheritedSpeed`.
   - Add `DamageWeight(entry, cost)` returning `4.5f` for Decaying Colossus (`50115`) and `max(1, cost)` otherwise, applied to Attack Power and base weapon damage only (keeping `weight` for Intellect, Mana, and `805015` spell power).
   - Inside `spell_ascension_necromancer_command_area::ScaleAreaSplit()` (`OnHit`), read `GetSpell()->GetUniqueTargetInfo()->size()` (which is populated **after** `Reach` and **after** `RandomResize` enforces `MaxAffectedTargets = 5` on `801411`) and multiply `GetHitDamage()` by `(id == 505229 ? 2.0f : 1.0f) * (0.5f + 0.5f / count)` (and `* 10.0f / count` when `count > 10`).
   - Apply the same `(0.5f + 0.5f / count)` split (and `10.0f / count` above 10 targets) to Felsworn `Carve` (`800206` / `803715`) in [Felsworn ADR 0036](../felsworn/0036-carve-uniform-target-count-split.md).

## Owner rulings (2026-12-19)

- Decaying Colossus / `Command: Bone Smash` / minion haste inheritance: approved (`"Ok, on go fix tout ça alors"`).
- Extend `SpellCustomAttr.dbc` `f4 = 0x80000000` `(0.5 + 0.5 / N)` split to both `Bonestorm` (`801411`) and Felsworn `Carve` (`800206` / `803715`): approved (`"ok, on applique pour les deux classes"`), superseding Felsworn O-37 / ADR `0031` for `Carve` only.

## Decision

- `src/server/coa/AscensionNecromancerSummons.cpp`:
  - Add `DamageWeight(uint32 entry, uint8 cost)` and `AttackTimeModPct(float speed)`.
  - Use `damageWeight` for `UNIT_MOD_ATTACK_POWER`, `UNIT_MOD_ATTACK_POWER_RANGED`, and `SetBaseWeaponDamage` in `Scale()`.
  - Replace `SetAttackTime(BASE_ATTACK/RANGED_ATTACK, uint32(2000 * speed))` with reversible `ApplyAttackTimePercentMod` calls guarded by `speed != inheritedSpeed`.
  - In `spell_ascension_necromancer_command_area`, register `OnHit` (`ScaleAreaSplit`) for `505229` and `801411` using post-cap `GetSpell()->GetUniqueTargetInfo()->size()`.
- `apps/coa-gameplay-test/conformance/classes/necromancer.json` & `necromancer_clauses.json` & `snapshots/necromancer.json`:
  - Update `500989` `weapon_plus` (`Raise: Decaying Colossus (Bone Smash over swing)`) to `expected: 2.0`, `strike_flat: 200` (keeping `strike_flat_armor: true`), and update `observe_source` / clause reason on `500989` and `804360` `haste`.
  - All existing `805032` `Bonestorm` conformance checks hit `N = 1`, where `(0.5 + 0.5 / 1) = 1.0`, so they remain unchanged.
- `apps/coa-gameplay-test/scenarios/necromancer-decaying-colossus-bone-smash-scaling.json`:
  - Regression scenario covering `4.5x` Colossus vs Greater Skeletal Warrior AP/weapon scaling, attack-time haste invariance and restoration under Icy Veins (`12472`), and `Command: Bone Smash` (`505229`) scaling across `N = 1, 2, 12` targets (including the `10 / 12` soft cap).
- `apps/coa-gameplay-test/scenarios/necromancer-bonestorm-target-count-split.json`:
  - Regression scenario covering `Bonestorm` (`801411`) uniform `(0.5 + 0.5 / N)` scaling across `N = 1, 2, 5` and post-cap `N = 7` (capped at `5` targets by `MaxAffectedTargets = 5`).

## Consequences

- `UNIT_FIELD_BASEATTACKTIME` still tracks `2000 * speed` (preserving `804360 behaviour_metric_delta haste`), while `GetAttackTime()` remains `2000` and `Creature::GetAPMultiplier()` remains `2.0f` under owner spell haste.
- On a single dummy (`N = 1`), `Command: Bone Smash` deals `2.0 * (Weapon Damage + 100)` pre-armor and `Bonestorm` deals `1.0 * (30 + 0.4 * SP)` pre-armor; both taper smoothly via `(0.5 + 0.5 / N)` on multi-target pulls, with `505229` soft-capping at `10 / N` above 10 targets and `801411` using the post-cap target count (`<= 5`).
- The companion Felsworn `Carve` (`800206` / `803715`) change lives in [Felsworn ADR 0036](../felsworn/0036-carve-uniform-target-count-split.md).
