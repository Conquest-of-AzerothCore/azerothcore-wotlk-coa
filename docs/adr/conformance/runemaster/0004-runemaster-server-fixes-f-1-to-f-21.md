# 0004. Runemaster server fixes F-1 to F-21

- Status: accepted
- Date: 2026-12-06
- Mentor rulings: M-2-1, M-2-4, M-4-1, M-4-6, M-5-1, M-6-2, M-8-1 to M-8-4, M-11 (Q-c1, defects 288 and 327),
  M-14-2 (this record)

## Context

The Runemaster (class 32) conformance pass measured each claim against its tooltip, the DBC and the live logs. A claim
whose server behaviour was proved wrong went to a "lane F" worktree as an F-n item: the cause was traced in the code and
the data, a minimal change was made, and a regression scenario in `apps/coa-gameplay-test/scenarios/` proves it through
`tools/verify_all.py`. The owner decisions that authorize the SQL and the exceptions to the DBC rule are in
[ADR 0003](0003-runemaster-owner-rulings-q-rm-1-to-q-rm-12.md). The lane F reports are plan files
(`.agents/plans/runemaster-conformance/c1/lane-f/report.md`, gitignored); the commit named in each row is on this branch
and carries the same facts in its message.

## Options

- One ADR per fix, as the Reaper and Starcaller passes did. Rejected: seventeen near-identical files for fixes that
  share a cause (a missing `spell_bonus_data` row) or a hook shape.
- No ADR, the commit messages only. Rejected: the mentor required at least one grouped ADR before the PR (M-14-2).
- One grouped ADR, a row per fix. Chosen.

## Decision

Seventeen fixes are on the branch. SQL files are in `data/sql/updates/pending_db_world/`; C++ is in
`src/server/coa/`. "Claim" is the number in the Runemaster ledger (`classes/runemaster_clauses.json`).

### Data fixes (SQL)

| Fix | Claim | Cause | Change | Regression scenario | Commit |
|---|---|---|---|---|---|
| F-3 | 223 | Unleashed Flame Glyph `520097` direct hit used 0.65 spell power, a row of `rev_20260907_22_runemaster_glyphs.sql` with no source; text and DBC say 0.35. | `rev_20261206_01_runemaster_flame_glyph_direct_coefficient.sql`: direct 0.35, periodic 0.1. | `runemaster-flame-glyph-direct-sp-coefficient` (0 and 20000 spell power) | `abbf075e3f` |
| F-7 | 10 | Primordial Pulse `520111` had no spell power term; the DBC coefficient field is 0 and live ticks carry a stat term. | `rev_20261206_02_runemaster_primordial_pulse_sp_coefficient.sql`: direct 0.3. | `runemaster-primordial-pulse-sp-coefficient` | `6345864375` |
| F-8 | 303, 304 | Hoarfrost `801104` ticks had no attack power term. | `rev_20261206_03_runemaster_hoarfrost_ap_coefficient.sql`: `ap_dot_bonus` 0.33. | `runemaster-hoarfrost-ap-coefficient` | `d1bf533bf1` |
| F-10 | 103 | Sky and Stone `560053` has ProcChance 10 but ProcFlags 0 in the DBC and no `spell_proc` row, so it never triggered (live logs show the haste `653228` applied with Earth and Air Engraving damage). | `rev_20261206_05_runemaster_sky_and_stone_proc.sql`: `spell_proc` row keyed on family 38 mask 1 `0x00060000`, Chance 0 keeps the DBC 10%. | `runemaster-sky-and-stone-earth-proc` (100 direct `653272` casts, caster 1..20 procs, control 0; the Air leg is not driven) | `d086d9045c` |
| F-14a | 23 | Frigid Blast `502858` hit for its base value only; no `spell_bonus_data` row. | `rev_20261207_01_runemaster_frigid_blast_sp_coefficient.sql`: row on the first rank `500118`, direct 0.65 (the other ranks fall back to it). | `runemaster-frigid-blast-sp-coefficient` | `42546e885c` |
| F-14b | 150, 157 | Ice Engraving `653217` and Arcane Engraving `653263` hit for their base values only. | `rev_20261207_02_runemaster_ice_arcane_engraving_scaling.sql`: Ice 0.36 spell power and 0.24 attack power, Arcane 0.3 and 0.05. | `runemaster-ice-arcane-engraving-scaling` | `42546e885c` |
| F-17 | 288 | Convergence's bonus hit `560241` had no coefficient while the text says 30% spell power and 20% attack power. | `rev_20261207_04_runemaster_convergence_bonus_coefficients.sql`: direct 0.3, `ap_bonus` 0.2. The first commit `3f28d3dbdc` added it; `da99f1a49f` held it until the owner answered Q-rm-11 and `4412be5856` restored it. | `runemaster-convergence-bonus-coefficients` (about 7108 at 20000 spell power, window 7090..7153) | `3f28d3dbdc`, `4412be5856` |

