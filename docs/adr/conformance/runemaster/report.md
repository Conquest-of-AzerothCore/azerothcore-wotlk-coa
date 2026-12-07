# Runemaster (class 32) conformance report

Written 2026-12-06 and updated 2026-12-07 from the working record in `.agents/plans/runemaster-conformance` (P,
gitignored, not in the repository), on the class branch `feat/runemaster-conformance` (merge base with `origin/main`:
`8c9f01a522`, merged into the branch at I-17). The class-end pair P-1 ran at `a0e37b8d6a`; the focused reruns R-1
settled its flips and six unproven claims. The owner then asked for a behaviour test of every data claim (O-j-3): the
data-claim lots D-1, their second and third passes, lane F rounds 10 to 13 and the integrations I-16 to I-18b turned
the 140 data claims into behaviour. Sections follow guide 9.9 and the Starcaller and Reaper reports' layout.
Publication (push, PR) needs the owner's go.

Source key (paths are relative to P unless they start with `docs/`, `src/`, `apps/` or `data/`):

| Tag | File |
|---|---|
| DEC | `decisions.md` (the run log: controller entries C-n, owner answers O-g to O-n) |
| P1 | `final/p1-report.md` (the class-end pair) |
| R1 | `final/r1-report.md` (the pair's flips and unproven claims, fixed in the class file and ledger) |
| D1 | `d1/` (data-claim lots E, R, S, passes 2, 2b and 3; plan `mentor/m15-decisions.md`) |
| LF | `c1/lane-f/report.md` (server fixes, rounds 1 to 12) |
| I16, I17, I18 | `c1/i16/report.md`, `c1/i17/report.md`, `c1/i18/report.md` and `report-b.md` (integrations) |
| DX | `c1/dx/report.md` (scenarios that failed after the `origin/main` merge) |
| CLOSE | `c1/closing/report.md`, section "Final" (the extra-spell and resource closing check) |
| BASE | `c1/base/report.md` (the failing Runemaster scenarios classified on `origin/main`) |
| M-n | `mentor/m<n>-decisions.md` (mentor batches) |
| COST | `final/cost.json` (to P-1), `final/cost-f2.json` (to this update) |
| ADR n | `docs/adr/conformance/runemaster/n-*.md` (Runemaster) or `docs/adr/n-*.md` (shared, provisional 1611-1631) |

## 1. Scope

- The class: Runemaster (class 32, constant `CLASS_SPIRIT_MAGE`, file prefix `AscensionRunemaster`), level 60, 429
  claims in the ledger `apps/coa-gameplay-test/conformance/classes/runemaster_clauses.json` (444 rows: 429 of kind
  `claim`, 15 `no_claim`, counted from the file).
- Base spells and weapon sets: 40 `extra_spells` and 1 `excluded_extra_spells` (560034 Resilient Constitution)
  [ADR 0001]; three weapon sets, Riftblade (default, 2529 Zweihander), Engravement (2027 Scimitar in both hands) and
  Glyphic (2535 War Staff) [ADR 0002].
- `audit-extra --class 32 --strict` at `a0e37b8d6a`: `advancement=170 extra=40 excluded=1 stock=6 unchained=0
  unaccounted=0 missing_dbc=0` [P1].
- DBC set for every verdict: the server set at `/srv/coa/server-data/dbc`, Spell.dbc sha256 `4e4ed9ba...`.
- Changes against `origin/main` `8c9f01a522` (`git diff --name-only origin/main...HEAD` at `da2a74c6bf`, 144 files):
  8 files under `src/server/coa/` (six `AscensionRunemaster*`, the shared `AscensionClassMechanics.cpp` and the harness
  `CoAGameplayTest.cpp`), no file under `src/server/game/` and no file of `ENGINE_FILES`, 9 pending SQL files, 44
  scenario files under `apps/coa-gameplay-test/scenarios/` (23 added, 1 deleted, 20 modified; the renamed #6945
  scenario counts as one deleted and one added), 52 files under
  `apps/coa-gameplay-test/conformance`, `run.py` and the gameplay-test README, the Runemaster ADR folder and the shared
  ADRs 1611 to 1631.

## 2. Coverage by final evidence

### 2.1 Count of record

**429 claims, 429 behaviour, 0 data, 0 unproven; not_measured 68; tool_gaps_pending 0** (P `c1/i19/audit-r13.json`,
reproduced from the archived verdict set and its round 13 supplement, section 8; `c1/i18/audit-b.json` is the count
before the round 13 label, statuses and clauses identical). The earlier count of record, 289 behaviour / 140 data / 0
unproven on build `1f7def36...` (P-1 + R-1), is superseded; its compare outputs are part of the new set.

`conformance.py audit --build 4fbd3a994c32222a06ef927f9c7ea21df19beb51ecc5638b98d801fce8a65b61` merges 361 compare
outputs (359, then the two of lane F round 13) over the base `c0/compare`, in their working order (a later result
replaces the labels of an earlier one). `--build` restamps every merged verdict with that build (`audit.py`), so the
stamp names the build of the record, not the build that measured each verdict; the table says where each part ran:

| Part | Content | Runs |
|---|---|---|
| Earlier class work | c1 lots, lane T, closing and the I-0 to I-13 compares | as in the working record |
| P-1 class-end pair | 3104 generated scenarios, twice, build `1f7def36...`, all passed; audit 283 / 140 / 6 | 20261206-211212, 20261206-212139 |
| R-1 focused reruns | 110 scenarios, five times, same build, all passed: the six unproven claims and five flips | 20261206-214131 to -214559 |
| D-1 lots E, S and R | the new behaviour entries for the 140 data claims, counted pairs | lot E r01-r04, lot S s01-s18, lot R d01-d08 (run1, run2) |
| Passes 2, 2b and 3 | 85, 274, 308, 322, 44, 373 (q01, q02, x01-x08); 283, 124 (y02, y03); 81, 403, 216 (z04, z05) | run1, run2 each |
| Lane F rounds 10 to 13 | F-22 to F-26, the 402 sized crit runs (Ice Engraving; Icebound Momentum, `momentum_firebrand_crit`, review finding I-1), 407, `801096` | p01, p03, r10a, r11a-c, r12, r12f26, r13i1s (run1, run2) |
| I-16, I-17 compares; I-18b pairs | generated entries on the integration builds; `807823` radius and `801096 arcane_bonus_one/two` on the record build | i16, i17 compare; i18b run1, run2 |

The record build `4fbd3a99...` was built at `11963344cb` (I-18); `2d1f13a4b5` (I-18b) changed scenario JSON only. The
P-1 pair and the R-1 reruns ran on build `1f7def36...` at `a0e37b8d6a`, before the `origin/main` merge that changed
monster resistance and before F-22 to F-26. The D-1, pass and lane F verdicts were measured on their own lot or lane
builds and stamped with the record build by `--build`; the round 13 run ran on the lane F build of `da2a74c6bf`
(worldserver sha256 `b8ebd7408f6829af...`), whose three Runemaster sources differ from the record build's; the runs on the record build itself are the I-18b step e (the 233 `runemaster-*` catalog scenarios: 225
passed, the 8 known failures of section 7) and its counted pairs. No long rerun of every generated scenario ran after
P-1 (owner O-j-5); the one-run screen of class 32 in R-S2 is the only run of the generated scenarios on the final
build (section 8).

