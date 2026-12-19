# 0037. Shadowhunting Witch Doctor live-parity fixes

- Status: accepted
- Date: 2026-12-19

## Context

An audit of Shadowhunting Witch Doctor against archived live Ascension combat logs (`2026-08-01`..`2026-08-30`),
our server combat logs (`coa-logs`), `Spell.dbc`, and `src/server/coa/AscensionWitchDoctor*.cpp` confirmed that base
coefficients match or exceed live ratios, but six mechanical gaps reduced single-target, cleave, AoE, and cooldown
DPS:

1. **Spirit Eclipse Explosion (`802712`)** excluded the primary target (`enemy != GetTarget()`), losing roughly
   63–70% of Spirit Eclipse single-target damage and rendering `Bwonsamdi's Edge` (`712435`, `+40%`) ineffective on
   single-target bosses. Live logs show `802712` hits the primary target on every tick, capped at 5 total targets per
   tick (`Erlaucht` fight `3036`: 10/10 primary hits; `Gsusvoodoo` `1530`: 32/32 primary ticks, max 5 targets/tick;
   `Yuha` `2834`/`2842`: 22/22 primary ticks, max 5 targets/tick).
2. **Call of Sseratus (`681222` / `572899`) and Serpent/Viper Ward initial attack**:
   - Across 15/15 live fights (`Kazrathun`, `Yuha`, `Erlaucht`, `Gsusvoodoo`, `Veaudoo`, `Trollkarl`, and others),
     `681222` (`DurationIndex = 584` = 800 ms, `EffectAmplitude = 199 ms`, `MaxAffectedTargets = 5`) summoned
     exactly 5 Serpent Wards base and 7 with `Serpent Handler` (`705939`), rather than the 4/6 text in `Spell.dbc`.
   - On live (`Kazrathun` `960`: `500960` ward fired `500156` at `+98 ms`), Serpent Wards fire their first attack
     immediately on spawn (8 attacks in 15 s for `572899`, 5 attacks in 10 s for `504777`), whereas `IsSummonedBy`
     initialized `_timer = WardAttackInterval()` (2000 ms), losing one full attack per ward.
3. **Bwonsamdi's Gift (`707650`) on Mimic Ward (`707162`)**: `OnSpellCalculatedTarget` returned early when
   `player != spell->GetCaster()`, skipping the `+2%` per Spirit (`+10%` at 5 Spirits) `Spirit Volley` bonus on all
   three Mimic Wards (`Wd Forty` fight `38933`: player mean `2,316.6` vs Mimic Wards `2,116.6` / `2,131.3` /
   `2,111.6`, whereas live logs show identical player and Mimic Ward `Spirit Volley` damage).
4. **Spirit Volley (`504582`) target count**: Tooltip states *"to them and up to 3 enemies within 8 yds"*
   (`MaxAffectedTargets = 3`, `TargetA = 6`, `TargetB = 16`). Because `TargetB` searches all enemies including the
   primary target before trimming to 3, solo casts hit only 3 total targets most of the time on 4+ target packs.
   Live `Veaudoo` `2206` confirms 4 distinct targets hit by one solo cast.
5. **Shadowflare (`501146` vs `802704`) AoE cap**: Live `501146` fires individual `802704` missiles with no
   10-target AoE cap (`Yuha` `2834`: 28–29 targets hit for `731–737` mean non-crit vs `775–840` on 5–6 targets).
   `ApplyContracts` replaces `501146`'s effect with direct `SPELL_EFFECT_SCHOOL_DAMAGE` on `TargetA = 16`, hitting
   `Spell.cpp`'s `damage * 10 / targetAmount` cap above 10 targets.