F-6 (below) also ships SQL: the Runeblade client text of Q-rm-5.

### Code fixes (C++)

| Fix | Claim | Cause | Change | Regression scenario | Commit |
|---|---|---|---|---|---|
| F-1 | 414, 426 | Cryobrand `807822` and Glacial Rune `805730` froze players for the 40 s of their DBC duration; only the stock 10 s root diminishing return applied, while Permafrost already capped at 8 s on players. | `CapFreezeOnPlayer` in `AscensionRunemasterTalents.cpp` caps `804060`, `807114`, `807822` and `805730` at 8000 ms on players; the Runeshroud cooldown part stays Permafrost-only. | `runemaster-cryobrand-player-duration`, `runemaster-glacial-rune-player-duration` (player about 8 s, creature 40 s) | `d7ca387748` |
| F-4 | 238 | Elements, Heed My Call! `706670` (+15% critical damage, class mask `(8389376, 0, 0)`) never matched Hurricane's strike `645437`, which carries word 2 flag 4. | `runemaster_elements_heed_my_call_metadata` in `AscensionRunemasterTalentMechanics.cpp` adds word 2 bit 4 to the mask at load, guarded by the exact recorded mask. | `runemaster-heed-my-call-hurricane-crit-damage` (critical damage 2000 before, 2150 after learning) | `c8219575d1` |
| F-6 | 246 | `ApplyClientSpellCharges` forced Runeblade's recharge to 6000 ms from the tooltip over the 5000 ms of `SpellChargesCategory` 110 (#1498). Q-rm-5 A. | Override removed in `AscensionClassMechanics.cpp`; text rows in `rev_20261206_04_runemaster_runeblade_recharge_text.sql`. Class file entry `573447` `charges_after_recharge` pairs with `charges_before_recharge`. | `runemaster-runeblade-recharge-5s` (fourth cast refused at 4.8 s, accepted at 5.4 s) | `c7178d7e32` |
| F-11 | 401, 405, 406 | Expansive Engraver `807496` had no Earth leg. | `runemaster_expansive_engraver_earth` (`ALLSPELLHOOK_ON_CALCULATED_TARGET`): with Air Engraving `653223` active, Weapon Engraving: Earth deals +10% per landed target in order, capped at 5 targets (+50%). The cap is in neither the tooltip nor the DBC: it is read from an Ascension live combat log of 2026-08-22 (mentor M-5-2), where the median non-critical `653272` hit by target order inside one cast is 147, 159, 172, 184, 198, then 199 and 197 for the sixth and seventh targets. | `runemaster-expansive-engraver-earth-targets` (lone target about 1.10, pack of 7 about 1.357, no Air 1.000) | `d8fdaa76ea` |
| F-12, F-20 | 310 | Nothing delivered the Energize `504679` for Runic Tattoos: Water `803785` on Primordial Blast: effect 2 has BasePoints -1 and the only DBC carrier `802668` is referenced by no code or SQL. F-12 first gated it on Frost Glyph `500309`; live gives the energize to every Runemaster with the tattoo, so F-20 removed the gate (M-11). | `runemaster_water_tattoo_primordial_blast` in `AscensionRunemasterManuscription.cpp` (`ALLSPELLHOOK_ON_HIT_RESULT`): a Runemaster holding any Water tattoo casts `504679` triggered on itself once per landed Primordial Blast, on a target other than itself. | `runemaster-water-tattoo-primordial-blast-mana` (863 with and without `500309`, 665 without a Water tattoo) | `71cd012214`, `3f28d3dbdc` |
| F-13 | 126 | Leyline Adjustment `561265` registers a threat redirect on the caster (`EffectRedirectThreat`) and nothing unregistered it when the aura ended. | `OnAuraRemove` of `runemaster_secondary_auras` calls `UnregisterRedirectThreat(561265)` in `AscensionRunemasterSecondary.cpp`. | `runemaster-leyline-adjustment-redirect-ends` (redirect active at 3.5 s, gone at 31.5 s) | `1abd44fa14` |
| F-15 | 39 | Power Engraving `500296` reached every ally in the area (6 of 6 measured) while the DBC `MaxAffectedTargets` and the text say 5; the area aura fill does not read the limit. | `aura_ascension_runemaster_power_engraving` (`DoCheckAreaTarget`, Sacred Grove's check) in `AscensionRunemasterSecondary.cpp`, bound by `rev_20261207_03_runemaster_power_engraving_target_cap.sql` (`spell_script_names`). Which five allies is not fixed. | `runemaster-power-engraving-target-cap` (5 holders at 1.5 s and 4.5 s) | `32851afcb4` |
| F-16 | 323 | Melting Runes `803013` Effect[0] is `SPELL_AURA_OVERRIDE_CLASS_SCRIPTS` (misc 20007, Frozen, BasePoints 24, class mask `(0, 16, 0)`) and no code converted it, so Firebrand `653210` gained nothing against Frozen targets. | `runemaster_melting_runes_metadata` in `AscensionRunemasterTalentMechanics.cpp` converts it to `SPELL_AURA_MOD_DAMAGE_DONE_VERSUS_AURASTATE` (Frozen), the pattern of Glyphic Destruction. | `runemaster-melting-runes-frozen-firebrand` (native damage x1.25 frozen with the talent, x1.0 otherwise) | `d8a8612e81` |
| F-21 | 376 | Q-rm-10 B, see ADR 0003: against the DBC and without live evidence. Primordial Fury `806543` Effect[2] (`SPELLMOD_JUMP_TARGETS` on Runeblade) gave five targets in all. | `runemaster_primordial_fury_metadata` raises Effect[2] BasePoints from 4 to 5; class file `effect_overrides` for `806543` effect 2; entry `fury_runeblade_targets` expects 7 cumulative (1 + 6). | `runemaster-primordial-fury-runeblade-six-targets` (8 enemies: 1 hit without the aura, 6 with) and the updated `runemaster-primordial-fury` | `0260255f42` |

F-1 numbers: player duration of 8000 ms (`FREEZE_PLAYER_DURATION`), measured 7994 and 7997 ms remaining one second after
the cast in the regression scenarios.

### Investigated, no server change

F-2 (a damage-broken root: a harness artefact, Frost Nova `42917` breaks only above 1048 cumulative damage at level 60,
the claim entries were rebuilt), F-5 (Fist of the Ancients about twice the tooltip: the crit-off aura `984954` adds
+101% melee critical strike, so every read was a critical hit), F-9 (lost Primordial echoes: resisted binary Arcane
trigger, 64 of 64 with spell penetration `823764`), F-18 (Resonance Rune `803679` skips crowd-controlled allies by
`SPELL_ATTR6_DO_NOT_CHAIN_TO_CROWD_CONTROLLED_TARGETS`; incorrect test) and F-19 (Air Engraving `653222` haste reads
1/1.10 for a real enchant; the generated scenario learned the passive `653223` too, giving 1/1.21; incorrect test).
F-18 and F-19 added regression scenarios only (`runemaster-resonance-rune-ally-dispel-count`,
`runemaster-air-engraving-real-cast-single-haste`).

## Consequences

- SQL files in `pending_db_world`: `rev_20261206_01`, `_02`, `_03`, `_04`, `_05`, `rev_20261207_01`, `_02`, `_03`,
  `_04`, all `runemaster_*`; the PR needs `sql-change-authorized` and carries the owner answers of ADR 0003.
- C++ touches `AscensionRunemasterTalents.cpp`, `AscensionRunemasterTalentMechanics.cpp`,
  `AscensionRunemasterManuscription.cpp`, `AscensionRunemasterSecondary.cpp` (Runemaster-owned) and
  `AscensionClassMechanics.cpp` (shared CoA file, F-6: the removed override applied to the Runeblade root `707141`
  only). The shared file puts the finished-class guards of `docs/coa/class-conformance.md` 14.5 in play.
- Runemaster ledger claims 223, 10, 303, 304, 103, 23, 150, 157, 288 and 376 depend on the SQL and effect override above;
  a rebuild without them reads the old values.
- Open follow-ups, not fixed here: the text gaps of ADR 0003 (Q-rm-12 B); which five allies Power Engraving keeps
  (F-15); the Air leg of Sky and Stone is not driven by its scenario (F-10).
