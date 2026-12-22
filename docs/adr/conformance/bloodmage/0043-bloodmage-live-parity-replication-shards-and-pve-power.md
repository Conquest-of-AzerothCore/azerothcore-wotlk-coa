# 0043. Bloodmage live parity: Vampyr's Kiss replication filter, periodic Blood Shards, Inhumane/Bloodchaser scaling, and resolved-copy PvE Power / target-modifier immunity

- Status: accepted
- Date: 2026-12-20

## Context

Comparing Rexxar combat logs (`coa-logs`) against archived Ascension live combat logs (`coa-log-history`, May-September 2026) and server `Spell.dbc` exposed six Bloodmage live-parity defects across Fleshweaver, Accursed, and Sanguine:

1. **Vampyr's Kiss replication (`504785`) over-triggered and double-dipped PvE Power (`AscensionBloodmageSecondary.cpp`)**:
   - `bloodmage_kiss_periodic::OnPeriodicDamageResult` ignored `attacker` and `spellInfo`, replicating every raid member's periodic ticks, `Vampyr's Kiss` itself, Physical bleeds, and AoE Shadow DoTs. On Rexxar Setis (`36630`), healer `Anastriana Nightchanter` dealt 426,917 damage (1,442 hits, max 20,167) from `504785` alone.
   - Across 10 Ascension live logs (858 hits in logs 1, 56, 85, 86, 88, 92, 177, 179, 180, and 269): 0 procs originated from other players, 0/554 from `Vampyr's Kiss` (`504276..504281`) itself, 0/1,726+ from Physical `Mortal Wounds` (`504291`), and 0/609 from AoE Shadow `Crimson Tide` (`504134`). All matched procs came from the Bloodmage's own single-target Shadow DoTs (`Taldaram's Torment` `800772..802580` and `Sanguine Essence` `681399`).
   - `bloodmage_secondary_contracts` set `AscensionInheritsResolvedAmount = true` on `504785` without `AscensionInheritsPowerScaling = true`, so `AscensionPvePower.cpp` still applied PvE Power to player-cast `504785`.

2. **Reave Shadow copies (`805612`, `802883`, `802884`) double-dipped PvE Power (`AscensionBloodmageSecondary.cpp`)**:
   - On Ascension live (`Graf`, log 217, Baron Geddon), `802883` and `805612` matched `802469` at exact `1.000x` (`113,085 / 113,085 / 113,085`).
   - On Rexxar (`Aldus` Setis `40786`, `Shoko` Setis `36630`), missing `AscensionInheritsPowerScaling = true` inflated copies to `1.228x-1.2475x` of `802469`.

3. **Cardiac Arrest (`806946`) double-dipped target damage-taken modifiers and PvE Power (`AscensionBloodmageTalents.cpp`)**:
   - `806946` lacked `AscensionInheritsResolvedAmount`, `AscensionInheritsPowerScaling`, `SPELL_ATTR2_CANT_CRIT`, `SPELL_ATTR3_IGNORE_CASTER_MODIFIERS | SPELL_ATTR3_SUPPRESS_CASTER_PROCS`, `SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS`, and zeroed `BonusMultiplier`, inflating total `806946` damage to 75-80% of `Valanar's Vengeance` (`303,058` on Setis `40786`, `1,008,972` on Azuregos `36339`).
   - Ascension live (`Graf`, logs 101-103) shows 0 crits and no caster/target/PvE-power double-dipping; Bloodmage keeps `CardiacArrestDamagePercent = 50` per tooltip and existing conformance contracts (`bloodmage-cardiac-arrest-3658.json`).

4. **Vampiric Feast (`804934`, triggered by Transgression `801076`) double-dipped target damage-taken modifiers and PvE Power (`AscensionBloodmageTalents.cpp`)**:
   - On Ascension live (`Graf`, log 101, 172/172 unresisted; `Catamenia`, log 102, 69/69 unresisted; `Catamenia`, log 49, 12/16 unresisted exact plus 4/16 10%-resisted where `damage + resisted == floor(hit * 20 / 100)`), `804934` dealt exact `floor(hit * 20 / 100)` damage and exact 50% heal. On Rexxar (`Valithramir`, `Crazyperson`), missing resolved-amount and power-scaling flags inflated `804934` to 27.7-31.4%. `Torture` (`504071`) stays intact because it runs inside `ModifyHealReceivedFor`.
   - `Sanguine Essence` (`681399` damage / `680693` heal) also set `AscensionInheritsResolvedAmount = true` without `AscensionInheritsPowerScaling = true`; on Ascension live (`Buttblood`, log 180), `681399` ticked for `212` off an `848` `Bloodbolt` (`212 / 848 = 0.2500` exact, zero PvE Power double-dip).

5. **Blood Shards (`804849`) failed to generate shards on periodic Shadow damage (`AscensionBloodmageBloodShards.cpp`, `pending_db_world/rev_1797721975612362386.sql`)**:
   - `bloodmage_blood_shards` hooked only `ALLSPELLHOOK_ON_HIT_RESULT`. On Ascension live (`Graf`, log 217, Baron Geddon single-target), `802580 Taldaram's Torment` ticks generated 1 shard on hit and 2 shards on crit (323 shards launched on Baron Geddon ST vs 16-44 on Rexxar Setis).