### 2.2 Counts by evidence

| Evidence | Claims |
|---|---|
| Behaviour (a landed-hit, rate or contrast read) | 429 |
| Data | 0 |
| Unproven | 0 |
| Total | 429 |

The guide's five final statuses have no ledger field (guide 9.4); this report counts by the audit's evidence. The
behaviour claims are status 1. No claim is a status-3 candidate (M-17, M-18: the list for the owner, O-m, is empty),
and no claim carries a status-2 record of its own: the owner rulings of section 4 changed the server or the
expectation, and the claims they touch were then proven on behaviour. Non-ok label statuses: 5 tolerated (92152
520096e0, 645435 645437e2, 706531 `wild_steam`, 805727 520098e0, 806996 520822e0 #1), no alert on a ledger label. 124
labels disagree across the merged results: earlier alerts or insufficient trials later replaced by ok, and
`e0 unmodelled` against `closed` link rows [I16, I17, I18].

### 2.3 R-1: the pair's flips and unproven claims [R1]

| Claim (spell) | P-1 | Cause | Change | R-1 |
|---|---|---|---|---|
| 23 (502858 Frigid Blast) | all cited labels ok, unproven | label expectation: the `effect_value` verdict carries the 0.65 spell power of F-14a and no landed hit with spell power was cited | new entry `502858 behaviour_metric_delta sp_hit` at 20000 spell power, window 14918.5..14960.5 | ok x5 (14923-14940) |
| 99 (560039), 127 (561350) | `blast_frozen_crit_damage` insufficient_trials x2; 561350 smolder flip | trials: 120 per arm against 270-342 needed | 166 trials x 4 parts (blast), x 2 parts (smolder) | ok x5 |
| 239 (706671) | `damage_bonus` insufficient_trials x2 | trials: 180 per arm against 271-277 | 166 x 3 = 498 per arm | ok x5 (4.12-5.19) |
| 103 (560053 Sky and Stone) | `proc_rate 653228 653272` ok / measured | sizing tail (991/8970 = 0.1105, per-part chi2 27.1 on 29 df) | `sized_attempts` 13455 on both legs | ok x5 (0.0969-0.1038) |
| 144 (653218 / 653219) | `payload_hit` alert in both runs (5176 = 2 x 2588) | fixture: the payload 653272 cast untriggered at the dummy can roll 653221 and cast a second payload; triggered in play, it does not | metric `spell_damage_max` (one payload) | ok x5 (2588) |
| 88 (524930) | `considered_frozen` alert / ok | fixture timing: Permafrost Rune 804060's 1000 ms cast completed the instant the Ice Rune expired (reason 111) | setup steps at 2200 ms, control mirrored | ok x5 |

Two flips are cited by no claim: 712334 `hit_mean` ok / tolerated (section 7) and 560053 `e0` closed / unmodelled
(follows claim 103; closed x5 after its fix). No real defect was found and no label was dropped.

### 2.4 D-1: a behaviour test for every data claim (owner O-j-3) [D1, M-15 to M-18]

- The 140 data claims of P-1 (P `final/data-claims-140.json`; labels `effect_value` 99, `behaviour_metric_delta` 43,
  `spell_duration` 30, `aura_duration_ms` 15, `aura_amount` 12, `effect_radius` 5, `max_stacks` 3) each got one more
  label that audits as behaviour; no data label was dropped. Plan M-15: lot E (timing, 46 claims), lot R (amounts,
  41), lot S (stats and chances, 46), 7 by label reuse.
- First pass: lot E 42 of 46, lot R 34 of 41, lot S 36 of 46 ok x2. The mentor (M-16, M-17) sorted the rest: server
  defects F-23, F-24 (F-22 proved an incorrect test), two owner cards (Q-rm-13, Q-rm-14, then F-25), incorrect tests
  (85, 283, 124, 216) and tool gaps for lane T. The claims first reported unreachable (274, 124, 81) got new designs and
  were proven; none stayed unreachable.
- Passes 2, 2b and 3 and the controller's counted proc runs (84, 174, 214; 44 and 373) and sized runs (402: control
  637/16900, treatment 5627/16900, and for Icebound Momentum control 0/23270, treatment 7033/23270 (after owner ruling O-p, re-proved as r14p: control 886/23270 and 849/23270, treatment 7950/23270 and 7890/23270); 403: 0.5995 and
  0.5959 against 0.60) closed the rest. The tool changes they needed
  are the lane T ADRs 1611-1614 and 1629-1631 (section 5).
