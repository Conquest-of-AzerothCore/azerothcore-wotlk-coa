# 0087. Animation Necromancer live parity: Study of Death, Plague Horde, Zombie Plague, and Icecrown Scriptures

- Status: accepted (amends [0085](0085-study-of-death-reduces-unholy-frenzy-on-a-35-percent-proc.md) and [0013](0013-plague-horde-is-cast-by-the-minion-on-itself.md))
- Date: 2026-12-19

## Context

After PR `#16166` (`7a28609a16`) and PR `#16392` (`f2f46ac858`), Rexxar combat logs (`Nazarik` fights `40173`, `40181`, `40183` on 2026-12-19) and pre-`#16166` Scarlet Monastery logs (`Emc8JuZiz4Ws`, fight `36340`) still showed Animation Necromancer DPS far above live Ascension logs (`coa-log-history`, May–August 2026). Four remaining live-parity discrepancies accounted for the runaway output:

1. **`Study of Death` (`704721`) Abomination / Decaying Colossus CDR bonus applied to every minion's hits.** `AscensionNecromancerEvents.cpp` reduced `Unholy Frenzy` (`805029`) by `500 + 1000 * Count(player, {50068, 50115})` ms on every eligible Physical/Frost minion proc. Even at the 35% proc rate from [ADR 0085](0085-study-of-death-reduces-unholy-frenzy-on-a-35-percent-proc.md), two active Abominations or Decaying Colossi gave every Greater Zombie hit `0.35 * 2.5 s = 0.875 s` average CDR, resetting `Unholy Frenzy` faster than the 15 s Greater Zombie lifetime.
2. **`Plague Horde` (`802986`) rolled per target hit on AoE minion spells.** `aura_ascension_necromancer_event::Proc` rolled 10% on every target hit of `Command: Skeletal Warriors` (`570042`), `Foul Invocation` (`520891`), `Command: Bone Smash` (`505229`), and `Bonestorm` (`801411`). On fight `40183` (16.4 s, 23 mobs), a single Greater Skeletal Warrior procced `807653` three times within 1 ms and produced 80 procs in 16.4 s.
3. **`Zombie Plague` (`504022`) scaled with full owner spell power identically on every minion.** `necromancer_scaling::ModifySpellEffectBaseValue` read the owner's full spell power for every minion (`Greater Zombie`, `Zombie`, `Greater Skeletal Warrior`, `Tomb King`, `Plaguefather`, `Tombstone`), ignoring the minion's own inherited spell power (`805015`). On Rexxar, every minion dealt ~192–204 non-crit `Zombie Plague`.
4. **`Icecrown Scriptures` (`300234` / `301325`) applied to minion hits.** `Factor()` applied the `+4%` / `+8%` vs Humanoid/Undead multiplier regardless of whether `attacker == player`, boosting `Nazarik`'s minion `Zombie Plague` from `189` (Beast) to `204` (Humanoid).

## Live evidence

1. **`Study of Death` (`704721`) with Abominations / Decaying Colossi (`coa-log-history`):**
   - Without an Abomination/Colossus (`Sinistrose` L253, `Kashmyyr` L252, `Saltyloads` L180): `0.35 * 0.5 s = 0.175 s/hit` matches the tightest intervals (`Sinistrose` L253 `#3`: `dt = 54.09 s`, `377` hits, `0.175 s/hit`; `Kashmyyr` L252 `#17`: `dt = 19.73 s`, `505` hits).
   - With active Decaying Colossi (`Anthat` L269 dummy, `Poxy` L166, `Saltyloads` L166/L167, 28 intervals):
     - `Anthat` L269 (2 Colossi active continuously): `dt = 57.02 s`, `608` Physical/Frost hits (`125` Colossus). Current code predicts `532.0 s` CDR (~11 s reset); scoping `+1000 ms` to Colossus/Abomination hits yields `150.1 s` (base `106.4 s`).
     - `Poxy` L166 (1–2 Colossi active): shortest intervals `dt = 40.32 s` (`534` hits, `28` Colossus), `40.63 s` (`617` hits, `62` Colossus), `42.19 s` (`569` hits, `47` Colossus), `42.55 s` (`520` hits, `29` Colossus), `44.90 s` (`344` hits, `28` Colossus). Current code predicts `180–540 s` CDR on every interval, while scoping `+1000 ms` to Colossus/Abomination hits matches all intervals (`Poxy` L166 `#6`: `dt = 44.90 s`, `need = 75.1 s`, `base = 60.2 s`, `colOnly = 70.0 s`).
