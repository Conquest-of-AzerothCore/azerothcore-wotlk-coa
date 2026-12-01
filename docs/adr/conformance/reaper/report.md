# Reaper (class 30) conformance report

Written 2026-11-30 and completed 2026-12-01 from the working record in `.agents/plans/reaper-conformance` (P,
gitignored, not in the repository), on the class branch `feat/reaper-conformance`. The class-end pair ran at
`453df60305` on the frozen base `45feb99def` (`origin/main` after the Ranger merge, PR #14395); four later parts (B to
E) settled the claims the pair left open, the last one at `a25694d14f`, and part F (extra-spell coverage and the Runic
Power fixes, merged at `a6050b2740`) added labels without changing any status. Sections follow guide 9.9 (the
Templar list) and the Ranger report's layout, plus the shared-engine checks that mentor decisions M-r11-8 and M-r11-9
require. Publication (push, PR) needs the owner's go.

Source key (paths are relative to P unless they start with `docs/`, `src/` or `data/`):

| Tag | File |
|---|---|
| DEC | `decisions.md` (the run log, cited by its entry) |
| REC | `pair/record.md` (the pair, its not-final causes and the named count-of-record table A-F) |
| PAIRDEC | `pair/decisions.json` (candidates and rulings handed to the tally) |
| ROWE | `flow/rowE/out/final01rowE-status.{json,md}` and `checkpoint.md` (the row E re-tally) |
| ROWF | `flow/finish/out/final01rowF-status.{json,md}` and `checkpoint.md` (the final re-tally, layers A-F) |
| EXTRA | `flow/extra/progress.md`, `generators.md`, `fix-notes.md`, `questions.md` (extra-spell coverage) |
| FIXEX | `flow/fixex/progress.md` (the Runic Power fix lane) |
| RESIL | `flow/resil/report.md` (finished-class resilience reruns) |
| LAYERS | `flow/rowE/archive-layers/README.md` (the archived layers) |
| M-rN | `c1/mentor-review-rN.md` (mentor batches; M-r1 is `c1/mentor-review.md`) |
| OA | `questions/owner-answers-2026-11-30.txt` (owner answers on the question page) |
| TA | `text-align.md` (client texts to align) |
| FINAL | `flow/final/summary.md` (part D author) |
| COST | `pair/cost.json` |
| ADR n | `docs/adr/conformance/reaper/n-*.md` (Reaper) or `docs/adr/n-*.md` (shared, provisional numbers 1395 and up) |

## 1. Scope

- The class: Reaper (class 30), 383 claims in the ledger
  `apps/coa-gameplay-test/conformance/classes/reaper_clauses.json` (397 rows: 383 of kind `claim`, 14 `no_claim`,
  counted from the file), judged as 394 parts (claims split by the tally, for example 45.1, 148.1, 349.1 to 349.3)
  [REC].
- Base spells and weapon sets: 30 `extra_spells` and 1 `excluded_extra_spells` [ADR 0001, amended for Dominion
  `807735`]; three weapon sets, Harvest (default) and Domination with the 15811 two-handed polearm, Soul with the 2534
  dagger in both hands [ADR 0002].
- Extra spells: checked by the extra-spell coverage pass (section 2.5); `audit-extra --class 30 --strict` reads
  `unaccounted=0 missing_dbc=0`.
- Ranks learned above level 60 are out of scope (G-32, G-33; M-r1).
- DBC set for every verdict: the owner's `4e4ed9ba` set at `/srv/coa/server-data/dbc`.
- Changes against the base `45feb99def` at the class registration `98c1b7e0e2` (`git diff --name-only`): 15 pending
  SQL files under `data/sql/updates/pending_db_world/`; 16 C++ files under `src/`: 14 under `src/server/coa/` (12
  `AscensionReaper*` files, `AscensionCustomResourceData.h`, `CoAGameplayTest.cpp`) and the engine files `Unit.cpp`
  and `SpellAuraEffects.cpp`; 79 files under `apps/coa-gameplay-test/conformance`, 41 under
  `apps/coa-gameplay-test/scenarios`, 2 under `apps/coa-tests/mountain_and_reflexes`, the Reaper ADR folder and the
  shared ADRs 1395 to 1436 (`origin/main` highest is 1394).

## 2. Coverage by final status

### 2.1 Count of record (nine parts A-I, ten worldserver builds)

First pair of the class, so the record handed to the cycle was empty (Ranger precedent, M-r40): no flips against a
record, nothing lost. No single pair holds the record. The claims the class-end pair left open were settled by focused
runs, each judged with `compare --build` on its own build; their verdicts are layered on the pair's per run (A run k,
then B/C, then D, then E, then F; a later verdict of the same label replaces the earlier one, `audit.merged_layers` and
`relinked`), and the audit stamps the pair build on every layered verdict (`audit --build 7c0d42b3...`) [REC; LAYERS].
The status counts come from that A-F re-tally. G, H and I rerun labels of claims already at status 1 after the three
Runic Power rulings (Reaper ADRs 0032, 0033, 0034); every ledger label they read is ok in both runs of each pair and in
each rerun, so no status changes, and they were not re-tallied.