- Audit progression: I-16 381 / 48 / 0, I-17 423 / 6 / 0, I-18, I-18b and round 13 (I-19) 429 / 0 / 0.

### 2.5 Uncited generated alerts

At P-1 the merged audit held 65 alert verdicts cited by no claim, all data readbacks (`aura_amount` 20,
`effect_value` 14, `aura_duration_ms` 13, `aura_amplitude_ms` 13, the effect labels `e0`/`e1`/`e2` 5). No alert is
on a ledger label in the final audit.

### 2.6 Extra-spell coverage and resource generators [CLOSE]

The final closing check ran on `2697c4cc47` (commit `8eec4f3a89`, class file only) and found it ready for the pair:

- `audit-extra --strict`: extra 40, excluded 1, unaccounted 0, missing_dbc 0; 560034 has no clause. The 40 extra spells
  all have clauses except the 12 rank roots (reasons in ADR 0001); their claims are behaviour except 120 (`Lasts $d.`,
  accepted data, M-9-2) and 158 (`spell_duration 653263 #2` ok).
- Generators, counted pairs on the current build (all earlier verdicts predated F-20 and F-21): the Glyphs
  (92152, 705625, 805727: one grant and one gain per cast), Harnessing Leylines (4 at 3.9 s, 7 at 6.9 s, cap 10), Ley
  Power (cap 10, 1 per ability, 2 per melee), Runeblade charges (3, then 4 after 5 s), Eternal Magic, Echoes of
  Eternity, Leyborn, the mana restores (Runeblade 459 or 551 with Water, Water tattoo 185 per 5 s, Leystone Springs,
  Glyphs of Power, Water Engraving), and the stack caps (Firebrand 100, Icebound Momentum 8, Scroll of Magic 3,
  Earthen Fists 5), all at exact amounts, ok x2.
- The Fire, Frost and Arcane Sigils are dormant (Q-rm-2 A): no generator test, one observation read (0 Fire Sigil
  after Smolder, ok x2).
- Found and fixed in the class file before the pair: claim 310 (`pb_mana` stale after F-20; now 863 = 1000 - 268 +
  131) and claims 159, 160 (unmeasured since F-14b: the payload killed the enemy player; now at 4500 spell power).

## 3. Server fixes and their evidence

Each fix followed guide 7: a reproduced alert, the four criteria, the mentor's GO or the owner's ruling, a regression
scenario through `tools/verify_all.py`. [ADR 0004](0004-runemaster-server-fixes-f-1-to-f-21.md) records F-1 to F-21,
[ADR 0005](0005-runemaster-server-fixes-f-22-to-f-26.md) F-22 to F-26 and
[ADR 0006](0006-runemaster-review-follow-up-i-1-to-i-3.md) the review findings I-1 to I-3, a row per fix with cause,
change, regression and commit; one line each here.

