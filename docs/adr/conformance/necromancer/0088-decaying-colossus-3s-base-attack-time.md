# 0088. Decaying Colossus 3000 ms base attack time and Unholy Frenzy haste audit

- Status: accepted (amends [0086](0086-bone-smash-target-split-and-colossus-scaling.md))
- Date: 2026-12-20

## Context

After PR `#16392` (`f2f46ac858`, [ADR 0086](0086-bone-smash-target-split-and-colossus-scaling.md)) and PR `#16443` (`36d6bdcded`, [ADR 0087](0087-animation-study-of-death-plague-horde-and-zombie-plague-parity.md)), Rexxar combat log `UJy5LKwtTokn` fight `42562` (`Vies` on *The Abominable Greench*, 2026-12-20, server rev `c7c5d69d1f` before `#16443`) still showed `Vies`'s two `Decaying Colossi` (`50115`) dealing `5,208 DPS` (`4,047,697` damage over `777.2 s`).

Two hypotheses were checked against the code and archived Ascension live combat logs (`coa-log-history`):

1. **`Decaying Colossus` (`50115`) swung at `2000 ms` base instead of `3000 ms`.** `creature_template` `50115` in `data/sql/updates/pending_db_world/rev_20260909_01_necromancer_completion.sql:460` sets `BaseAttackTime = 2000`, so `Vies`'s Colossi swung at the same interval as `Greater Zombies` (`~1093 ms` without `Unholy Frenzy`, `~670 ms` with it). That inflated Colossus melee swings, `Chomp` (`707284`) crit procs, `Putrid Claws` (`570050`), and future `Study of Death` (`704721`) procs by `1.5x` even after `#16443`.
2. **`Unholy Frenzy` (`805029`) haste stacking audit (no defect).** `SPELL_EFFECT_ASCENSION_APPLY_AURA_TO_SUMMONS` (`190`) in `src/server/game/Spells/Auras/SpellAuras.cpp:3038-3057` iterates only `owner->m_Controlled` (never `owner`), so `805029`'s Effect 2 (`SPELL_AURA_HASTE_SPELLS`, `+30%`) is never placed on the player and is not re-inherited via `Scale()`. Conformance check `805029 Unholy Frenzy (melee haste)` already verifies `2000 ms -> 1538.46 ms` (`2000 / 1.30`). The `1093 ms -> 670 ms` (`1.63x`) jump on `Vies` matches `5` active `Skeletal Archers` (`Scourge Disciple` `531126`, `+25%` spell haste) multiplying with `Unholy Frenzy` (`+30%`): `1.25 * 1.30 = 1.625` (`1093 / 1.625 = 672.6 ms`). The `1992 ms -> 1332 ms` (`1.50x`) jump on *Anthat* in live log `2026-08-31-18.59.52` matches `3` `Skeletal Archers` (`+15%`) × `Unholy Frenzy` (`+30%`) = `1.495x` (`1992 / 1.495 = 1332 ms`).

## Live evidence

1. **`2026-08-31-18.59.52 WoWCombatLog.txt` (`L541`, *Anthat*, Dynamic Training Dummy, no raid buffs):**
   - `Decaying Colossus` `MF=0, UF=False`: `n = 8`, `min = 2302 ms`, median `2903 ms`, `p90 = 2915 ms` (`~3000 ms` base with ~3.3% owner haste).
   - `Decaying Colossus` `MF=5, UF=False`: `n = 141`, median `1992 ms` (`p90 = 2028 ms`) vs `Zombie` `MF=5, UF=False` `n = 1060`, median `1203 ms`.
   - `Decaying Colossus` `MF=5, UF=True`: `n = 31`, `min = 1240 ms`, median `1332 ms` vs `Greater Zombie` `MF=5, UF=True` `n = 152`, median `850 ms`, and `Zombie` `MF=5, UF=True` `n = 210`, median `833 ms`.
