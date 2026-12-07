# Runemaster (class 32) conformance report

Written 2026-12-06 from the working record in `.agents/plans/runemaster-conformance` (P, gitignored, not in the
repository), on the class branch `feat/runemaster-conformance` (merge base with `origin/main`: `91a12e9f5d`, merged
at `a0e37b8d6a`). The class-end pair P-1 ran at `a0e37b8d6a`; one focused rerun set on the same build (R-1, generated
at `b624f96204`) settled the pair's flips and its six unproven claims without a server change. Sections follow guide
9.9 and the Starcaller and Reaper reports' layout. Publication (push, PR) needs the owner's go.

Source key (paths are relative to P unless they start with `docs/`, `src/`, `apps/` or `data/`):

| Tag | File |
|---|---|
| DEC | `decisions.md` (the run log: controller entries C-n, owner answers O-g, O-h, O-i) |
| P1 | `final/p1-report.md` (the class-end pair) |
| R1 | `final/r1-report.md` (the pair's flips and unproven claims, fixed in the class file and ledger) |
| CLOSE | `c1/closing/report.md`, section "Final" (the extra-spell and resource closing check) |
| BASE | `c1/base/report.md` (the failing Runemaster scenarios classified on `origin/main`) |
| M-n | `mentor/m<n>-decisions.md` (mentor batches) |
| COST | `final/cost.json` |
| ADR n | `docs/adr/conformance/runemaster/n-*.md` (Runemaster) or `docs/adr/n-*.md` (shared, provisional 1615-1628) |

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
- Changes against the merge base `91a12e9f5d` (`git diff --name-only`, 95 files before this report): 6 files under
  `src/server/coa/` (four `AscensionRunemaster*`, the shared `AscensionClassMechanics.cpp` and the harness
  `CoAGameplayTest.cpp`), no file of `ENGINE_FILES`, 9 pending SQL files, 20 regression scenarios under
  `apps/coa-gameplay-test/scenarios/`, 40 files under `apps/coa-gameplay-test/conformance`, `run.py` and the
  gameplay-test README, the Runemaster ADR folder and the shared ADRs 1615 to 1628 (`origin/main` highest is 1558 at
  `91a12e9f5d`, fetched 2026-12-06).

## 2. Coverage by final evidence

### 2.1 Count of record

One build, `1f7def36e288f59cee88425b512e7599e8b71fa0af88ab728219961727923bf9` (worldserver sha256, built from
`a0e37b8d6a`; R-1 changed only the class file and the ledger, no rebuild). `conformance.py audit` merges, in order (a
later result replaces the labels of an earlier one):

| Part | Runs (verify_all stamps) | Generated at | Content |
|---|---|---|---|
| P-1 class-end pair | 20261206-211212, 20261206-212139 (3104 scenarios each, all passed) | `a0e37b8d6a` | compare totals ok 1650 / 1650, alert 67 / 66, 2254 labels each; audit 283 behaviour, 140 data, 6 unproven |
| R-1 focused reruns | 20261206-214131, -214250, -214353, -214457, -214559 (110 scenarios each, all passed) | `b624f96204` | the six unproven claims and the five flips: every cited label ok 5 of 5 |

The audit (P `final/coverage-r1.json`): **429 claims, 289 behaviour, 140 data, 0 unproven; not_measured 68;
tool_gaps_pending 0.** Eight labels disagree across the merged results, each the P-1 status against the R-1 status of
the same label (2.3). The verify_all stamps read `VERIFY ALL: INCOMPLETE` by design (exploratory scenarios only).

### 2.2 Counts by evidence

| Evidence | Claims |
|---|---|
| Behaviour (a landed-hit, rate or contrast read on the pair or the reruns) | 289 |
| Data (every cited label a data readback, judged ok or tolerated) | 140 |
| Unproven | 0 |
| Total | 429 |

The guide's five final statuses have no ledger field (guide 9.4); this report counts by the audit's evidence. The
behaviour claims are status 1. No claim carries a status-2 record of its own: the owner rulings of section 4 changed
the server or the expectation, and the claims they touch were then proven on behaviour. The 140 data claims cite
only data labels with no alert (206 label verdicts ok, 1 tolerated); the most frequent label sets are `effect_value`
alone (60 claims), `effect_value` with `spell_duration` (12), `effect_value` with a `behaviour_metric_delta` that the
audit counts as data (11) and `spell_duration` alone (10). The mentor accepted some of them as data by name (claim
120, M-9-2; 182 and 253, M-10; 5, 186, 196, 206, 208, 209 and 322 stay data, M-10). Whether every one of the 140
meets the status-3 rule of a second, different design (G-24) is not recorded per claim in the working record; which
status the count of record gives them is the owner's call.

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

### 2.4 Uncited generated alerts

The merged audit holds 65 alert verdicts, none cited by a claim, all data readbacks (`aura_amount` 20,
`effect_value` 14, `aura_duration_ms` 13, `aura_amplitude_ms` 13, the effect labels `e0`/`e1`/`e2` 5). No alert is
on a ledger label.

### 2.5 Extra-spell coverage and resource generators [CLOSE]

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
scenario through `tools/verify_all.py`. [ADR 0004](0004-runemaster-server-fixes-f-1-to-f-21.md) records them in one
grouped ADR, a row per fix, with cause, change, regression scenario and commit; one line each here.

| Fix | Claim | Change (files, commit) | Regression scenario |
|---|---|---|---|
| F-1 | 414, 426 | Cryobrand 807822, Glacial Rune 805730 (and 804060, 807114) capped at 8 s on players (`AscensionRunemasterTalents.cpp`; `d7ca387748`) | `runemaster-cryobrand-player-duration`, `runemaster-glacial-rune-player-duration` |
| F-3 | 223 | Unleashed Flame Glyph 520097 direct 0.35 spell power (SQL `rev_20261206_01`; `abbf075e3f`; Q-rm-3) | `runemaster-flame-glyph-direct-sp-coefficient` |
| F-4 | 238 | Elements, Heed My Call! 706670 mask covers Hurricane's strike 645437 (`AscensionRunemasterTalentMechanics.cpp`; `c8219575d1`) | `runemaster-heed-my-call-hurricane-crit-damage` |
| F-6 | 246 | Runeblade recharge 5 s from `SpellChargesCategory` 110, override removed, text aligned (`AscensionClassMechanics.cpp`, SQL `rev_20261206_04`; `c7178d7e32`; Q-rm-5) | `runemaster-runeblade-recharge-5s` |
| F-7 | 10 | Primordial Pulse 520111 direct 0.3 spell power (SQL `rev_20261206_02`; `6345864375`; Q-rm-4) | `runemaster-primordial-pulse-sp-coefficient` |
| F-8 | 303, 304 | Hoarfrost 801104 `ap_dot_bonus` 0.33 (SQL `rev_20261206_03`; `d1bf533bf1`; Q-rm-4) | `runemaster-hoarfrost-ap-coefficient` |
| F-10 | 103 | Sky and Stone 560053 `spell_proc` row (SQL `rev_20261206_05`; `d086d9045c`; Q-rm-6) | `runemaster-sky-and-stone-earth-proc` |
| F-11 | 401, 405, 406 | Expansive Engraver 807496 Earth leg, +10% per landed target, cap 5 (`AscensionRunemasterSecondary.cpp`; `d8fdaa76ea`) | `runemaster-expansive-engraver-earth-targets` |
| F-12, F-20 | 310 | Runic Tattoos: Water energize 504679 on a landed Primordial Blast, for every Water tattoo holder (`AscensionRunemasterManuscription.cpp`; `71cd012214`, `3f28d3dbdc`) | `runemaster-water-tattoo-primordial-blast-mana` |
| F-13 | 126 | Leyline Adjustment 561265 threat redirect unregistered on aura removal (`AscensionRunemasterSecondary.cpp`; `1abd44fa14`) | `runemaster-leyline-adjustment-redirect-ends` |
| F-14a, F-14b | 23, 150, 157 | Frigid Blast 500118 0.65 spell power; Ice Engraving 653217 0.36 / 0.24, Arcane Engraving 653263 0.3 / 0.05 (SQL `rev_20261207_01`, `_02`; `42546e885c`; Q-rm-7) | `runemaster-frigid-blast-sp-coefficient`, `runemaster-ice-arcane-engraving-scaling` |
| F-15 | 39 | Power Engraving 500296 limited to 5 allies (aura script in `AscensionRunemasterSecondary.cpp`, SQL `rev_20261207_03`; `32851afcb4`; Q-rm-8) | `runemaster-power-engraving-target-cap` |
| F-16 | 323 | Melting Runes 803013 converted to damage done versus the Frozen aura state (`AscensionRunemasterTalentMechanics.cpp`; `d8a8612e81`) | `runemaster-melting-runes-frozen-firebrand` |
| F-17 | 288 | Convergence 560241 direct 0.3 spell power, `ap_bonus` 0.2 (SQL `rev_20261207_04`; `3f28d3dbdc`, `4412be5856`; Q-rm-11) | `runemaster-convergence-bonus-coefficients` |
| F-21 | 376 | Primordial Fury 806543 Runeblade strikes 6 in all, against the DBC (`AscensionRunemasterTalentMechanics.cpp`, class file `effect_overrides`; `0260255f42`; Q-rm-10 B) | `runemaster-primordial-fury-runeblade-six-targets`, `runemaster-primordial-fury` |

Investigated without a server change (ADR 0004): F-2 (harness artefact), F-5 (crit aura in the fixture), F-9
(resisted triggers), F-18 and F-19 (incorrect tests; regression scenarios
`runemaster-resonance-rune-ally-dispel-count` and `runemaster-air-engraving-real-cast-single-haste` added).

### 3.1 SQL files

Nine files under `data/sql/updates/pending_db_world/`, all new: `rev_20261206_01` to `_05` and `rev_20261207_01` to
`_04`, all `runemaster_*`. `rev_20261206_04` is the only `coa_client_spell_description` change (Runeblade "5 sec
recharge", Q-rm-5 A). `origin/main` at `91a12e9f5d` already holds `rev_20261206_01_worldforged_mpqviewer_check.sql`,
which shares the `rev_20261206_01` prefix with `rev_20261206_01_runemaster_flame_glyph_direct_coefficient.sql`; the
names differ. Recheck the names at PR time. The files need the `sql-change-authorized` label.

### 3.2 Shared files

- No file of `ENGINE_FILES` (guide 14.5) is in the diff.
- `src/server/coa/AscensionClassMechanics.cpp` (shared CoA file, F-6): the removed override applied to the Runeblade
  root 707141 only.
- `src/server/coa/CoAGameplayTest.cpp` (shared harness file, ADR 1622): the read-only item enchantment duration read, a
  G-39 tool extension (mentor M-6-4).

A shared CoA file makes the source stage print the advisory rerun of every finished class (guide 14.5, ADR 1439). The
mentor's plan (M-9, M-13-4 step 8) replaces it by the short rerun of the Ranger, Starcaller and Reaper; its result is
section 8.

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
| Q-rm-9 | Primordial Pulse keeps hitting every enemy, only the text "up to 5" changes? | A | no game change; text gap listed (4.2) |
| Q-rm-10 | Primordial Fury 806543: 5 strikes in all (DBC) or 6 (text, "5 additional")? | B, 6 in all | F-21, server against the DBC (below) |
| Q-rm-11 | Convergence 560241 0.3 SP and 0.2 AP? | A, SQL authorized | F-17 |
| Q-rm-12 | Align the contradicting client texts in this PR? | B, list only | text gaps listed in the PR (4.2), separate text PR |

No owner question on a claim is open.

**Server against the DBC (Q-rm-10 B).** Primordial Fury 806543 Effect[2] (`SPELLMOD_JUMP_TARGETS` on Runeblade,
BasePoints 4) gives five targets in all; the text "up to $s3 additional enemies" reads six. No live log holds an event
of 806543, so the trust order (live logs, then DBC, then text; owner rule of 2026-11-30, G-44) would have kept the DBC.
The owner ruled six in all as an explicit exception, not a precedent for other classes [ADR 0003].

### 4.2 Client texts to align (Q-rm-12 B) [M-14-3; ADR 0003]

For a later client description PR, after the owner's go; nothing of it changed here:

- 424 Glacial Rune 807842 explosion: the text counts the per-level points twice (DBC 128.9 at level 60).
- 289 Smolder 502628: the text follows another effect order than the DBC.
- 257 / clause 23: "1.65" against a coefficient of 0.975 (707654 adds 50% to 0.65).
- 103 Sky and Stone: "next 10 attacks" against an aura of 10 s without charges.
- 803785 Runic Tattoos: Water: `$?s500309[...Primordial Blast restores...]` is unconditional since F-20; `$/2;s2%` shows
  10% where 300581 `$s2` gives 250%.
- 502827 and 502834: `$?s500309[ and generates a Glyph]` should test 92152.
- Primordial Pulse (Q-rm-9 A): "to up to $520111i enemies inside" becomes all enemies inside.

Not on the list: the Q-rm-10 text (B chose the server value), the Q-rm-11 text (A chose the server data) and Runeblade
"6 sec" (aligned by Q-rm-5).

## 5. Tool extensions and gaps

### 5.1 Shared conformance ADRs added during the Runemaster pass (provisional numbers 1615-1628)

All fourteen are `proposed`, with provisional numbers; guide 14.4 renumbers a PR's shared ADRs to the next free numbers
just before merge. They were written as 1560-1573 while `origin/main` ended at 1558; when `origin/main` 8c9f01a522
(ends at 1610) was merged on 2026-12-07 those numbers collided with main's 1560-1573, so they were renumbered to
1615-1628 (old number + 55), with every reference in the class file, the guide pages and the ADR files. The lane T ADRs
1611-1614 did not collide.

| ADR | Title |
|---|---|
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

### 5.2 Gaps and observations left to the tool lane

- `tool_gaps_pending` is 0 in the final audit.
- G2 (M-11-6): a `hit_ratio` with a stacked aura set before each trial reads 0.8 of the bonus. Tool note, no lane T
  item.
- `target_health_pct` on an enemy player passes the Python validation but the C++ step refuses it ("Health threshold
  target must be a creature"); claims 159 and 160 were proven with a real Elemental Burst instead (P
  `c1/lot-e/gaps.md`, item 13).
- `bonus_data.py` does not model a multi-school mask (claim 288, mask 84): the data label was replaced by a behaviour
  read; the extension was left out as a shared tool change for one label (M-14-1).

## 6. Cost

From COST (window from 2026-12-05 18:00 UTC to the class-end pair preconditions; R-1 and this finishing session are not
in it):

| Role | Agents | Agent-minutes | Output tokens |
|---|---|---|---|
| Author | 67 | 1789.9 | 4,267,071 |
| Integrator | 15 | 259.5 | 424,006 |
| Fix | 1 | 20.4 | 47,081 |
| Read-only | 1 | 4.4 | 31,972 |
| Total | 84 | 2074.2 | 4,770,130 (plus 206,896 for the controller) |

Input tokens: 1,148,294,238 for the agents, of which 1,124,939,629 cache read; 77,556,982 for the controller. The
roles are the ones `conformance.py cost` assigned from the transcripts.

## 7. What could not be verified, and observations

- **Client tooltip of Primordial Fury after F-21.** The client `Spell.dbc` keeps 806543 Effect[2] BasePoints 4; whether
  the client tooltip shows "5" for `$s3` after the server change is not checked against the client set or in a client.
- **Pre-existing failing scenarios** [BASE; DEC C-48]: `runemaster-genesis`, `runemaster-frigid-fusion-5617`,
  `runemaster-ice-engraving-native-momentum-6354` and `runemaster-runic-omen-empower-consume-7456` fail on
  `origin/main` (classified at `716054a1a1`) with the same assertions and value bands as on the branch;
  `runemaster-windsage` passed 1 of 4 on `origin/main` (ratios 0.72, 0.65, 0.60, 0.62 against a 0.72 minimum).
  Not branch regressions, not changed here.
- **712334 `hit_mean`** reads about +0.8% over the school model 458.99 (462.69, 460.59, 464.07, 463.2, 459.4, 463.2,
  462.4, 460.8): ok or tolerated, which is conformant; cited by no claim. Closing it would need a model change [R1].
- **Polymorphed ally and Resonance Rune 803679**: a polymorphed ally loses only Polymorph 118 to the dispel, while
  non-CC magic debuffs lose three per cast. Live removals were non-CC; kept as an observation (M-13-3, P
  `c1/lane-f/report.md`).
- **G2 stacked-aura `hit_ratio`** reads 0.8 of the bonus (5.2).
- **`target_health_pct` refused on players** (5.2).
- **Power Engraving's five allies** (F-15): which five allies keep the aura is not fixed. **Sky and Stone's Air leg**
  (F-10): its regression scenario drives the Earth leg only; the class file proves the Air leg through 653226 cast
  directly.
- **Flaky labels**: 653219 `payload_hit` (two hits in some runs, fixture cause found in R-1) and 524930
  `considered_frozen` (timing race, fixed in R-1); `runemaster-cryobrand-player-duration` failed 2 of 7 runs
  (DEC C-35) and once more in a batch run (DEC C-51).
- Runtime scope: every gameplay run used the accelerated simulated clock.

## 8. Verdict archive and finishing steps

- Archive, in `~/coa-resources/conformance-archives/runemaster/`, off the repository (29 MB unpacked, the pair's
  manifest alone 11 MB), with its `.sha256`: `runemaster-p1-verdict-set.tar.zst` (669080 bytes, sha256
  `1c4f16d96acbf5cf521c983c1916f4c4beba0ab841ce47f1be056525799bd34d`). The [README](README.md) gives the contents and
  the re-audit command; a re-audit from the unpacked archive reproduces 429 / 289 / 140 / 0 (checked 2026-12-06).
- `FINISHED_CLASSES` and `GENERATIONS` register class 32 with its digest file `snapshots/runemaster.json` (3134
  generated files) in the commit that adds this report. No file owned by another class names the Runemaster (the files
  that do, `AscensionCompat.cpp`, `AscensionItemLadder.cpp`, `CoAScriptLoader.cpp` and `AscensionClassMechanics.cpp`,
  are shared), so `tools/coa_file_classes.json` is unchanged.
- Count of record of `runemaster/all` in a records map: not added. Which compare output is recorded (the archived P-1
  outputs are candidates) and where the map lives are the owner's call (O-4, ADR 1438).
- Finished-class short rerun (Ranger, Starcaller, Reaper; `rerun --short --records P/final/records-map.json --class 21
  --class 26 --class 30`): run separately (R-S); its `SHORT:` lines are reported in the PR.
- Before publication: `verify_all.py --stages source --base origin/main`, the codestyle linters on the changed C++
  and SQL, the owner's go on push and PR.