6. **Inhumane (`807488`) and Bloodchaser (`523721`) launched 3x over-scaled Blood Shards (`AscensionBloodmageBloodShards.cpp`)**:
   - On Ascension live (`Graf` and `Buttblood`, log 217, MC raid gear), `Veinburst` shards (290-308 non-crit), `Inhumane` shards (309-324 non-crit), and `Bloodchaser` shards (334-345 non-crit) all scaled identically with `{0.05 AP, 0.10 SP}`.
   - On Rexxar (`Shoko` and `Aldus`, pre-raid ilvl 56 gear), `EMPOWERED_SHARD = {0.15 AP, 0.35 SP}` inflated `Inhumane` shards to 680-1,127 non-crit (3.03x-3.3x `BASIC_SHARD`).

## Options

1. Fix `AscensionPvePower.cpp` globally to skip PvE Power whenever `AscensionInheritsResolvedAmount` is set. Rejected for this fix batch to keep changes strictly scoped to Bloodmage files without triggering a cross-class conformance rerun.
2. Fix all six defects inside Bloodmage-owned files (`AscensionBloodmageSecondary.cpp`, `AscensionBloodmageTalents.cpp`, `AscensionBloodmageBloodShards.cpp`, and one `pending_db_world` SQL migration). Chosen.

## Decision

- Restrict `bloodmage_kiss_periodic::OnPeriodicDamageResult` to the Bloodmage's own single-target Shadow periodic damage (`attacker->ToPlayer()` with `CLASS_SON_OF_ARUGAL`, Shadow school mask, excluding `Vampyr's Kiss` ranks, `504785`, `561303` `Cursed Ground`, `SPELL_ATTR3_SUPPRESS_CASTER_PROCS` such as `806946` `Cardiac Arrest`, and `spellInfo->IsAffectingArea()`), checking only a `Vampyr's Kiss` aura cast by that same player.
- Set `AscensionInheritsPowerScaling = true` on `805612`, `802883`, `802884`, and `504785` in `bloodmage_secondary_contracts`, and set `SPELL_ATTR3_SUPPRESS_CASTER_PROCS` on `504785` (preserving Reave Shadow copies `805612`, `802883`, `802884` so they continue generating Blood Shards per live Baron Geddon totals).
- Set `AscensionInheritsResolvedAmount = true`, `AscensionInheritsPowerScaling = true`, `SPELL_ATTR2_CANT_CRIT`, `SPELL_ATTR3_IGNORE_CASTER_MODIFIERS | SPELL_ATTR3_SUPPRESS_CASTER_PROCS`, `SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS`, and `Effects[EFFECT_0].BonusMultiplier = 0.0f` on `806946` and `804934`, and add `AscensionInheritsPowerScaling = true` on `680693` and `681399` (`Sanguine Essence`), in `bloodmage_talent_contracts`.
- Add `aura_ascension_bloodmage_blood_shards` on `804849` (with `Validate()` checking `504115` and `event.GetActor() == player`) with a matching `spell_proc` row (`SchoolMask = 32`, `ProcFlags = 262144` `PROC_FLAG_DONE_PERIODIC`, `SpellTypeMask = 1`, `SpellPhaseMask = 2`, `HitMask = 3`, `Chance = 100`) to generate 1 shard on periodic Shadow hit and 2 on crit, excluding `504115`, `SPELL_ATTR3_SUPPRESS_CASTER_PROCS`, and non-enemies; also reject `SPELL_ATTR3_SUPPRESS_CASTER_PROCS` on `shadowShard` in `bloodmage_blood_shards::OnSpellHitResult` so `504785`, `804934`, and `806946` do not generate extra Blood Shards.
- Switch `807488 Inhumane` and `523721 Bloodchaser` in `bloodmage_blood_shards::OnSpellHitResult` from `EMPOWERED_SHARD` (`{0.15 AP, 0.35 SP}`) to `BASIC_SHARD` (`{0.05 AP, 0.10 SP}`). `807787` Blood Shards (level 20 passive) is left unchanged pending live low-level proof.

## Consequences

- `504785` replicates only the casting Bloodmage's own single-target Shadow DoTs at 25% without self-replication, raid-wide replication, or PvE Power double-dipping.
- `805612`, `802883`, `802884`, `806946`, and `804934` preserve their exact derived ratios without target-modifier or PvE Power double-dipping; `806946` stays at 50% of `Valanar's Vengeance` and `804934` at 20% damage / 50% heal.
- Periodic Shadow ticks (`802580 Taldaram's Torment`, etc.) generate Blood Shards under `804849`.
- `Inhumane` and `Bloodchaser` Blood Shards match live `BASIC_SHARD` scaling (`29` base, `2029` at `+20,000 SP`, `78` at `+980 AP`).
- Bloodmage conformance entries `504281 [periodic_replication]`, `504281 [periodic_replication_external_dot]`, `807488 [damage_base|damage_sp|damage_ap]`, and `553267 [bloodchaser_shard_damage_base|bloodchaser_shard_damage_ap|bloodchaser_shard_damage_sp]` are updated and `snapshots/bloodmage.json` is regenerated.