2. **`2026-08-15-03.36.09 WoWCombatLog.txt` (`L345`) and `2026-08-15-04.35.58 WoWCombatLog.txt` (`L348`, *Saltyloads*, raid):**
   - `L345`: `Decaying Colossus` `noUF` median `1698 ms` (`n = 128`) / `UF` `1121 ms` (`n = 74`) vs `Greater Skeletal Warrior` `noUF` `994 ms` (`n = 2225`) / `UF` `707 ms` (`n = 1433`).
   - `L348`: `Decaying Colossus` `noUF` median `1615 ms` (`n = 209`) / `UF` `1184 ms` (`n = 67`) vs `Greater Skeletal Warrior` `noUF` `1002 ms` (`n = 2379`) / `UF` `709 ms` (`n = 795`).
3. **`2026-07-29` (`L153`):**
   - `Decaying Colossus` `noUF` median `2532 ms` (`n = 157`) vs `Zombie` `noUF` `1606 ms` (`n = 149`), ratio `1.58x`.

## Owner ruling (2026-12-20)

Fix `Decaying Colossus` (`50115`) base attack time to `3000 ms` while keeping per-hit damage unchanged and audit `Unholy Frenzy` (`805029`) double-dipping (`"ouais go"`).

## Decision

- `src/server/coa/AscensionNecromancerSummons.cpp`:
  - In `npc_ascension_necromancer::IsSummonedBy`, immediately after `me->AddAura(805015, me);` and before `Scale(player, me, _cost, _inheritedSpeed);`, set `BASE_ATTACK`, `OFF_ATTACK`, and `RANGED_ATTACK` attack times to `3000` ms when `me->GetEntry() == 50115`. Doing this in C++ avoids touching `creature_template` SQL and keeps `GetAttackTime()` and `Unit::GetAPMultiplier()` authoritative.
  - Remove `DamageWeight(uint32 entry, uint8 cost)` (which returned `4.5f` for `50115` to compensate for `2000 ms`) and use `weight = float(std::max<uint8>(1, cost))` for `UNIT_MOD_ATTACK_POWER`, `UNIT_MOD_ATTACK_POWER_RANGED`, and `SetBaseWeaponDamage` in `Scale()`.
  - Leave `Unholy Frenzy` (`805029`) unchanged (no double-dip).
- `apps/coa-gameplay-test/scenarios/necromancer-decaying-colossus-bone-smash-scaling.json`:
  - Assert Colossus AP is `3.0x` Greater Skeletal Warrior (`51065`) while minimum weapon damage stays `4.5x` (`3.0 * 3.0 / (1.0 * 2.0)`).
  - Assert Colossus attack time scales `3000 -> ~2500 -> 3000 ms` under `Icy Veins` (`12472`) while weapon damage remains invariant (`1.0x`), and keep all `Command: Bone Smash` (`505229`) assertions unchanged.
- `apps/coa-gameplay-test/conformance/classes/necromancer.json` & `snapshots/necromancer.json`:
  - Update `triggers[2]` (`Chomp` `707283` on `50115`) `swing_ms` to `3000` and `swing_source` to cite `IsSummonedBy` / ADR 0088.
  - Update `804360 Necromancy (haste)` `observe_source` to remove the removed `damageWeight` reference and note `3000 ms` for `50115` vs `2000 ms` for other minions.

## Consequences

- `Creature::CalculateMinMaxDamage` multiplies both base weapon damage and `AP / 14.0f` by `GetAPMultiplier(BASE_ATTACK, false) = GetAttackTime(BASE_ATTACK) / 1000.0f`. Moving `50115` from `(weight 4.5, 2000 ms)` to `(weight 3.0, 3000 ms)` preserves `3.0 * 3.0 = 9.0 == 4.5 * 2.0`: per-hit melee min/max damage and `Command: Bone Smash` (`505229`) hits remain bit-identical to [ADR 0086](0086-bone-smash-target-split-and-colossus-scaling.md).
- No `50115` spell reads Attack Power directly (`Chomp` `707284` uses `1.125 * SP`, `Zombie Plague` `504022` uses `SpellPowerWeight`).
- `Decaying Colossus` melee swing rate, `Chomp` crit proc rate, `Putrid Claws` rate, and `Study of Death` proc rate now match the live `3000 ms` baseline (33% fewer swings than at `2000 ms`).
- Observations not modified here: `Abomination` (`50068`) also shows ~`3000 ms`-class swing intervals in live logs, and `Greater Zombie` (`503032`) plain melee hits on live measure `~0.58-0.60x` of `Zombie`.