2. **`Plague Horde` (`802986`) per-cast AoE roll (`coa-log-history`):**
   - Across >15,000 AoE minion casts (`5,250` `807653` procs), `0` multi-procs occurred within a single AoE cast (`min dt` per minion `80–97 ms`, matching the live batch tick).
   - Isolated per-cast proc rates: melee `8.15%–10.24%`, `Skeletal Arrow` (`800609`) `7.83%–8.08%`, `Command: Skeletal Warriors` (`570042`) `7.0%–8.4%` at 1 target and `9.7%–12.6%` at 2–4 targets, `Foul Invocation` (`520891`) `6.4%–7.6%` at 1 target and `9.09%–15.79%` at 10+ targets (`multi = 0`).
3. **`Zombie Plague` (`504022`) and `Foul Invocation` (`520891`) per-minion scaling (`coa-log-history`):**
   - Unresisted non-critical `Zombie Plague` modal values scale strongly by minion type inside the same fight and player gear level, matching the same ordering seen on `Foul Invocation` (`520891`):
     - `Sinistrose` L257 (BRD): `Tombstone 71`, `Spellbound Champion 71`, `Gravebound Champion 81`, `Greater Zombie 84`, `Skeletal Archer 93`, `Zombie 95`, `Greater Skeletal Warrior 99`, `Tomb King 117`, `Plaguefather 124`.
     - `Kashmyyr` L257 (BRD): `Greater Zombie 84`, `Zombie 95`, `Skeletal Archer 103`, `Greater Skeletal Warrior 104`, `Tomb King 117`, `Plaguefather 124`.
     - `Saltyloads` L180 (MC): `Tombstone 71`, `Greater Zombie 90`, `Skeletal Archer 102`, `Zombie 106`, `Greater Skeletal Warrior 120`, `Tomb King 136`, `Plaguefather 145`.
     - `Anthat` L269 (Target Dummy): `Greater Zombie 101`, `Zombie 112`, `Decaying Colossus 157`.
     - `Murmandamus` L162 (SFK): `Tombstone 71`, `Zombie 71`, `Ghoul 93`, `Skeletal Archer 93`, `Bone Wraith 109`, `Bone Construct 119`, `Plaguefather 126`.
     - `Foxykinz` L235 (UBRS): `Tombstone 71`, `Spellbound Champion 71`, `Ghoul 90`, `Skeletal Archer 90`, `Zombie 90`, `Bone Wraith 100`, `Frost Wyrm 108`, `Plaguefather 111`.
   - `Tombstone` stayed flat at `71` regardless of owner spell power across logs (L159, L162, L164, L180, L183, L234, L235, L253, L255, L257).
4. **`Icecrown Scriptures` (`300234` / `301325`) owner-only (`coa-log-history`):**
   - `Tombstone` `Zombie Plague` (`504022`) stayed at `71` on both Humanoids (`Anvilrage Guardsman/Footman`, L257) and non-Humanoids (`Bloodhound`, L257; `Flame Imp`, L180).

## Owner ruling (2026-12-19)

Align Animation Necromancer with live Ascension behavior (`"ouais go, ou se cale sur ce que faisait ascension live"`).

## Decision