6. **Hexfire Mass (`807450`)**: Tooltip states *"Damage dealt by Hex of Malice now has a 30% chance to summon a
   Serpent Ward... Can only occur once every 3 sec."* Live (`Erlaucht` `3091`, `18:52:02.862`) procs on direct
   `Hex of Malice` damage as well as periodic ticks, whereas `spell_proc` used `ProcFlags = 262144`
   (`DONE_PERIODIC` only) and `aura_ascension_witch_doctor_event::Check` required `periodic`.

## Decision

Owner ruling (2026-12-19):

- **Spirit Eclipse Explosion (`802712`)** (live > tooltip): hit the primary target first if valid, then up to 4 other
  nearby enemies within `Radius(802712)` (cap 5 total). Stream `coa_client_spell_description` for all 7 Spirit
  Eclipse ranks (`801607`, `811111`–`811115`, `811117`) changing *"to other nearby enemies within $802712a1 yds of
  the target."* to *"to the target and nearby enemies within $802712a1 yds."*
- **Call of Sseratus (`681222` / `572899`)** (live > tooltip): summon `5 + (SerpentHandler ? 2 : 0)` Serpent Wards
  and stream `coa_client_spell_description` for `681222` updating *"Summon 4"* to *"Summon 5"*. Remove the initial
  `_timer = WardAttackInterval()` delay in `npc_ascension_witch_doctor::IsSummonedBy` so Serpent, Mass Serpent, and
  Viper Wards attack immediately on spawn, resetting `_timer = 200` when out of combat or without a valid target.
- **Bwonsamdi's Gift (`707650`) on Mimic Ward (`707162`)**: apply the `1.0f + Spirits(player) * 0.02f` `Spirit Volley`
  multiplier when `spell->GetCaster()` is the player or their `NpcMimic` (`300659`) ward.
- **Spirit Volley (`504582`)**: bind `spell_ascension_witch_doctor_spirit_volley` removing `GetExplTargetUnit()` from
  `EFFECT_0` `TARGET_UNIT_DEST_AREA_ENEMY` so `MaxAffectedTargets = 3` selects up to 3 additional enemies beside the
  primary target (4 total).
- **Shadowflare (`501146` / family bit `4`)**: in `OnSpellCalculatedTarget`, when `spell->GetUniqueTargetInfo()->size() > 10`
  and `hit.damage > 0`, recompute the hit without `Spell.cpp`'s `10 / targetAmount` division while retaining
  `SpellDamageBonusDone`, `SpellDamageBonusTaken`, `CalculateAOEDamageReduction`, and `DarkEffigy`.
- **Hexfire Mass (`807450`)**: update `spell_proc` `ProcFlags` to `327680` (`PROC_FLAG_DONE_SPELL_MAGIC_DMG_CLASS_NEG |
  PROC_FLAG_DONE_PERIODIC`, keeping `Chance = 0` so DBC `ProcChance = 30` applies) and allow direct and periodic
  `Hex of Malice` damage in `aura_ascension_witch_doctor_event::Check`.

## Consequences

- Updates `data/sql/updates/pending_db_world/rev_20261219_00_witch_doctor_shadowhunting_parity.sql`.
- Updates `apps/coa-gameplay-test/conformance/classes/witch_doctor.json` (adding `811117 splash_primary`; updating
  `681222 wards`/`wards_last`, `705939 wards`, `500960 focus_primary`/`focus_control`, `802262`/`803846 voodoo_targets`,
  `807450 ward`/`ward_lifetime`/`ward_rate`), `witch_doctor_clauses.json` (with `text_source` ledger entries on `681222`
  and `811117`), and `snapshots/witch_doctor.json`.
- Updates `apps/coa-gameplay-test/scenarios/witchdoctor-call-of-sseratus-true-spirit.json` (5/7 wards, 5 True Spirit
  stacks, `+30%` modifier) and adds `apps/coa-gameplay-test/scenarios/witch-doctor-shadowhunting-parity.json`.
- Keeps changes scoped to `src/server/coa/AscensionWitchDoctor*.cpp` (no shared engine changes in `src/server/game/`).