| Part | Build (worldserver sha256, server commit) | Runs | Generation commit | Claims settled |
|---|---|---|---|---|
| A: class-end pair final01 | `7c0d42b363384c2b268cf3e99cfacf0bb61590bfbb5d3352286c08f4074494c4`, 453df60305 | 20261130-194357, 20261130-200137 (1681 scenarios each, 1681 passed) | 453df60305 | 352 parts alone (340 status 1, 12 status 2); 32 more jointly with B or C |
| B: focused pair after the pair (close1) | f19129f3...ecbf3, c34aa7cc3a (same source tree as 453df60305) | 20261130-203037 (103 scenarios), -203333 (the same 103 + sap_lasts), -203512 (sap_lasts, its second run) | 76998db284; 45dea42a49 | alone: 276, 326, 349.2; with A: 31 parts |
| C: value-803985 x5 | f19129f3...ecbf3, c34aa7cc3a | 20261130-203654, -203731, -203807, -203843, -203919 (all ok; -203654 layered on run 1, -203731 on run 2) | fa586c6e75 | with A: 282 |
| D: final close batch (close2) | bf314466...575a, binary revision 4f6066c02556+ (built from the uncommitted tree at 4f6066c025; source tree = da34e7e002, the final server source before F) | 20261130-212541, 20261130-212640 (43 scenarios each: 38 generated + 5 catalog) | df5af90bb5 | 96, 142, 195, 196, 197 (every label of these claims rerun; D replaces A per label) |
| E: row E focused pair | 93b81dcf...a79b, b358f083d3 (clean; same C++ and SQL as D) | 20261130-214441, 20261130-214614 (16 scenarios each) | 915bf63819 (scenarios); ledger 248e0fffcf, a25694d14f | 30 (with A), 96 (`soul_strike_damage`), 140 (`spell_pen` rerun, ruling unchanged); 297 ledger-only drop on the A/B layers |
| F: extra-spell pairs and the Runic Power fix pair (close3) | extra: b5bfbae0...81c6, 227138f746; RP fix: b20a7ffc...ae2f, 6389b75bb223 (the server source of F; G, H and I change it) | 20261130-220920, -221033 (14 scenarios each); Thresh 20261130-221228, -221335 (2 each); RP fix 20261201-084757, -084914 (20 class-file scenarios + 5 catalog each) | c0a7f2bdb1; 26cfdf4bd1; 6389b75bb2 (ledger 584a557ff1) | labels added, status unchanged: 27, 91, 94, 272, 382 (extra pairs); 37, 157, 161, 249, 359 (RP-fix pair, replacing the extra pair's verdicts of the same labels) |
| G: Runic Power recollection pair (ADR 0032) | pair: 0258b112..., built from an uncommitted tree at 24595ce5e321 whose content equals 19deb15fbf / a18bf74a37; reruns: 59bc1afc...0c66, clean 0947ef7c35 | pair 20261201-093028 (30/31: the #2177 recast resisted by the dummy, not the energize), -093146 (31/31); reruns 20261201-094154, -094244, -094330, -094420, -094506 (31/31 each, 155/155); compare 21/21 ok per pair run | a18bf74a37 | label changes, status unchanged: 27, 157, 161, 225, 249, 359 |
| H: Backswing reach pair (ADR 0033) | ab69cc0a2fe4..., built from an uncommitted tree at 99f4e49b46f8 whose C++ equals 5cc6ab54a2 | pair 20261201-101919, -102033 (16/16 each, compare 13/13 ok); reruns 20261201-102156, -102311, -102425, -102540, -102654 (16/16 each, compare 65/65 ok) | 25835025d2 | labels added, status unchanged: 225 (+8) |
| I: Reap on 355461 pair (ADR 0034) | `61efc40bac56e7b880e6dacd9cfe92f98b3cbf23044539099bf938b8bae1db8a`, clean 3c54b28c14 | pair 20261201-113214, -113412 (69/69 each: 59 generated + 10 catalog; every ledger label ok); reruns 20261201-113545, -113659, -113816, -113930, -114049 (6/6 each, compare 25/25 ok) | 3c54b28c14 | label changes, status unchanged: 27, 225; every other Runic Power label of the class rerun on this build: 37, 84, 91, 157, 161, 249, 272, 359 |
| J: combined head (ADR 0034 with the ADR 1424 reflection fix) | `5dc108cae32abbc1f845820048d9fce61f3df4ef37ee96eb7d33717c406bacfe`, clean ae135d929b | 20261201-124210, -124345 (72/72 each: 58 generated + 10 Runic Power catalog + 4 resilience catalog; compare 58 ok, 0 alert, 1 unmodelled) | 372059c5ae | status unchanged: every label of row I rerun on the combined build; `706790 e0` unmodelled (ADR 0033) |
| Ruled without a label | none | none | none | 45.1, 61 (status 2, PAIRDEC) |

- **0 refused as another build**, for every claim: every compare reports it (pair: 1681 scenarios per run; -203037:
  103; -203333: 104; -203512 and the five C runs: 1 each; D: 38 generated scenarios with a result per run; E: 16;
  F: 14, 2 and 20; G: 21; H: 13; I: 59; J: 58) [REC; FINAL; ROWF].
- **Flips:** 0 in the pair, 0 in each focused pair, 0 against the record [REC; ROWE].
- **Claims with labels from two builds** (7c0d42b3 and f19129f3), 32 parts. A + B (31): 23, 32, 35, 44, 53, 67, 68,
  72, 80, 81, 91, 94, 111, 160, 177, 183, 202, 216, 272, 281, 284, 297 (status 2), 298, 308, 312, 327, 344, 345, 351,
  358, 372. A + C (1): 282. Value links crossing the layers: `504014 effect_value #0` (67), `804054 effect_value
  807775e0 #0` (308), `805205 effect_value 704256e0 #0` (344), all inside those parts. From f19129f3 only: 276, 326,
  349.2 [REC].
- **Reach of the final server source** (row D notes, M-r14-6). The server changes after A's head
  (`git diff 453df60305..a25694d14f -- src data`) are the `Leave` handler of `aura_ascension_reaper_harvesting_grounds`
  (bound only to 705413, ADR 0028) and `rev_20261130_122_reaper_gravesite_power.sql` (`spell_bonus_data` of 300979
  only, ADR 0027). Both are settled in D, so the A verdicts of every other claim stand on the final source. The
  Runic Power fixes of part F (ADR 0030, ADR 0031: `AscensionCustomResourceData.h` gain rules of Soulrend, Doomrend,
  Requiem and Withering Touch, `AscensionReaperTormentedSouls.cpp`) reach only Runic Power gains of those five
  spells, which F's RP-fix pair settles, and Backswing (section 2.5). The other layers' labels on these spells read
  damage, durations, values, power cost, cast gates and soul consumption; the Backswing bounds (A) cast Reap
  `573303`, whose rule did not change [REC "Row F"]. Three server commits follow F, all in
  `AscensionReaperRunicPowerGains.cpp`: `19deb15fbf` (ADR 0032, row G), `5cc6ab54a2` (ADR 0033, row H) and
  `e784190ec5` (ADR 0034, row I). Row I's pair, on a clean build of the final server source, reruns every Runic Power
  label of the class (the spenders' `runic_power`, `rp_count`, `rp_low`, `rp_high`, Reap, Dirge, Thresh, Bloodshatter,
  Tormented Souls, the Backswing bounds and Soul Generator `dirge_crit_rp`) and the Runic Power catalog scenarios
  (review M-1). Its compares also read 6 static modifier deltas of `conformance-reaper-passive-706790` (no ledger
  label): since ADR 0033 vetoes Backswing on 355461, no spell shows the +50 at rest (4 alert, 2 measured, every run;
  ambiguous_tooltip in A). Since 372059c5ae the class file's `unmodelled_effects` names `706790` effect 0 with ADR
  0033 (the Ranger ADR 0042 shape), so generation no longer builds that scenario and the compare reports the effect
  `unmodelled` with that reason; the `energize_range` entries of 706790 carry the bonus. Row J reruns row I's
  selection and the four resilience scenarios (`resilient-constitution-reflected-damage`,
  `cursed-damage-ignores-resilient-constitution`, `battleground-templar-tuning`, `reaper-masochistic-rage-power-arms`)
  on a clean build of the combined head, with the ADR 1424 reflection fix: 72/72 per run, 58 ok and 0 alert.
- **Per-label origin** of the claims D and E settle (latest layer wins):
  - 96 (524939): `effect_value #0` (closed), `str_amount`, `soul_strike_value`: A then D, D wins;
    `soul_strike_damage`: D, replaced by E (expected corrected to (B + 25) / B with B = 295.75, +8.453%; read
    +8.391% / +8.502%).
  - 142 (572213): `effect_value 300979e0 #1` (A alert, D ok), `own_gravesite` (A, D), `behaviour_hit_ratio ap` (D
    only).
  - 195 (705413): `aura_duration_ms #0` (A alert, D ok), `ground_duration` (A, D).
  - 196 (705413): `effect_value e0 #1`, `aura_amount e0 #1` (A alert, D ok), `slow`, `melee_haste`, `ranged_haste`.
  - 197 (705413): `pull_back` (A alert, D ok).
  - 30 (500359): `same_target_expired` (new in E: 111 then 0 in both runs, expected 111 then 0),
    `same_target_refused` (E, 111 / 111), `spell_duration 500377 #2` (A).
  - 140 (570338): `spell_pen` (E: control 42, shifted control 34 at resistance 110, treatment 34, both runs).
  - 297 (503531): `aura_amount e1 #1` dropped from the ledger row (248e0fffcf, guide 11.1; tool observation in 5.2).
  - F, extra pair only: `573303 rp_low` (27), `524735 bloodshatter_rp_low/high` (94), `803839 rp_low/high` (272),
    `807735 effect_value e0 #0` and `aura_amount e0 #0` (382, Dominion: 170 / 170). Thresh pair replaces the extra
    pair's `unmeasured` (an incorrect test, fixed in 26cfdf4bd1): `524735 thresh_rp_low/high` (91). RP-fix pair
    replaces the extra pair's verdicts: `500483 rp_three_souls` (alert F-ex-1, then ok), `rp_one_soul`,
    `rp_amount_one_soul`; `573071 runic_power` (alert F-ex-2, then ok); `572342` and `567532 runic_power`; RP-fix pair
    only: `rp_count`, `rp_low`, `rp_high` of 573071, 572342, 567532 and 806844, `806844 runic_power`, `500483
    rp_amount_three_souls`. The audit lists these replaced labels as disagreeing across `--results` (four per run, plus
    the C-settled 803985 pair in run 2); none is a flip.

Final re-tally (`flow/finish/retally.sh`, layers A, B/C, D, E, F; audit manifest generated at `a6050b2740`, 1748
scenarios): **394 / 394 final, status 1 = 379, status 2 = 15**, held none, lost none, flips 0; coverage per run 383
claims, 378 behaviour, 0 data, 5 unproven. Against row E no part changed status; ten claims gained labels [ROWF; REC
"Row F"].

### 2.2 Counts by status

| Status | Meaning (guide section 2) | Parts |
|---|---|---|
| 1 | Behaviour proven | 379 |
| 2 | Conformant by a recorded rule or owner ruling | 15 |
| 3 | Data conformant, no behaviour route | 0 |
| 4 | Not observable on the server | 0 |
| 5 | Awaiting owner | 0 |
| Not final | | 0 |
| Total | | 394 = 379 + 15 |

### 2.3 Status 2 parts and their rulings

Fifteen parts, each named with its ruling in `pair/decisions.json` (`rulings`) [PAIRDEC; M-r11-3; M-r14-3]. "Rule"
means the owner's trust-order rule of 2026-11-30 ([ADR 0029](0029-trust-order-live-logs-then-dbc-then-tooltip.md)).

| Part | Spell | Ruling | Server value kept |
|---|---|---|---|
| 4 | 300553 Soul Protector | rule | resistance 22 (DBC; the tooltip `${$ppl2}` renders 21), exact, lot D prove-14 |
| 40 | Tormented Souls heal | known engine rounding (G-26, M-r6-7) | 76 against the tooltip 77.05 (chain 29 + 25 + 22); no text item |
| 45.1 | 500484 Spectral Scythe | rule | "and 5 nearby enemies": Scythe Sweep 500489 MaxAffectedTargets 2; live 385 sweeps, 422 hits |
| 61 | 504537 Crow's Harvest | owner Q-r5-2 `follow_live` | the server's fragment count (live 0-1 per cast, rarely 2) |
| 63 | 504012 Soul Harvest (blast 573050) | owner Q-c1-3 v2 `server_wins` | DBC +49 per-level points; `$sps*0.1` term measured (`blast_sp` 2.4493 against 2.44928) |
| 100 | 560434 Spirit Chaser | rule and owner Q-r2-1 `dbc_wins` | critical damage 15% (Effect[1]); the tooltip `$s1%` reads 10 |
| 110 | 560919 Essence Binder | rule | steals 0 health (800436 Effect[1] 0), Strength 84 -> 96 proven |
| 140 | 570338 Spirit Render | rule | spell penetration 40 at level 60 (tooltip 20), measured by the shifted-control `spell_pen` label (E) |
| 209 | 705436 Spiritual Reflexes (blast 573050) | owner Q-c1-3 v2 `server_wins` | as 63 |
| 240 | 707899 Harvest Time / Blood Frenzy 803039 | rule | ticks 169 + 0.36 x AP every 999 ms (DBC amplitude), not every 0.75 s |
| 242 | 707908 Essence Harvest | rule | a flat +10 points on Ghostly Weapon's Frost share (25 -> 35) |
| 297 | 503531 Dreadwake | rule | `$s2%` applied to the flat `$s1` too (+73.53%; read +73.13% / +71.76%) |
| 311 | 804054 Deathstalker | rule and owner Q-r7-2 `revert_gate` | Anxiety on every creature type (ADR 0020), 15 / 15 on Humanoid, Mechanical and Beast |
| 362 | 805719 Soul Splinters / 805720 | rule (M-r12-1) | 4 ticks: 805720 SPELL_ATTR5_EXTRA_INITIAL_PERIOD adds a tick at apply |
| 370 | 807415 Crimson Thirst | rule | 807416 lasts 15 s (DBC); the tooltip `$805709d` reads 20 s |

### 2.4 History (provisional, not counts of record)

| Step | Count | Source |
|---|---|---|
| Baseline c0 (cb2bc43553 + 66e4985fff) | 382 claims: 0 behaviour, 208 data, 174 unproven | DEC "baseline c0"; `c0/coverage.json` |
| Class-end pair final01 | 361 / 394 final (346 / 15), 33 not final | REC |
| Post-pair focused pair (B, C) | 388 / 394 | DEC "post-pair" |
| Claim 201 ledger-only drop | 389 / 394 | REC "Count of record (M-r13-1)" |
| Final close batch (D) | 393 / 394 (claim 30 without a contrast, M-r14-1) | M-r14 |
| Row E | 394 / 394 (379 / 15) | ROWE |
| Row F (extra spells, Runic Power fixes) | 394 / 394 (379 / 15), ten claims with added labels | ROWF |

### 2.5 Extra-spell coverage and resource generators [EXTRA; FIXEX; DEC "extra-spell coverage"]

Requested by the owner on 2026-11-30 (guide `conformance-start-a-class.md` steps 6 and 11 now name both checks).

- Audit at `a6050b2740`: `class 30 (Reaper, L60): advancement=165 extra=30 excluded=1 stock=7 unchained=0
  unaccounted=0 missing_dbc=0` (`conformance.py audit-extra --class 30 --strict`; before the pass: `extra=29
  excluded=2`).
- Dominion `807735` added to `extra_spells` (ADR 0001 amendment, mentor ruling M-r1-13, which had already put it in
  scope; lot C proved its threat clause): citations `AscensionCustomClassData.h:768` `{30, 14, 807735}`
  (`ClassSpells` L14) and `trainer_spell` L14, skill line 108 Domination in `SkillLineAbility.dbc`, the db.exil.es
  export row 24786. `Spell.dbc` marks it `SPELL_ATTR0_DO_NOT_LOG`, so a combat log cannot show it. The generated set
  gains one value scenario (`effect_value e0`, `aura_amount e0` 170 / 170, `power_cost` 0); every other generated
  scenario is unchanged.
- `552011` Resilient Constitution stays excluded (mentor ruling M-r1-14): a level-1 grant to all 21 custom classes,
  no Reaper skill line, class-neutral text.
- No missing ranks; 802427 and 802428 (learned at levels 70 and 80) are out of scope (G-32, G-33). All 30 extra
  spells have final behaviour clauses.
- Resource generators (`flow/extra/generators.md`, 48 rows: Runic Power, Reaped Souls and Soul Fragments): every
  stated amount reads exact, except Crow's Harvest (61, status 2 by owner ruling Q-r5-2) and the Tormented Souls
  defect below. Reap, Dirge, Thresh and Bloodshatter state no Runic Power amount; Dirge, Thresh and Bloodshatter
  energize through Energize Runic Power `355461` (BasePoints 69 + DieSides 61, 70..130 raw = 7-13 RP), read by
  `energize_range` bounds (20 casts, at least 10 events each). Reap gains the same 355461 roll (120..180 with
  Backswing), [ADR 0034](0034-reap-energizes-through-355461.md), which supersedes the fixed 200 raw of
  [ADR 0032](0032-reap-and-soul-infusion-spenders-runic-power-amounts.md). Soulrend, Doomrend and Requiem gave
  150 raw (the "15 Runic Power placeholder" of
  `NativePowerGainRules`) and Withering Touch 0.
- Defects found and fixed: **F-ex-2** Withering Touch `573071` generated no Runic Power (no gain rule). With owner
  answer Q-ex-1 on the placeholder amounts of Soulrend `572342`, Doomrend `567532` and Requiem `806844`, the four
  energize through 355461 like Reap and Dirge ([ADR 0030](0030-soul-infusion-spenders-energize-through-355461.md),
  `fcb35affb0`). **F-ex-1** Tormented Souls `500483` gave one gain for three Reaped Souls: one 355461 energize per
  consumed soul ([ADR 0031](0031-tormented-souls-energizes-per-reaped-soul.md), `f6cdee02da`). RP-fix pair (row F):
  each spell 1 gain per cast in 70..130, control 0; Tormented Souls 3 / 3 gains (totals 351 / 302 in 210..390), one
  soul 1 / 1.
- Superseded amount ([ADR 0032](0032-reap-and-soul-infusion-spenders-runic-power-amounts.md), owner decision of
  2026-12-01 from a player's recollection): `AscensionReaperRunicPowerGains.cpp` sends one `359504` energize per cast
  on the first successful hostile target, 200 raw for Reap (plus Backswing; ADR 0034 replaces it) and
  `urand(200, 300)` for Soulrend, Doomrend, Requiem and Withering Touch; their 355461 gain rules are gone.
  Recollection pair row G.
- Reap back on the DBC ([ADR 0034](0034-reap-energizes-through-355461.md), owner ruling of 2026-12-01 after review
  finding I-3): 355461 carries Rank "Reap" and "Gain 10 Runic Power", Reap `354319`'s tooltip names `$/10;355461s1`,
  and 359504 carries Rank "Spectre Stride". Every Reap rank sends one 355461 energize per cast, 70..130 raw (120..180
  with Backswing). Pair row I: Reap 70..130 without the talent and 120..180 with it over the pair and five reruns
  (20 events per label per run).
- Owner decisions of 2026-12-01: Q-ex-1 (the four spells energize through 355461, 70..130 raw; amount superseded by
  ADR 0032) and Q-ex-2 (the Red Wake
  and Hungering Scythe actives, on a skill line with no grant, are out of scope).
- Side effect of ADR 0030, removed by ADR 0032: Backswing `706790` (+50 raw on 355461) applied to Soulrend, Doomrend,
  Requiem and Withering Touch; their 359504 gain no longer takes it. Owner ruling of 2026-12-01
  ([ADR 0033](0033-backswing-reaches-only-reap-and-dirge.md)): Backswing reaches Reap and Dirge only. Its modifier no
  longer applies to 355461 (`reaper_backswing_reach`), Dirge gains through `AscensionReaperRunicPowerGains.cpp` (roll
  plus Backswing), and Thresh, Bloodshatter and Tormented Souls keep 70..130 with the talent. Pair row H.
- Not verified: no live Runic Power energize event exists (coa-history, 186 logs: 0 `SPELL_ENERGIZE` events of any
  Reaper Runic Power spell, although the logs hold casts of Soulrend, Doomrend, Requiem and Withering Touch), so the
  spender 200..300 amounts rest on the owner's decision (ADR 0032) and Reap's 70..130 on the DBC (ADR 0034), not on
  live logs. Dominion's threat labels use the
  tank-stance rate x2.0 (`src/server/game/Combat/AscensionTankStances.h`, `Rate.Threat.TankStance` = 2, the
  Cultist 807725 precedent); no live threat reading confirms it. Same-tick amounts of the three Tormented Souls
  gains are not readable one by one (tool gap: the count and the total are).

## 3. Server fixes and their evidence

Each fix followed guide 7: a reproduced alert or measured lead, the four criteria, the mentor's GO (or the owner's
ruling), and its regression. The ADR holds the evidence; one line each here.

| ADR | Claim | Fix (files) |
|---|---|---|
| [0003](0003-reaper-power-coefficients.md) | several | Attack power coefficients from the tooltips as `spell_bonus_data` rows (`rev_20261130_10`, `_11`, `_12`) |
| [0004](0004-ethereal-guard-joins-the-raid-damage-reduction-group.md) | 16 | Ethereal Guard joins the raid damage reduction stack group (`rev_20261130_81`) |
| [0005](0005-doomrend-on-a-ruin-target-grants-ruinous-frenzy.md) | 341 | Doomrend on a Ruin target grants Ruinous Frenzy (`AscensionReaperRuin.cpp`, `rev_20261130_82`) |
| [0006](0006-painmail-keeps-only-the-hit-handler.md) | 266, 268 | Painmail keeps only the hit handler, one stack path (`AscensionReaperPainmail.cpp`, `rev_20261130_83`) |
| [0007](0007-between-shadows-grants-through-its-proc-only.md) | 97 | Between Shadows grants its Reaped Soul through its proc only (`reaper_talent_proc`) |
| [0008](0008-tormented-soul-heal-follows-its-tooltip.md) | 40 | Tormented Soul heal passes 500482's base value plus 0.24 x Stamina (`AscensionReaperTormentedSouls.cpp`) |
| [0009](0009-dirge-dagger-factor-with-a-dagger-in-either-hand.md) | 272 | Dirge x1.85 dagger factor with a dagger in either hand (`AscensionReaperDirge.cpp`) |
| [0010](0010-deathstalker-applies-anxiety-only-to-humanoids.md) | 311 | Humanoid gate on Anxiety (`rev_20261130_91`); superseded by 0020 |
| [0011](0011-soulslam-generates-its-runic-power.md) | 69 | Soulslam generates 200 internal Runic Power on its first enemy hit (`AscensionCustomResourceData.h`) |
| [0012](0012-darkrend-scythe-stacks-without-refreshing.md) | 346 | Darkrend Scythe stacks without refreshing (`AscensionReaperSecondary.cpp`, `rev_20261130_95`) |
| [0013](0013-reliquary-launches-one-soul-bolt-per-stored-soul.md) | 56 | Reliquary of the Lost launches one Soul Bolt per stored soul, live logs first (`AscensionReaperReliquary.cpp`) |
| [0014](0014-masochistic-rage-self-damage-scales-with-attack-power.md) | 280 | Masochistic Rage self damage AP row (`rev_20261130_96`); the landed amount through ADR 1424 |
| [0015](0015-deathstalker-breaks-when-the-reaper-deals-damage.md) | 309 | Deathstalker breaks when the Reaper deals damage (`AscensionReaperSecondary.cpp`) |
| [0016](0016-spectral-summon-threat-goes-to-the-reaper.md) | 47, 355 | Spectral Warden and Spectral Scythe threat goes to the Reaper (`AscensionReaperTalents.cpp`) |
| [0017](0017-reliquary-consumes-shattered-blood.md) | 95 | Reliquary of the Lost consumes Shattered Blood (`AscensionReaperReliquary.cpp`) |
| [0018](0018-spectral-summons-get-warden-of-the-lost-on-arrival.md) | 230 | Spectral summons get Warden of the Lost on arrival (`AscensionReaperTalents.cpp`) |
| [0019](0019-soul-strike-sends-the-spectral-scythes-to-its-target.md) | 45 | Soul Strike sends the Spectral Scythes to its target (`AscensionReaperSpectralScythe.cpp`) |
| [0020](0020-deathstalker-applies-anxiety-to-every-creature-type.md) | 311 | Gate of 0010 removed (`rev_20261130_97`), owner ruling Q-r7-2 |
| [0021](0021-decimate-damage-reaches-its-8-yard-cone.md) | 177 | Decimate damage reaches its 8 yard cone (`AscensionReaperSpellContracts.cpp`), owner ruling Q-r9-1 |
| [0022](0022-jailers-call-scales-with-attack-power.md) | 332 | The Jailer's Call AP row (`rev_20261130_41`) |
| [0023](0023-deathstalker-speed-only-within-range-of-the-mark.md) | 308 | Deathstalker speed only within range of the mark (`AscensionReaperSecondary.cpp`, `rev_20261130_42`) |
| [0024](0024-spiritual-reflexes-dodge-through-its-aura.md) | 207 | Spiritual Reflexes dodge through its 707454 aura (`AscensionReaperReflexes.cpp`; `Unit.cpp` restored, 3.2) |
| [0025](0025-wraithblade-shadow-part-scales-with-attack-power.md) | 348 | Wraithblade's Shadow part AP and SP rows (`rev_20261130_120`, `_121`) |
| [0026](0026-wraithblade-ignores-resistances-and-absorption.md) | 348 | Wraithblade chain carries `AscensionIgnoreAbsorbAndResistance` (`reaper_spell_contracts`) |
| [0027](0027-gravesite-scales-with-attack-power.md) | 142 | Gravesite strike 300979 AP row (`rev_20261130_122`); live 0 events, slope 0.3601 against 0.3597 |
| [0028](0028-harvesting-grounds-pulls-back-at-the-radius-it-leaves.md) | 197 | Harvesting Grounds `Leave` uses the target map's own distance test (`AscensionReaperSpellContracts.cpp`) |
| [0030](0030-soul-infusion-spenders-energize-through-355461.md) | 157, 161, 249, 359 | Soulrend, Doomrend, Requiem and Withering Touch energize through 355461 (`AscensionCustomResourceData.h`), owner Q-ex-1 |
| [0031](0031-tormented-souls-energizes-per-reaped-soul.md) | 37 | Tormented Souls energizes once per consumed Reaped Soul (`AscensionReaperTormentedSouls.cpp`), F-ex-1 |
| [0032](0032-reap-and-soul-infusion-spenders-runic-power-amounts.md) | 157, 161, 249, 359 | Reap gains 200 raw through 359504, the four spenders roll 200..300 (`AscensionReaperRunicPowerGains.cpp`), supersedes the 0030 amount |
| [0033](0033-backswing-reaches-only-reap-and-dirge.md) | 225 | Backswing reaches Reap and Dirge only: `reaper_backswing_reach` and the Dirge gain in `AscensionReaperRunicPowerGains.cpp` |
| [0034](0034-reap-energizes-through-355461.md) | 27, 225 | Reap energizes through 355461 (70..130 raw, 120..180 with Backswing) in `AscensionReaperRunicPowerGains.cpp`, supersedes the Reap part of 0032 |

[ADR 0001](0001-reaper-base-spells-in-extra-spells.md) (amended for Dominion) and
[ADR 0002](0002-reaper-weapon-sets.md) are class-file decisions (no server change);
[ADR 0029](0029-trust-order-live-logs-then-dbc-then-tooltip.md) records the trust order.

### 3.1 SQL files

16 files under `data/sql/updates/pending_db_world/`, 15 `rev_20261130_*`: `_10`, `_11`, `_12` (coefficients, ADR
0003), `_41` (0022), `_42` (0023), `_81` (0004), `_82` (0005), `_83` (0006), `_91` (0010), `_95` (0012), `_96` (0014),
`_97` (0020), `_120`, `_121` (0025), `_122` (0027), and `rev_20261201_30_reaper_client_texts.sql` (client texts,
0035). No `rev_20261130_*` file exists in `origin/main`'s `pending_db_world` at `9c8d5ca0b4` (checked 2026-11-30),
nor `rev_20261201_30_*` (checked 2026-12-01); recheck the names against `main` at PR time.

### 3.2 Shared engine changes

**Resilience on self-inflicted damage ([ADR 1424](../../1424-resilience-does-not-reduce-self-inflicted-damage.md),
owner Q-r7-1 `shared_fix`).** `Unit.cpp` (`CalculateSpellDamageTaken`, `CalculateMeleeDamage`) and
`SpellAuraEffects.cpp` (periodic damage and leech ticks) skip the resilience step when the attacker is the victim.
The ADR's impact search found four reachable self hits in the finished classes' and the Reaper's spells, none on the
changed path except Masochistic Rage. Mentor M-r11-9 asked for the finished-class rerun on the final build: a fresh
generation per finished class, the scenarios naming 552011, plus 573020 (Templar all + stack) and 807339
(Necromancer), `cursed-damage-ignores-resilient-constitution`, `battleground-templar-tuning` and
`reaper-masochistic-rage-power-arms`, compared with 0 alerts expected.

- Finished-class rerun result [RESIL]: **0 alerts**, no regression from ADR 1424. Fresh generations of the nine
  finished classes (Templar also `--stack`) match their committed digests; 15 generated scenarios name 552011, 573020
  or 807339 (Templar 2, Necromancer 9, Primalist 4; no other class has one) plus the three catalog scenarios: run
  `20261130-215708`, VERIFY ALL: PASSED, 18 passed, 0 failed. Compare: Templar 6 ok, Necromancer 9 ok, Primalist 4
  ok; the non-ok verdicts are static tooltip readings (`unmodelled`, `unreadable`) that ADR 1424 does not touch.

**Dodge restoration ([ADR 0024](0024-spiritual-reflexes-dodge-through-its-aura.md), M-r11-8: static proof, no
finished-class rerun).** Commit `4efb4638b0` removes from `Unit::GetUnitDodgeChance` the block that added 707454's
dodge at the roll and returns `ToPlayer()->GetRealDodge()`, as upstream. The removed block ran only when
`getClass() == CLASS_REAPER && HealthBelowPct(35) && HasAura(705436)`; for every other class the function returned
`GetRealDodge()` before and after the change. Per finished class (Witch Doctor 13, Felsworn 14, Witch Hunter 15,
Templar 19, Ranger 21, Necromancer 23, Cultist 25, Sun Cleric 27, Primalist 31): the player dodge roll is unchanged,
because the class is not `CLASS_REAPER`; no rerun is needed. Bloodmage (not in `FINISHED_CLASSES`, section 7) is in
the same case.

## 4. Owner questions and rulings

### 4.1 Answers of 2026-11-30 [OA; DEC]

| Question | Answer | Effect |
|---|---|---|
| Q-c1-3 Soul Harvest 573050 per-level points | first `tooltip_wins`, revised in the chat to `server_wins` (v2) | DBC +49 per-level points kept; 63 and 209 status 2 |
| Q-r2-1 Spirit Chaser critical damage | `dbc_wins` | 15% kept; 100 status 2; client text aligned (ADR 0035) |
| Q-r5-2 Crow's Harvest fragments | `follow_live` | server kept; 61 status 2 |
| Q-r7-1 Masochistic Rage halved by resilience | `shared_fix` | ADR 1424 (section 3.2) |
| Q-r7-2 Deathstalker Humanoid gate | `revert_gate`: the trust-order rule applies retroactively to Reaper decisions | ADR 0020 supersedes ADR 0010; 311 status 2 |
| Q-r9-1 Decimate radius | `radius_8` | ADR 0021 |

Answers of 2026-12-01 (chat) [DEC]:

| Question | Answer | Effect |
|---|---|---|
| Q-ex-1 Runic Power of Soulrend, Doomrend, Requiem, Withering Touch | energize through 355461 (70..130 raw) | ADR 0030 |
| Reap and spender Runic Power amounts (player recollection) | Reap 20 RP, the four spenders 20-30 RP | ADR 0032 supersedes the 0030 amount |
| Backswing reach | Reap and Dirge only (+5 RP), not Thresh, Bloodshatter or Tormented Souls | ADR 0033 |
| Reap Runic Power after review I-3 (DBC facts shown) | Reap returns to the DBC: 355461, 7-13 RP, one gain per cast | ADR 0034 supersedes the Reap part of 0032 |
| F-ex-1 Tormented Souls one gain for three souls | fix: one gain per consumed soul | ADR 0031 |
| Q-ex-2 Red Wake / Hungering Scythe actives | out of scope | none |

No owner question is open.

### 4.2 The trust-order rule (owner, 2026-11-30)

Live logs when they exist, then DBC values, then tooltip text; when the text diverges from the DBC, the server follows
the DBC and the client text is aligned later. Retroactive inside the Reaper, forward for later classes, finished
classes untouched, supersedes O-37 (Sun Cleric ADR 0044) going forward; coefficients and CoA server-side rules take
the tooltip unless live contradicts, and DBC silence is not a contrary value. Recorded in
[ADR 0029](0029-trust-order-live-logs-then-dbc-then-tooltip.md); the common ruling G-44 (amending G-11) and the
paragraph of guide section 4 are proposed in this PR for the owner's review.

### 4.3 Client texts to align

The thirteen texts of the list (4, 45.1, 61, 63/209, 100, 110, 140, 240, 242, 297, 311, 362, 370; P/`text-align.md`)
are aligned to the server values in this PR (owner ruling of 2026-12-01): `rev_20261201_30_reaper_client_texts.sql`
streams them through `coa_client_spell_description`, each the Spell.dbc string with only the wrong value or token
changed ([ADR 0035](0035-reaper-client-texts-state-the-server-values.md)), and `reaper-ruling-client-texts.json`
reads every streamed row on the server. The owner waived the lab render (D-217) for this PR, so the client render of
the new texts is not verified. Claim 142 Gravesite is a server fix (ADR 0027), not a text item; 40 is engine
rounding.

## 5. Tool extensions and gaps

### 5.1 Shared conformance ADRs added during the Reaper pass (provisional numbers)

| ADR | Title |
|---|---|
| [1434](../../1434-a-taken-spell-hit-read-promises-a-reduced-chance-for-spells-to-hit.md) | A taken spell hit read promises a reduced chance for spells to hit |
| [1435](../../1435-a-kept-hit-ratio-sizing-is-capped-at-what-one-scenario-holds.md) | A kept hit_ratio sizing is capped at what one scenario holds |
| [1436](../../1436-a-cast-leech-ratio-can-read-another-damage-spell-and-wait-over-ticks.md) | A cast leech ratio can read another damage spell and wait over ticks |
| [1395](../../1395-a-cost-gate-can-set-auras-on-the-dummy-before-each-gated-cast.md) | A cost gate can set auras on the dummy before each gated cast |
| [1396](../../1396-an-energize-range-can-judge-one-bound.md) | An energize range can judge one bound |
| [1397](../../1397-a-hit-ratio-can-read-heals-on-the-caster-for-casts-at-the-dummy.md) | A hit ratio can read heals on the caster for casts at the dummy |
| [1398](../../1398-a-threat-slope-can-cast-a-stance-before-its-hit.md) | A threat slope can cast a stance before its hit |
| [1399](../../1399-a-charge-recharge-can-prepare-and-clear-its-caster.md) | A charge recharge can prepare and clear its caster |
| [1400](../../1400-a-corpse-fixture-can-be-killed-by-a-named-setup-cast.md) | A corpse fixture can be killed by a named setup cast |
| [1401](../../1401-a-metric-delta-can-require-owned-creature-damage-before-its-reading.md) | A metric delta can require owned-creature damage before its reading |
| [1402](../../1402-a-behaviour-entry-can-refresh-stats-after-its-skills.md) | A behaviour entry can refresh stats after its skills |
| [1403](../../1403-a-metric-delta-can-make-its-setup-casts-in-the-before-phase-only.md) | A metric delta can make its setup casts in the before phase only |
| [1404](../../1404-a-cast-leech-ratio-can-judge-a-periodic-damage-share.md) | A cast leech ratio can judge a periodic damage share |
| [1405](../../1405-a-cost-gate-can-start-at-a-stated-location.md) | A cost gate can start at a stated location |
| [1406](../../1406-a-metric-delta-can-read-the-released-ghost-of-its-caster.md) | A metric delta can read the released ghost of its caster |
| [1407](../../1407-a-metric-delta-can-set-auras-right-after-its-trigger.md) | A metric delta can set auras right after its trigger |
| [1408](../../1408-a-metric-delta-can-walk-a-movable-dummy-out.md) | A metric delta can walk a movable dummy out |
| [1409](../../1409-a-metric-delta-can-have-an-ally-of-the-class-cast-before-its-trigger.md) | A metric delta can have an ally of the class cast before its trigger |
| [1410](../../1410-a-metric-delta-can-read-detection-of-a-second-creature.md) | A metric delta can read detection of a second creature |
| [1411](../../1411-spell-charges-reads-back-and-generate-refuses-an-unclassed-metric.md) | Spell charges read back, and generate refuses an unclassed metric |
| [1412](../../1412-an-aura-keep-rate-can-cast-a-treatment-condition-for-real.md) | An aura keep rate can cast a treatment condition for real |
| [1413](../../1413-a-kill-condition-clause-is-proven-by-a-condition-contrast.md) | A kill condition clause is proven by a condition contrast |
| [1414](../../1414-a-metric-delta-can-read-an-aura-state-before-its-trigger.md) | A metric delta can read an aura state before its trigger |
| [1415](../../1415-a-proc-rate-can-hold-the-dummy-below-its-trigger-health-gate.md) | A proc rate can hold the dummy below its trigger's health gate |
| [1416](../../1416-the-tooltip-reader-takes-lowercase-ap-as-attack-power.md) | The tooltip reader takes lowercase $ap as attack power |
| [1417](../../1417-a-metric-delta-can-set-the-dummy-react-state.md) | A metric delta can set the dummy's react state |
| [1418](../../1418-an-aura-keep-rate-can-consume-on-a-hit-taken.md) | An aura keep rate can consume on a hit taken |
| [1419](../../1419-an-attacker-miss-share-can-check-one-clamp-end.md) | An attacker miss share can check one clamp end |
| [1420](../../1420-excluded-trigger-casts-apply-to-another-event-spell.md) | Excluded trigger casts apply to another event spell |
| [1421](../../1421-the-harness-reads-the-distracted-state.md) | The harness reads the distracted state |
| [1422](../../1422-a-taken-hit-keep-rate-strikes-untriggered-on-a-fresh-aura.md) | A taken-hit keep rate strikes untriggered on a fresh aura |
| [1423](../../1423-a-mean-ratio-can-compare-per-cast-damage-of-two-spells.md) | A mean ratio can compare per-cast damage of two spells |
| [1424](../../1424-resilience-does-not-reduce-self-inflicted-damage.md) | Resilience does not reduce self-inflicted damage (engine, section 3.2) |
| [1425](../../1425-a-proc-trigger-can-be-a-self-cast.md) | A proc trigger can be a self cast |
| [1426](../../1426-a-metric-delta-striker-can-melee-after-its-strikes.md) | A metric_delta striker can melee the caster after its strikes |
| [1427](../../1427-an-attacker-miss-share-can-clear-the-aura-before-every-cast.md) | An attacker miss share can clear the aura before every cast |
| [1428](../../1428-a-metric-delta-can-cast-its-trigger-at-a-far-creature.md) | A metric_delta can cast its trigger at a far creature |
| [1429](../../1429-a-bare-unit-speed-promises-the-run-speed-rate.md) | A bare unit speed promises the run speed rate |
| [1430](../../1430-a-block-extension-trial-can-use-a-cast-trigger.md) | A block extension trial can use a cast trigger |
| [1431](../../1431-a-cast-trigger-extension-trial-can-reset-the-caster-health.md) | A cast trigger extension trial can reset the caster's health |
| [1432](../../1432-cast-leech-ratio-entries-have-a-p5-link-label.md) | cast_leech_ratio entries have a P5 link label |
| [1433](../../1433-a-value-scenario-can-wait-for-a-ground-aura-to-settle.md) | A value scenario can wait for a ground aura to settle |

The finished-class digests matched at the pair preconditions (DEC "PAIR PRECONDITIONS MET"), again on
`a25694d14f` (`snapshots.py check` for the nine finished classes, 2026-11-30), and at the class 30 registration
`98c1b7e0e2` (ten classes, `snapshots/reaper.json` 1749 files, 2026-12-01).

### 5.2 Gaps and observations left to the tool lane

- `aura_amount` on a non-aura effect: `values.py` emits `<rank> aura_amount e<i> #<n>` whenever the effect's
  `EffectApplyAuraName` is nonzero, without checking that the effect applies an aura. Dreadwake 503531 Effect[1]
  (31 WEAPON_PERCENT_DAMAGE with a leftover aura name 133) read 0 against 80; handled by a ledger-only drop
  (`flow/rowE/tool-observation-297.md`, M-r14-3).
- TG-close2-1: the prove fragment judges claim 99 as data because `ledger_evidence` omits `effectiveness_of` subject
  rows; the full-ledger coverage reads behaviour, and the pair counts it (DEC "close2 done").
- Prove pilot sizes are not written back to the class file: the pair's 22 `insufficient_trials` claims came from the
  class file's trials, settled by `min_trials` in `classes/reaper.json` (7f228a8b27) [REC, section A].
- Same-tick energizes: the three Tormented Souls gains land in one server tick; `spell_energize_total` and
  `spell_energize_count` are cumulative and the event stream carries no amounts, so no kind reads each amount
  separately (covered by count 3, total 210..390 and the single-roll entries) [FIXEX].

## 6. Cost

From P/`pair/cost.json` (window from 2026-11-30 10:34 UTC; the controller's own minutes are not counted):

| Role | Agents | Agent-minutes | Output tokens |
|---|---|---|---|
| Author | 47 | 1037.2 | 3,737,390 |
| Fix | 14 | 303.2 | 901,871 |
| Read-only | 20 | 250.3 | 1,000,162 |
| Integrator | 19 | 96.3 | 311,163 |
| Total | 100 | 1687.0 | 5,950,586 (plus 283,004 for the controller) |

The figure was recorded at the pair preconditions (DEC "PAIR PRECONDITIONS MET"); the post-pair parts B to E and the
finishing work are not in it.

## 7. What could not be verified, and observations

- **Soul Strike absolute hit** (M-r14-4). The `soul_strike_damage` control arm reads about 296 per hit (295.77 /
  295.53 in E) against the class hit model's 260.62. The difference is the 823764 spell penetration fixture: the E
  scenarios set 823764 (313 occurrences in each `soul_strike_damage` part file checked), so the dummy does not
  resist, while lot D's `hits-15` scenarios of 500646 hold no 823764 (0 occurrences in `hit-500646-part-1..3` and
  `value-500646`) and read 259.57 / 259.52 against 260.62 with the dummy's resistance. The tool's unresisted model of
  500646 gives B = 295.75 (`flow/rowE/unresisted_b.py`), which E's expected uses. Observation, no change.
- **Harvesting Grounds dummy at the centre** (M-r14-5). On the fixed build the 705413 aura left the dummy standing at
  the centre 8.8 s after the cast in diagnostic run 20261130-210748 (duration 15 s) [FINAL]. No claim reads it; not
  investigated; an issue only on the owner's go.
- **Bloodmage absent from `FINISHED_CLASSES`.** `docs/adr/conformance/bloodmage/` exists and ADR 1424's impact search
  names Bloodmage among the finished classes, but `snapshots.py` registers no Bloodmage digests, so no source-stage
  guard protects its generation. Owner observation (M-r11-13), not changed here.
- **Conformance README list.** The finished-class sentence of `apps/coa-gameplay-test/conformance/README.md` does not
  name the Primalist, which `FINISHED_CLASSES` holds. Observation, not changed here.
- **Backswing on Thresh, Bloodshatter and Tormented Souls** (section 2.5): resolved by the owner ruling of
  2026-12-01 ([ADR 0033](0033-backswing-reaches-only-reap-and-dirge.md)); the talent no longer reaches them (row H).
- Text notes with no measurement change: 296 Dreadwake cone reach (accepted engine behaviour G-29), 331 Lord of Death
  reading (a), 308 Deathstalker wording (TA, "Notes").

## 8. Verdict archive and finishing steps

- Archives, in `~/coa-resources/conformance-archives/reaper/`, off the repository (Ranger Q-r43-1), each with its
  `.sha256`: `reaper-final01-record-layers.tar.zst` (1914369 bytes, sha256
  `8a053983003fc8d422b09fd15f5b2959baa4a79d3dd20cdc2e850be836a44bf3`; every layer A to E, the pair's archive and
  the cycle output) and `reaper-final01-record-layer-F.tar.zst` (567754 bytes, sha256
  `65a866b8d2816f3c492373cf5b3c22a1dd165137af49a014964e6dc9c3a5e388`; layer F, its manifests, the row F re-tally
  scripts and tally, the class file and ledger at `a6050b2740`). The [README](README.md) gives the contents and the
  re-audit steps.
- `FINISHED_CLASSES` / `GENERATIONS` registration of class 30 and `snapshots/reaper.json`: `98c1b7e0e2`; all ten
  finished classes match their digests.
- Before publication (M-r13-4, M-r14-7): final `source --base` and codestyle, ADR (0001-0031, 1395-1436) and SQL
  names rechecked against `main`, the owner's go on the question page; the high-effort review the owner asked for.