- `src/server/coa/AscensionNecromancerEvents.cpp`:
  - Gate `Plague Horde` (`802986`) on `Spell::TryMarkScriptEventHandled(PLAGUE_HORDE_ROLL_EVENT)` (bit `15` of per-cast `Spell::m_scriptEventMask`) so each minion spell cast rolls at most once across all targets while melee swings (`procSpell == nullptr`) still roll per hit.
  - Scope `Study of Death` (`704721`)'s `+1000 ms` bonus to procs whose `actor` is an Abomination (`50068`) or Decaying Colossus (`50115`), instead of adding `1000 * Count(player, {50068, 50115})` to every minion's proc.
- `src/server/coa/AscensionNecromancerSummons.cpp`:
  - Add `SpellPowerWeight(entry, cost)` for `805015` `EFFECT_1` inheritance (`0.0f` for Tombstone `542064` and Champions `500482/500483/500484`; `0.55f` Greater Zombie `503032`; `1.0f` Lesser Zombie `503030`, Zombie `503031`, Skeletal Archer `50076`; `1.45f` Greater Skeletal Warrior `51065`; `1.5f` Bone Wraith `50309`; `1.9f` Tomb King `50320`, Lich/Risen `51275`; `2.15f` Plaguefather `50385`, Frost Wyrm `50177`; `max(1, cost)` default preserving Ghoul `50073`, Abomination `50068`, Decaying Colossus `50115`, Crypt Fiend `50067`, Skeletal Mage `50075/50323`, Banshee `500650`).
- `src/server/coa/AscensionNecromancerContracts.cpp`:
  - Pass `bool own` (`attacker == player`) to `Factor()` and restrict `Icecrown Scriptures` (`300234` / `301325`) to `own` hits only.
  - In `necromancer_scaling::ModifySpellEffectBaseValue`, for `504022` when `caster != player`, read the casting minion's own `SPELL_AURA_MOD_DAMAGE_DONE` + `SPELL_AURA_ASCENSION_MOD_SPELL_POWER_FLAT` modifiers via `GetTotalAuraModifierByMiscMask` instead of the owner's full spell power.
- `apps/coa-gameplay-test/conformance/classes/necromancer.json`, `necromancer_clauses.json`, `snapshots/necromancer.json`:
  - Update `704721` `observe_source` entries for the Abomination/Colossus-only bonus (`gate_wait_ms: 150000` kept on `triggers[15]`).
  - Set `multiplier: 1.0295` on `802986 script_hit 504022 zombie_plague` (`78.008 + 2.3 = 80.308` at 117 INT / 0 owner SP -> 23 Ghoul SP) and `multiplier: 0.9352` on `802986 script_hit 504022 zombie_plague_sp` (`78.008 + 4.3 = 82.308` at 117 INT / +100 owner SP -> 43 Ghoul SP).
- `apps/coa-gameplay-test/scenarios/necromancer-animation-live-parity-2.json`:
  - Regression scenario covering `Study of Death` Abomination scoping, `Plague Horde` per-cast AoE deduplication, `Zombie Plague` minion-inherited SP differentiation, and `Icecrown Scriptures` owner-only behavior.

## Consequences

- `Study of Death` (`704721`) no longer creates a self-sustaining infinite `Unholy Frenzy` / `Greater Zombie` loop when an Abomination or Decaying Colossus is active.
- `Plague Horde` (`802986`) procs once per AoE minion cast at 10% instead of multiplying by pack size.
- `Zombie Plague` (`504022`) scales per minion via `805015` without double-applying full owner spell power or `Icecrown Scriptures` (`300234` / `301325`).
- `Command: Abomination` (`504868 -> 504022 + 505223`) keeps its command execution path and one-time `Expel Plague` (`505223`) flat addition unchanged (covered by `necromancer-abomination-command-scaling-10393.json` and `necromancer-abomination-command-8199.json`), while its underlying minion-cast `Zombie Plague` (`504022`) now reads the Abomination's inherited `805015` spell power (`0.6x` of owner Intellect + SP) like every other minion's `504022` cast.