| Fix | Claim | Change (files, commit) | Regression |
|---|---|---|---|
| F-1 | 414, 426 | Cryobrand 807822, Glacial Rune 805730 (and 804060, 807114) capped at 8 s on players (`AscensionRunemasterTalents.cpp`; `d7ca387748`) | `runemaster-cryobrand-player-duration`, `runemaster-glacial-rune-player-duration` |
| F-3 | 223 | Unleashed Flame Glyph 520097 direct 0.35 spell power (SQL `rev_20261206_01`; `abbf075e3f`; Q-rm-3) | `runemaster-flame-glyph-direct-sp-coefficient` |
| F-4 | 238 | Elements, Heed My Call! 706670 mask covers Hurricane's strike 645437 (`AscensionRunemasterTalentMechanics.cpp`; `c8219575d1`) | `runemaster-heed-my-call-hurricane-crit-damage` |
| F-6 | 246 | Runeblade recharge 5 s from `SpellChargesCategory` 110, override removed, text aligned (`AscensionClassMechanics.cpp`, SQL `rev_20261206_04`; `c7178d7e32`; Q-rm-5) | `runemaster-runeblade-recharge-5s` |
| F-7 | 10 | Primordial Pulse 520111 direct 0.3 spell power (SQL `rev_20261206_02`; `6345864375`; Q-rm-4) | `runemaster-primordial-pulse-sp-coefficient` |
| F-8 | 303, 304 | Hoarfrost 801104 `ap_dot_bonus` 0.33 (SQL `rev_20261206_03`; `d1bf533bf1`; Q-rm-4) | `runemaster-hoarfrost-ap-coefficient` |
| F-10 | 103 | Sky and Stone 560053 `spell_proc` row (SQL `rev_20261206_05`; `d086d9045c`; Q-rm-6) | `runemaster-sky-and-stone-earth-proc` |
| F-11 | 401, 405, 406 | Expansive Engraver 807496 Earth leg, +10% per landed target, cap 5 read from a live log of 2026-08-22, not from the tooltip or the DBC (`AscensionRunemasterTalentMechanics.cpp`; `d8fdaa76ea`) | `runemaster-expansive-engraver-earth-targets` |
| F-12, F-20 | 310 | Runic Tattoos: Water energize 504679 on a landed Primordial Blast, for every Water tattoo holder (`AscensionRunemasterManuscription.cpp`; `71cd012214`, `3f28d3dbdc`) | `runemaster-water-tattoo-primordial-blast-mana` |
| F-13 | 126 | Leyline Adjustment 561265 threat redirect unregistered on aura removal (`AscensionRunemasterSecondary.cpp`; `1abd44fa14`) | `runemaster-leyline-adjustment-redirect-ends` |
| F-14a, F-14b | 23, 150, 157 | Frigid Blast 500118 0.65 spell power; Ice Engraving 653217 0.36 / 0.24, Arcane Engraving 653263 0.3 / 0.05 (SQL `rev_20261207_01`, `_02`; `42546e885c`; Q-rm-7) | `runemaster-frigid-blast-sp-coefficient`, `runemaster-ice-arcane-engraving-scaling` |
| F-15 | 39 | Power Engraving 500296 limited to 5 allies (aura script in `AscensionRunemasterSecondary.cpp`, SQL `rev_20261207_03`; `32851afcb4`; Q-rm-8) | `runemaster-power-engraving-target-cap` |
| F-16 | 323 | Melting Runes 803013 converted to damage done versus the Frozen aura state (`AscensionRunemasterTalentMechanics.cpp`; `d8a8612e81`) | `runemaster-melting-runes-frozen-firebrand` |
| F-17 | 288 | Convergence 560241 direct 0.3 spell power, `ap_bonus` 0.2 (SQL `rev_20261207_04`; `3f28d3dbdc`, `4412be5856`; Q-rm-11) | `runemaster-convergence-bonus-coefficients` |
| F-21 | 376 | Primordial Fury 806543 Runeblade strikes 6 in all, against the DBC (`AscensionRunemasterTalentMechanics.cpp`, class file `effect_overrides`; `0260255f42`; Q-rm-10 B) | `runemaster-primordial-fury-runeblade-six-targets`, `runemaster-primordial-fury` |
| F-23 | 402, 403, 404 | Expansive Engraver 807496 Ice (crit on 653217 and, since review finding I-1 [ADR 0006], on 712491 against the caster's Firebrand, `AllSpellScript`; since owner ruling O-p [ADR 0006] Icebound Momentum rolls its own crit as on live, `SPELL_ATTR2_CANT_CRIT` from #6503 removed), Fire (proc chance while Air Engraving is held) and Air (replica max(own, Effect[1])) legs (`AscensionRunemasterTalentMechanics.cpp`, `AscensionRunemasterSecondary.cpp`, `AscensionRunemasterTalentProcs.cpp`; `77f4da8dec`) | `runemaster-expansive-engraver-fire-chance`; `runemaster-expansive-engraver-momentum-crit`; entries `807496 ice_firebrand_crit`, `807496 momentum_firebrand_crit`, `653211 proc_rate with 807496`, `807496 air_replica` |
| F-24 | 393 | Granite Shield 520822 absorb adds attack power x 0.10 and spell power x 0.30 (`UnitScript`, `AscensionRunemasterRunicTalents.cpp`; `77f4da8dec`) | entry `520822 shield_amount` (control 0, shield 1283, SP 1301, AP 1313) |
| F-25 | 171 | Forbidden Engraving 705543 also raises the spell power and attack power terms of every Weapon Engraving by 20% (`ScaleForbiddenEngravingPowerTerms`, `AscensionRunemasterTalents.cpp`; `9eaf84bc36`; Q-rm-14 A); the periodic attack power term of Firebrand 653210 since review finding I-2 [ADR 0006] | `runemaster-audit-2722-forbidden-engraving`; entries `705543 payload_hit` (1.2009), `payload_hit_ap` (1.2035) |
| F-26 | 293 | Ley Power strike 803282 no longer scaled a second time by PvE Power (`AscensionInheritsPowerScaling`, `AscensionRunemasterTalentProcs.cpp`; `b59f28ae8a`; M-18-2) | `runemaster-ley-power-3194` (0.29787 and 0.29927, band 0.29 to 0.3001); entries `801096 arcane_bonus_one/two` |

Investigated without a server change: F-2 (harness artefact), F-5 (crit aura in the fixture), F-9 (resisted
triggers), F-18 and F-19 (incorrect tests; regression scenarios `runemaster-resonance-rune-ally-dispel-count` and
`runemaster-air-engraving-real-cast-single-haste` added) [ADR 0004]; F-22 (claim 15: Bursting Pulses already works;
entry `300584 pulse_cd` and scenario `runemaster-bursting-pulses-engraved-weapons`), 407 (Q-rm-13 A: the flat +10 is
already applied; entry `807504 sp_hit_direct`, 1.276) and the incorrect tests 283, 124 and 216 [ADR 0005]. The F-23
and F-24 hooks run for every caster's spells and return at once unless the spell id matches.

### 3.1 SQL files

Nine files under `data/sql/updates/pending_db_world/`, all new: `rev_20261206_01` to `_05` and `rev_20261207_01` to
`_04`, all `runemaster_*`. `rev_20261206_04` is the only `coa_client_spell_description` change (Runeblade "5 sec
recharge", Q-rm-5 A). F-22 to F-26 add no SQL. `origin/main` `8c9f01a522` holds three files with the same date and
sequence prefix and other names: `rev_20261206_01_worldforged_mpqviewer_check.sql`,
`rev_20261206_03_coa_battleground_map_teleports.sql` and `rev_20261207_01_tinker_mechsuit_aura_client_text.sql`
(checked 2026-12-07). The names differ and the source stage passed with them (I-18b). The files need the
`sql-change-authorized` label (owner O-j-2: OK, applied at PR time).

### 3.2 Shared files

- No file of `ENGINE_FILES` (guide 14.5) and no file under `src/server/game/` is in the diff against `origin/main`.
- `src/server/coa/AscensionClassMechanics.cpp` (shared CoA file, F-6): the removed override applied to the Runeblade
  root 707141 only.
- `src/server/coa/CoAGameplayTest.cpp` (shared harness file, ADR 1622): the item enchantment duration read, which
  first copies the player's running enchantment timers into the item fields (harness only), a G-39 tool extension
  (mentor M-6-4).

A shared CoA file makes the source stage print the advisory rerun of every finished class (guide 14.5, ADR 1439). The
mentor's plan (M-9, M-13-4 step 8, M-18-5) replaces it by the short rerun of the Ranger, Starcaller and Reaper (owner
O-j-5: no long rerun); its result is section 8.

### 3.3 Merge of `origin/main` `8c9f01a522` (Tinker conformance) [I17, DX, M-18, I18]

The merge (I-17) left eleven class scenarios failing, and four more failed at I-18. None was a class-branch defect:

- Main's linear monster resistance (#8873, #8888, `CoA.MonsterResistance.Enable`): Palm, engraving and Firebrand
  ratios read the expected ratio x 0.9, 0.8 or 0.7, or a binary debuff was fully resisted. I-18b measured the missing
  damage equal to the resisted amount of the damage log, to the point. Spell penetration `823764` on the caster
  removes the roll; 16 scenarios now hold it (commit `bffabeda65`, 10 scenarios including `runemaster-ley-power-3194`;
  commit `2d1f13a4b5`, 6 scenarios including two found by a sweep that had passed by roll). Incorrect (stale) tests,
  no server change (M-18-1).
- PvE Power (#9208, #9346) scaled the Ley Power copy a second time: F-26.
- #14831 (keepSpells): a thrown Warpdagger survives a specialization switch. The scenario
  `runemaster-specialization-switch-keeps-warp-button-6945` now checks the new rule (M-18-3, commit `b44c4d559a`).
- This branch's shared ADRs 1560-1573 collided with main's and were renumbered to 1615-1628 (I-17); the lane T ADRs
  first numbered 1615-1617 became 1629-1631 (I-18).

## 4. Owner questions and rulings

### 4.1 Answers of 2026-12-06 [DEC O-g, O-h, C-52, O-i; ADR 0003]

| Card | Question | Answer | Result |
|---|---|---|---|
| Q-rm-1 | Does Fracture 803018 break Runeshroud 500288? | A, keep the DBC (`SPELL_ATTR1_ALLOW_WHILE_STEALTHED`, as in the live export) | no change; issue #14927 closed as working as intended |
| Q-rm-2 | Are the Fire, Frost and Arcane Sigil resources abandoned? | A, dormant | no generator test, one observation read |
| Q-rm-3 | Unleashed Flame Glyph 520097 direct 0.65 to 0.35? | A, SQL authorized | F-3 |
| Q-rm-4 | Primordial Pulse 520111 0.3 SP, Hoarfrost 801104 0.33 AP? | A, SQL authorized | F-7, F-8 |
| Q-rm-5 | Runeblade recharge 5 s (DBC) instead of 6 s (text)? | A, 5 s and the text realigned | F-6 |
| Q-rm-6 | `spell_proc` row so that Sky and Stone 560053 procs? | A, SQL authorized | F-10 |
| Q-rm-7 | Frigid Blast, Ice and Arcane Engraving coefficients? | A, SQL authorized | F-14a, F-14b |
| Q-rm-8 | Power Engraving 500296 limited to 5 allies? | A, authorized | F-15 |
| Q-rm-9 | Primordial Pulse keeps hitting every enemy, only the text "up to 5" changes? | A | no game change; text gap listed (4.3) |
| Q-rm-10 | Primordial Fury 806543: 5 strikes in all (DBC) or 6 (text, "5 additional")? | B, 6 in all | F-21, server against the DBC (below) |
| Q-rm-11 | Convergence 560241 0.3 SP and 0.2 AP? | A, SQL authorized | F-17 |
| Q-rm-12 | Align the contradicting client texts in this PR? | B, list only | text gaps listed in the PR (4.3), separate text PR |

**Server against the DBC (Q-rm-10 B).** Primordial Fury 806543 Effect[2] (`SPELLMOD_JUMP_TARGETS` on Runeblade,
BasePoints 4) gives five targets in all; the text "up to $s3 additional enemies" reads six. No live log holds an event
of 806543, so the trust order (live logs, then DBC, then text; owner rule of 2026-11-30, G-44) would have kept the DBC.
The owner ruled six in all as an explicit exception, not a precedent for other classes [ADR 0003].

### 4.2 Answers of 2026-12-07 [DEC O-j to O-n; ADR 0005]

| Card | Claim | Question | Answer | Result |
|---|---|---|---|---|
| Q-rm-13 | 407 | Unleashed Power 807504: relative (0.35 x 1.10) or flat as the DBC (0.35 + 0.10)? | A, flat as the DBC (confirmed in chat) | no server change; the server already reads 0.45 |
| Q-rm-14 | 171 | Forbidden Engraving 705543: whole engraving damage or base points only? | A, whole damage | F-25 |

Owner instructions of the day: no push or PR yet (O-j-1); the `sql-change-authorized` label is OK at PR time (O-j-2);
a behaviour test for each of the 140 data claims (O-j-3); the `runemaster/all` records-map entry after the new count
(O-j-4); no long rerun, the short rerun stays (O-j-5); status-3 candidates go to the owner first (O-m: none came);
hard cases and mentors on Fable, effort high (O-n). No owner question on a claim is open.

### 4.3 Client texts to align (Q-rm-12 B) [M-14-3, M-18-4; ADR 0003, ADR 0005]

For a later client description PR, after the owner's go; nothing of it changed here:

- 424 Glacial Rune 807842 explosion: the text counts the per-level points twice (DBC 128.9 at level 60).
- 289 Smolder 502628: the text follows another effect order than the DBC.
- 257 / clause 23: "1.65" against a coefficient of 0.975 (707654 adds 50% to 0.65).
- 103 Sky and Stone: "next 10 attacks" against an aura of 10 s without charges.
- 803785 Runic Tattoos: Water: `$?s500309[...Primordial Blast restores...]` is unconditional since F-20; `$/2;s2%` shows
  10% where 300581 `$s2` gives 250%.
- 502827 and 502834: `$?s500309[ and generates a Glyph]` should test 92152.
- Primordial Pulse (Q-rm-9 A): "to up to $520111i enemies inside" becomes all enemies inside.
- Forbidden Engraving 705543 (M-18-4): the text says Weapon Engravings; its DBC class mask (word 1 bit `0x10`) also
  covers Unleashed Arcane Glyph 520098 and Glyphic Ruin Snapshot Arcane 520889. The server follows the DBC.

Not on the list: the Q-rm-10 text (B chose the server value), the Q-rm-11 and Q-rm-13 texts (A chose the server
data) and Runeblade "6 sec" (aligned by Q-rm-5).

## 5. Tool extensions and gaps

### 5.1 Shared conformance ADRs added during the Runemaster pass (provisional numbers 1611-1631)

All twenty-one are `proposed`, with provisional numbers; guide 14.4 renumbers a PR's shared ADRs to the next free
numbers just before merge. `origin/main` `8c9f01a522` ends at 1610; no number 1611-1631 is used twice by this branch
(I-18). 1615-1628 were written as 1560-1573 before the main merge (section 3.3); 1611-1614 (lane T T-D1) and
1629-1631 (T-D2) were written for the D-1 data-claim tests.

| ADR | Title |
|---|---|
| [1611](../../1611-a-metric-delta-can-time-a-no-cast-control-on-the-caster.md) | A metric delta can time a no-cast control on the caster |
| [1612](../../1612-a-proc-chance-modifier-can-read-its-points-from-the-dbc.md) | A proc chance modifier can read its points from the DBC |
| [1613](../../1613-a-taken-strike-can-be-forced-to-crit.md) | A taken strike can be forced to crit |
| [1614](../../1614-a-school-lockout-can-add-a-learned-talent-arm.md) | A school lockout can add a learned-talent arm |
| [1615](../../1615-a-proc-cast-trigger-can-restore-its-charges.md) | A proc cast trigger can restore its charges |
| [1616](../../1616-critical-proc-trials-can-exclude-echo-casts.md) | Critical proc trials can exclude the echo casts of the trigger |
| [1617](../../1617-a-school-lockout-with-a-cast-time-is-timed-from-its-onset.md) | A school lockout with a cast time is timed from its onset |
| [1618](../../1618-an-out-of-combat-condition-engages-after-the-allowed-cast.md) | An out-of-combat condition engages after the allowed cast |
| [1619](../../1619-a-threat-redirect-can-send-the-casters-threat-to-its-target.md) | A threat redirect can send the caster's threat to its target |
| [1620](../../1620-a-tick-period-can-count-aura-applications.md) | A tick period can count aura applications |
| [1621](../../1621-a-dispel-count-can-read-buffs-stolen-from-an-enemy.md) | A dispel count can read buffs stolen from an enemy |
| [1622](../../1622-an-item-enchantment-can-show-its-remaining-duration.md) | An item enchantment can show its remaining duration |
| [1623](../../1623-an-internal-cooldown-gate-can-force-its-roll-past-certainty.md) | An internal cooldown gate can force its roll past certainty |
| [1624](../../1624-a-phase-aura-can-be-set-on-an-area-dummy.md) | A phase aura can be set on an area dummy |
| [1625](../../1625-a-proc-entry-can-stop-the-native-roll-of-a-held-aura.md) | A proc entry can stop the native roll of a held aura |
| [1626](../../1626-total-stats-promise-a-stat-read.md) | "Total stats" and "all stats" promise a stat read |
| [1627](../../1627-a-radius-edge-can-hold-caster-auras-for-each-cast.md) | A radius edge can hold caster auras for each cast |
| [1628](../../1628-a-debuff-resist-rate-can-hold-treatment-auras.md) | A debuff resist rate can hold treatment auras |
| [1629](../../1629-a-proc-chance-modifier-sum-is-capped-at-one-hundred.md) | A proc chance modifier sum is capped at one hundred |
| [1630](../../1630-a-proc-chance-modifier-can-read-dummy-points-while-an-aura-is-held.md) | A proc chance modifier can read dummy points while an aura is held |
| [1631](../../1631-a-swing-hit-ratio-can-set-and-read-the-target-armor.md) | A swing hit ratio can set and read the target armor |

### 5.2 Gaps and observations left to the tool lane

- `tool_gaps_pending` is 0 in the final audit.
- Known limits recorded in the shared ADRs: the `strike.crit` assert that every landed strike is critical did not hold
  live (1613); `control_wait` cannot cancel the caster's own mana regeneration when only the after phase casts (1611);
  a harness `set_aura` does not renew the duration of an aura still held, so a swing `hit_ratio` cannot hold a short
  timed aura (1631).
- `run.py` limits the `spell_modifier` metric to op <= 31, so ops 32 and 41 (F-25) cannot be read back [LF r11].
- `behaviours.py` `SPELL_DAMAGE_CLASS_MELEE = 1` where `SharedDefines.h` has 2, and
  `test_metric_delta_untriggered_strike.py` reported unregistered as a test (C-88; imported by
  `test_metric_delta_strike_crit.py`): both as on `origin/main`; observations for the tool owner, not changed here.
- G2 (M-11-6): a `hit_ratio` with a stacked aura set before each trial reads 0.8 of the bonus. Tool note, no lane T
  item.
- `target_health_pct` on an enemy player passes the Python validation but the C++ step refuses it ("Health threshold
  target must be a creature"); claims 159 and 160 were proven with a real Elemental Burst instead (P
  `c1/lot-e/gaps.md`, item 13).
- `bonus_data.py` does not model a multi-school mask (claim 288, mask 84): the data label was replaced by a behaviour
  read; the extension was left out as a shared tool change for one label (M-14-1).

## 6. Cost

`conformance.py cost` over the controller's transcript folder, since 2026-12-05 18:00 UTC. COST `cost.json` stopped
at the class-end pair preconditions; `cost-f2.json` runs to this update (2026-12-07, about 11:47 UTC) and adds R-1,
F-1, R-S, the D-1 lots and passes, lane F rounds 10 to 12, lane T, the integrations I-16 to I-18b, the mentors, and
the R-S2 rerun and this update while still running:

| Role | Agents | Agent-minutes | Output tokens |
|---|---|---|---|
| Author | 87 | 2346.0 | 5,686,884 |
| Integrator | 18 | 368.6 | 604,908 |
| Fix | 2 | 75.6 | 170,799 |
| Read-only | 2 | 10.4 | 62,505 |
| Total | 109 | 2800.6 | 6,525,096 (plus 274,596 for the controller) |

Input tokens: 1,591,643,912 for the agents, of which 1,558,189,704 cache read; 99,679,405 for the controller. Since
the P-1 record (84 agents, 2074.2 agent-minutes): +25 agents, +726.4 agent-minutes, +1,754,966 output tokens. The
roles are the ones `conformance.py cost` assigned from the transcripts. Unknown: the D-1 share alone (the tool does
not split by lot), and any agent run outside the controller's transcript folder (for example a thread started from
another T3 session).

## 7. What could not be verified, and observations

- **Client tooltip of Primordial Fury after F-21.** The client `Spell.dbc` keeps 806543 Effect[2] BasePoints 4; whether
  the client tooltip shows "5" for `$s3` after the server change is not checked against the client set or in a client.
- **#6945 Reconcile half.** The Echo Rune 500270 half of `runemaster-specialization-switch-keeps-warp-button-6945`
  could not be set up (the harness specialization switch and talent rank steps were refused after a GM-learned
  Riftblade spell, cause not traced) and was dropped after two tries; `AscensionRemovedSpellActionBars::Reconcile` is
  no longer under test in that scenario [LF r12].
- **Since #14831 a thrown Warpdagger survives a specialization switch** (M-18-3): main's keepSpells rule; the scenario
  follows it.
- **PvE Power on the other Runemaster damage copies** (M-18-2): Brand, Burned Etching, the damage modifiers, the Palm
  Sigil helpers 807012 and 807825 and the other copies are not measured under a weapon with PvE Power. F-26 fixed the
  reported Ley Power case only; the question for all classes is the owner's.
- **Ley Power in live logs**: 0 events of 801096, 803258 and 803282 in the 186 archived logs; F-26 rests on the
  tooltip, the #3194 contract and the existing flag precedent (M-18-2).
- **The 8 known failing catalog scenarios**, the only failures of the I-18b step e (225 of 233 passed):
  `runemaster-genesis`, `runemaster-frigid-fusion-5617`, `runemaster-ice-engraving-native-momentum-6354`,
  `runemaster-runic-omen-empower-consume-7456`, `runemaster-windsage` and `runemaster-hurricane-wall-landing-13030`
  fail on `origin/main` as well [BASE, DEC C-48; classified at `716054a1a1`, older than the current base];
  `runemaster-air-engraving-native-wind-surge-6003` and `runemaster-burned-etching` are unstable on the branch, with
  and without the lane F C++ [LF r10]. I-18b saw the monster-resistance signature in burned-etching (0.0800, 0.0900,
  0.0801 = 10% x 0.8 or 0.9), wind-surge-6003 (no penetration fixture, unlike its sibling spell-copy-6003) and
  windsage (Arcane); not proven, not changed.
- **Possible resist exposure of helper scenarios**: scenarios whose non-damaging hostile helper must land on a creature
  without the penetration fixture (`runemaster-water-palm-sigil-5786` drain 807818,
  `runemaster-water-engraving-native-activation-6088` drain 653261, the Arcane Palm silence 808020) would be exposed to
  a full resist if those helpers are binary spells; not checked per spell; none failed in the three 233-scenario runs
  on record [I18 report-b].
- **Tinker (class 28) not screened**: it joined `FINISHED_CLASSES` with the main merge, but no count of record of it is
  on this workstation, so the short rerun cannot select it (M-18-5). Its digests are byte-identical to main (I-17).
- **Verdicts from several builds**: the D-1, pass and lane F verdicts ran on their lot or lane builds before the final
  integration and are stamped with the record build (section 2.1).
- **712334 `hit_mean`** reads about +0.8% over the school model 458.99 (462.69, 460.59, 464.07, 463.2, 459.4, 463.2,
  462.4, 460.8): ok or tolerated, which is conformant; cited by no claim. Closing it would need a model change [R1].
- **`807823 behaviour_cast_applies_aura duration`** moved from 1988 to 2000 ms between ok verdicts (difference 12
  against the comparison tolerance 10), not a flip [I18 report-b].
- **Polymorphed ally and Resonance Rune 803679**: a polymorphed ally loses only Polymorph 118 to the dispel, while
  non-CC magic debuffs lose three per cast. Live removals were non-CC; kept as an observation (M-13-3, P
  `c1/lane-f/report.md`).
- **G2 stacked-aura `hit_ratio`** reads 0.8 of the bonus (5.2).
- **`target_health_pct` refused on players** (5.2).
- **Power Engraving's five allies** (F-15): which five allies keep the aura is not fixed. **Sky and Stone's Air leg**
  (F-10): its regression scenario drives the Earth leg only; the class file proves the Air leg through 653226 cast
  directly.
- **Flaky labels and scenarios**: 653219 `payload_hit` (two hits in some runs, fixture cause found in R-1) and 524930
  `considered_frozen` (timing race, fixed in R-1); `runemaster-cryobrand-player-duration` failed 2 of 7 runs
  (DEC C-35) and once more in a batch run (DEC C-51); `runemaster-firebrand-single-detonation` failed on the resistance
  roll until `2d1f13a4b5`.
- **Source stage under load**: `test_behaviours.py` (120 s limit) and `test_kinds.py` (240 s limit) time out while
  gameplay runs on the machine (lane F round 11, and the F-2 run of 2026-12-07 during R-S2); the same head passed 82 of
  82 on a quiet machine (I-18b).
- Runtime scope: every gameplay run used the accelerated simulated clock.

## 8. Verdict archive and finishing steps

- Archives, in `~/coa-resources/conformance-archives/runemaster/`, off the repository, each with its `.sha256`:
  - `runemaster-final-verdict-set.tar.zst` (710465 bytes, sha256
    `a4aad127b438eb0584160c5a06d61576d7a30836847218be6f17c076c61c4029`, 32 MB unpacked): the record. A re-audit from
    the unpacked archive reproduces 429 / 429 / 0 / 0, with statuses and clauses identical to the working audit
    (checked 2026-12-07); at the final head the audit also takes the supplement below. The [README](README.md) gives
    the contents and the command.
  - `runemaster-r13-supplement.tar.zst` (50753 bytes, sha256
    `2da2e0ce75e99f0df068a8d8d75adbd501aeca12a4e776e5e9acde893fce4bab`): the two compare outputs of the round 13 sized
    Icebound Momentum crit run and the audit that merges them (429 / 429 / 0 / 0, not_measured 68).
  - `runemaster-p1-verdict-set.tar.zst` (669080 bytes, sha256
    `1c4f16d96acbf5cf521c983c1916f4c4beba0ab841ce47f1be056525799bd34d`): the superseded P-1 + R-1 record (289 / 140 /
    0), kept.
- `FINISHED_CLASSES` and `GENERATIONS` register class 32 with its digest file `snapshots/runemaster.json` (4440
  digest entries at `da2a74c6bf`, 130 more than at `2d1f13a4b5` for the new scenario's generated files;
  `snapshots.py check --class 32` matches). No file owned by another class names the
  Runemaster (the files that do, `AscensionCompat.cpp`, `AscensionItemLadder.cpp`, `CoAScriptLoader.cpp` and
  `AscensionClassMechanics.cpp`, are shared), so `tools/coa_file_classes.json` is unchanged.
- Count of record of `runemaster/all` in a records map (O-j-4): R-S2 adds it to the working map
  (`P/final/records-map.json`), pointing to the P-1 compare output; where the map lives in the repository and which
  output is recorded stay the owner's call (O-4, ADR 1438).
- Finished-class short rerun (Ranger, Starcaller, Reaper, plus a one-run screen of class 32; `rerun --short`): R-S at
  `b624f96204` flagged nothing (5407 cases, 0 failed); R-S2 at the final head runs separately and its `SHORT:` lines
  are reported in the PR.
- Before publication: `verify_all.py --stages source --base origin/main` on a quiet machine, the owner's go on push and
  PR.
