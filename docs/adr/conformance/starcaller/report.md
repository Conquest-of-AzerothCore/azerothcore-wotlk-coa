# Starcaller (class 26) conformance report

Written 2026-12-02 from the working record in `.agents/plans/starcaller-conformance` (P, gitignored, not in the
repository), on the class branch `feat/starcaller-conformance` (merge base with `origin/main`: `538faa963f`, after
PR #14550 and #14551). The class-end pair P-1 ran at `bcf95c0424`; two focused rerun sets on the same build (R-1 at
`7e5fb6cd4d`, F-1 at `8858a4f653`) fixed the pair's flips and the two risks R-1 named, without a server change.
Sections follow guide 9.9 and the Reaper report's layout. Publication (push, PR) needs the owner's go.

Source key (paths are relative to P unless they start with `docs/`, `src/`, `apps/` or `data/`):

| Tag | File |
|---|---|
| DEC | `decisions.md` (the run log, cited by its entry C-n) |
| RUL | `decisions.json` (`rulings`: the status-2 records; `held` is empty) |
| P1 | `final/p1-report.md` (the class-end pair) |
| R1 | `final/r1-report.md` (the pair's flips, fixed in the class file and ledger) |
| CLOSE | `closing/final.md` (the extra-spell and resource closing check) |
| CA | `closing-alerts.md` (the closing alert routes) |
| TA | `text-align.md` (client texts to align) |
| OA | `questions/owner-answers-2026-12-02.txt` (owner answers on the question page) |
| M-n | `mentor/m<n>-decisions.md` (mentor batches) |
| COST | `final/cost.json` |
| ADR n | `docs/adr/conformance/starcaller/n-*.md` (Starcaller) or `docs/adr/n-*.md` (shared, provisional 1441-1470) |

## 1. Scope

- The class: Starcaller (class 26), level 60, 477 claims in the ledger
  `apps/coa-gameplay-test/conformance/classes/starcaller_clauses.json` (497 rows: 477 of kind `claim`, 20
  `no_claim`, counted from the file).
- Base spells and weapon sets: 33 `extra_spells` and 1 `excluded_extra_spells` (552011 Resilient Constitution)
  [ADR 0001, amended for Lunar Phase 524781]; six weapon sets, Moon Guard (default), Sentinel, Moon Priest, Warden
  and the two fixed-damage sets Sentinel fixed and Warden fixed [ADR 0002].
- `audit-extra --class 26 --strict` at `bcf95c0424`: `advancement=207 extra=33 excluded=1 stock=8 unchained=0
  unaccounted=0 missing_dbc=0` [P1].
- DBC set for every verdict: the server set at `/srv/coa/server-data/dbc`, Spell.dbc sha256 `4e4ed9ba...`.
- Changes against the merge base `538faa963f` (`git diff --name-only`, 120 files): 7 files under `src/server/coa/`
  (all `AscensionStarcaller*`), the engine files `StatSystem.cpp` and `SpellAuraEffects.cpp`, one pending SQL file,
  60 files under `apps/coa-gameplay-test/conformance`, the Starcaller ADR folder and the shared ADRs 1441 to 1470
  (`origin/main` highest is 1440 at `374b22cf5e`, fetched 2026-12-02).

## 2. Coverage by final status

### 2.1 Count of record

One build, `9b4b47555cd13974b496c99318a4f12c5e1c92edcbebc6428f4b63c9351876c8` (worldserver sha256, built from
`bcf95c0424`; no C++ change after it). `conformance.py audit` merges, in order (a later result replaces the labels
of an earlier one):

| Part | Runs (verify_all stamps) | Generated at | Content |
|---|---|---|---|
| P-1 class-end pair | 20261202-120841, 20261202-122705 (2065 scenarios each, all passed) | `bcf95c0424` | compare totals ok 1949 / 1944, alert 173 / 177, 2765 labels each |
| R-1 focused reruns | 20261202-125455, -125614, -125654, -125733, -125813 (5 scenarios each) | `7e5fb6cd4d` | 570231 reflect_drain, 707554 moonflow_ratio, 805356 drain_swing, 502339 value: ok 5 of 5 |
| F-1 focused reruns | 20261202-130746, -130825, -130905, -130944, -131024 (3 scenarios each) | `8858a4f653` | 704759 moonflow_ratio (1.0956..1.1042), 805356 drain_count (1), drain_amount (5739): ok 5 of 5 |

Each focused set enters the audit as its `-focused` copy: the verdicts of the listed scenarios that are not
`unmeasured`. The audit (P `final/coverage-f1.json`): **477 claims, 476 behaviour, 0 data, 1 unproven;
not_measured 0; tool_gaps_pending 0.** The one unproven claim is row 325 (800506 Sentinel Glaive), settled by its
recorded status 2 (section 2.3). Four labels disagree across the merged results: the three R-1 labels (P-1 run 2
judged the previous scenario version; all five reruns read ok) and 806811 `effect_value e0 #0`, which no claim cites
(section 2.4).

### 2.2 Counts by status

| Status | Meaning (guide section 2) | Claims |
|---|---|---|
| 1 | Behaviour proven | 476 |
| 2 | Conformant by a recorded rule or owner ruling, without behaviour proof | 1 (row 325) |
| 3 | Data conformant, no behaviour route | 0 |
| 4 | Not observable on the server | 0 |
| 5 | Awaiting owner | 0 |
| Not final | | 0 |
| Total | | 477 = 476 + 1 |

Fifteen claims carry a status-2 record in RUL (2.3). Fourteen of them also have the behaviour proof of the server
value they keep, so the table counts them under status 1. The Reaper report counts every claim with a status-2
ruling as status 2; read that way the Starcaller reads 462 status 1 and 15 status 2. Which reading the count of
record uses is the owner's call.

### 2.3 Status-2 records and their rulings

All fifteen records cite the owner's trust-order rule of 2026-11-30 (G-44: live logs, then DBC, then tooltip; the
server follows the DBC and the client text is aligned later, TA) [RUL].

| Row | Spell | Server value kept | Source |
|---|---|---|---|
| 9 | 300252 Second Moon | comet 520422: primary tier Effect[0] + Effect[2], secondary tier Effect[2] (708 / 204 at level 60) where the tooltip describes one tier | M16-3, ADR 0015 |
| 65 | 520739 Trueshot | Scattered Star 804995 per-level points: 73 or 74 at level 60 where `$804995m1` reads 7.5 | M-2 |
| 111 | 572416 Aspect Mastery | Aspect of the Stars strike 63 per hit (DBC value as the stock engine applies it), tooltip 46.19 | M14-1 |
| 130 | 574360 Aspect of the Moonwell | as row 65 | M-2 |
| 135 | 575038 Moonflow | as row 65 | M-2 |
| 219 | 704389 Aspect Mastery | Aspect of the Stars strike 49 per hit against the tooltip text | M14-1 |
| 312 | 502292 Celestial Strike | Effect[1] 153..175 added after the weapon percent where the text shows `$m2/($m1/100)` = 145.71 | Q-sc-5 A, ADR 0019 |
| 313 | 502292 Celestial Strike | `$562714m2` shown as 20, the server delivers 20 + (60 - 1) = 79 | C-26, ADR 0005 |
| 325 | 800506 Sentinel Glaive | 0.03 x maximum mana added where the text names a maximum-mana term without a number | M6-2; unproven, the alert stays as evidence |
| 356 | 502339 Lunar Lance | as row 65 | M-2 |
| 388 | 804469 Starfire Shot | as row 65 | M-2 |
| 398 | 801996 Starburst | 0.5 x block value and 0.05 x maximum mana on the hit; the tooltip shows only 2 + 0.3 SP + 0.15 AP | Q-sc-1 A and Q-sc-7 A, ADR 0016 |
| 448 | 805527 Starcaller Range Passive | the +15 yd range effect; "Gives Celestial Strike a chance to proc Scattered Stars" is not delivered and not contradicted by live logs | M-1-A2 |
| 453 | 806811 Starsweep | the roll with the 2 levels of EffectRealPointsPerLevel 1.0 above BaseLevel 58, where `$m1` reads 226..229 | trust-order rule |
| 455 | 806811 Starsweep | as row 65 | M-2 |

### 2.4 Uncited generated alerts

197 uncited alert verdicts at the closing check (CLOSE section 4, M15-3): 166 data readbacks on labels the manifest
generates, none quoting a ledger clause, and 31 older verdicts on labels the class file no longer generates (17
behaviour, 14 data). The class-end pair adds one uncited flip: 806811 `effect_value e0 #0` reads 260..263 in every
run while the compare model expects 258.1..261.1 (it omits the EffectRealPointsPerLevel 1.0 above SpellLevel 58, the
row 453 record), so it alerted in 5 of the 7 runs of P-1 and R-1 [R1]. No alert is on a ledger label except 800506
`effect_value e1 #0` (row 325, kept as evidence) [CA].

### 2.5 Extra-spell coverage and resource generators

The closing check ran on `f5b2e5fdfd` and found six blockers; all were closed before the pair (DEC C-107 to C-111):
row 9 status-2 record and the linked `comet_extra_dmg`, row 398 unheld after Q-sc-7, row 378 `regen_x3` (17.50 ->
52.50), row 99 400% weapon part (Lunar Combatant 1:1, +4090 against 4000), Starsweep 806811 gain count 2, and the
closing-alert routes. The 33 extra spells map to 88 claims, all with behaviour evidence. Every resource generator the
tooltips announce has an exact-amount label and, where the tooltip implies several gains, an exact gain count
(CLOSE section 3).

## 3. Server fixes and their evidence

Each fix followed guide 7: a reproduced alert, the four criteria, the mentor's GO or the owner's ruling, the pre-fix
alert shown on the old build and a post-fix pair. The ADR holds the evidence; one line each here.

| ADR | Fix (files, commit) | Evidence |
|---|---|---|
| [0003](0003-moonlit-slumber-breaks-on-damage-not-on-its-drain.md) | Moonlit Slumber 805546 keeps its TAKE_DAMAGE break; its leech 805547 gets SPELL_ATTR4_DAMAGE_DOESNT_BREAK_AURAS, which the mana-leech tick now honours (`AscensionStarcallerContracts.cpp`, `SpellAuraEffects.cpp`; 77d09b07cc, 6dde1567dc) | pair 9/9 ok; none of the other 114 mana-leech spells carries ATTR4 or TAKE_DAMAGE (DEC C-21) |
| [0004](0004-starfire-burn-keeps-its-dbc-duration.md) | Starfire burn 561122 keeps its DBC 6 s duration (`Contracts.cpp`; ef2bec79b0) | pair ok (C-19) |
| [0005](0005-celestial-strike-energize-casts-its-dbc-donor.md) | Celestial Strike energizes through 562714: 335 = 256 + 79 in two events at level 60 (`Abilities.cpp`; ba6df8d4c1) | defect shown, pair 6/6 ok (C-26) |
| [0006](0006-avatar-of-vengeance-keeps-its-unit-target.md) | Avatar of Vengeance 680822 keeps its unit target; teleport and DoT 531757 land (`Contracts.cpp`; edebc54761) | defect shown, pair 6/6 ok (C-26) |
| [0007](0007-arrow-of-the-goddess-applies-scattered-stars.md) | Arrow of the Goddess 563725 applies Scattered Stars (`Abilities.cpp`; 0111e44833) | defect shown, pair ok (C-44) |
| [0008](0008-umbral-blade-attack-power-coefficient-per-rank.md) | Umbral Blade attack power 0.20 at rank 1, 0.22 at ranks 2-5 (`AscensionStarcallerData.h`; de1da81e8a) | pre-fix alerts, pair p6c 16 ok x2 (C-53) |
| [0009](0009-maievs-guard-strikes-inherit-the-resolved-hit.md) | Maiev's Guard 807672 strikes inherit the resolved Astral Blade hit (`Contracts.cpp`; 9e709311e1) | pre-fix 0.69 of the hit, live 0.40 + 0.20; pair p6c (C-53, M-9) |
| [0010](0010-scattering-blades-chance-counts-its-modifier-once.md) | Scattering Blades adds its chance once (`AscensionStarcaller.cpp/.h`; dc04b379a4) | fixed fixture 0.30 before, 0.20 after (C-59) |
| [0011](0011-moonwell-factors-follow-the-aspect-amounts.md) | Aspect of the Moonwell factors are `1 + Amount(574360)/100` (`AscensionStarcaller.cpp`, `Abilities.cpp`; 33789e8769) | 157.5 +- 1.58, mana 441 (C-59) |
| [0012](0012-moonflow-consumes-within-its-dbc-radius.md) | Moonflow consumes stars within the 680803 radius (`Abilities.cpp`; a77b8a345c) | 0 -> 73.5 at 35 yd, pair p8c 10/10 x2 (C-65) |
| [0013](0013-flow-of-waters-owl-on-every-critical-moon-arrow.md) | Flow of Waters 560539 proc Chance 100 (`rev_20261202_60_starcaller_flow_of_waters_chance.sql`; e0ab82fdc5) | live 15/15; regression owl_per_crit 10/10, owl_non_crit 0/0 (C-65) |
| [0014](0014-new-moon-carries-the-moonwell-cooldown-cut.md) | New Moon 800394 carries 800385, the Moonwell cooldown cut (`AscensionStarcallerAuras.cpp`; 96a7e92b2b) | 119401 -> 89402, pair 17/17 x2 (C-93) |
| [0015](0015-second-moon-keeps-its-two-dbc-damage-tiers.md) | The 520422 tier merge is deleted: two DBC damage tiers (`Contracts.cpp`; 2b2c61c6e5) | target 708 / 6708, extra enemy 204, pair 17/17 x2 (C-93) |
| [0016](0016-starburst-scales-with-block-value-and-five-percent-of-maximum-mana.md) | Starburst maximum mana coefficient 0.05, block value term kept (`AscensionStarcallerData.h`; 21feb6ff38) | pre-fix 82, post-fix 159, +500 per 10000 mana, pair p11c 9/9 x2 (C-110) |
| [0017](0017-hunters-sight-keeps-three-percent-hit.md) | No server change: Hunter's Sight keeps +3% hit under Aspect of the Huntress | row 91 miss-rate entry (C-100) |
| [0018](0018-lunar-combatant-adds-all-spell-power-to-weapon-damage.md) | Lunar Combatant adds spell power 1:1 to weapon damage: `* .2f` removed (`StatSystem.cpp`; e27020b765) | pair p10c 35/35 x2 (C-101) |
| [0019](0019-starfire-shot-moonblade-and-celestial-strike-add-flat-damage-after-weapon-percent.md) | `AscensionFlatAfterWeaponPercent` on 801978, 801125, 800496 (`Contracts.cpp`; 7c7a288a29) | Starfire Shot +920, Moonblade 3155; pair p10c (C-101) |
| [0020](0020-lunar-charge-takes-its-distance-bonus-from-shooting-star-stacks-only.md) | Lunar Charge distance multiplier and its state removed (5 `AscensionStarcaller*` files; 2f45dd4524) | pair p10c (C-101) |

### 3.1 SQL files

One file under `data/sql/updates/pending_db_world/`: `rev_20261202_60_starcaller_flow_of_waters_chance.sql`
(ADR 0013). No `rev_20261202_60_*` file exists in `origin/main` at `374b22cf5e` (checked 2026-12-02); recheck the name
at PR time. The file needs the `sql-change-authorized` label.

### 3.2 Shared engine changes

- `SpellAuraEffects.cpp` (ADR 0003): the periodic mana-leech tick honours SPELL_ATTR4_DAMAGE_DOESNT_BREAK_AURAS and
  excludes its own spell id when it breaks TAKE_DAMAGE auras, as `Unit.cpp` already does for direct damage.
- `StatSystem.cpp` (ADR 0018): the Lunar Combatant weapon term, gated on a Starcaller with 805828.

Both are `ENGINE_FILES` (guide 14.5): the source stage prints the rerun of every finished class. It was not run
(section 8).

## 4. Owner questions and rulings

### 4.1 Answers of 2026-12-02 [OA; DEC C-90, C-106]

| Card | Spell (row) | Answer | Result |
|---|---|---|---|
| Q-sc-1 | Starburst 801996 (398) | A: match live, about 7% of maximum mana, drop the block value term | refined by Q-sc-7 |
| Q-sc-2 | Hunter's Sight 561022 (91) | A: keep +3% hit under Aspect of the Huntress | ADR 0017, no server change |
| Q-sc-3 | Lunar Combatant 805828 (460) | A: weapon damage +1 per spell power point | ADR 0018 |
| Q-sc-4 | (claim 284) | withdrawn before it reached the owner: settled by derivation from Q-r1b-1 (M-11) | no card |
| Q-sc-5 | Starfire Shot 804469 (386), Moonblade (405), Celestial Strike (312) | A: the Arcane part is added after the weapon percent | ADR 0019; row 312 status 2 |
| Q-sc-6 | Lunar Charge 805006 (142) | A: data bonus only, remove the code distance multiplier | ADR 0020 |
| Q-sc-7 | Starburst 801996 (398) | A: keep 0.5 x block value, maximum mana coefficient 0.05 (live shows block value used: 4 casts under Blanket of Stars about 15% harder, M-17) | ADR 0016; row 398 status 2 |

No owner question on a claim is open.

### 4.2 Client texts to align [TA]

For the client description follow-up PR, after the owner's go:

- 805527 Starcaller Range Passive: text "Gives Celestial Strike a chance to proc Scattered Stars." against the +15 yd
  effect.
- Scattered Star 804995 and its users: per-level points not in the tooltip (G-44; rows 65, 130, 135, 356, 388, 455).
- Trueshot: the tooltip omits the per-level 2 points.
- Celestial Strike 502292: `$562714m2` likely rendered 20 against the server's 79 at level 60 (client check
  pending); the `$m2/($m1/100)` = 145.71 term against the 153..175 added after the weapon percent (Q-sc-5): show
  `$m2`.
- Sentinel Glaive 800506 effect 1: the text names a maximum-mana term without a number; the server adds 0.03 x
  maximum mana.
- Aspect Mastery 572416 and 704389: strike effectiveness 63 / 49 from the DBC masks; the text implies 46.19 / 42.34.
- 805543: its own text says "Restores $s2% of your Missing Mana"; Rally The Sentinels says "maximum mana"; the label
  follows Rally.
- Second Moon 300252: the tooltip describes one damage tier; DBC and live give two.
- Starburst 801996: the text shows 2 + 0.3 SP + 0.15 AP only; the hit also adds 0.5 x block value + 0.05 x maximum
  mana (live fit, logs 11 and 158): show both terms.

## 5. Tool extensions and gaps

### 5.1 Shared conformance ADRs added during the Starcaller pass (provisional numbers 1441-1470)

All thirty are `proposed`, with provisional numbers; guide 14.4 renumbers a PR's shared ADRs to the next free numbers
just before merge. `origin/main` ends at 1440 (fetched 2026-12-02), so 1441-1470 do not collide today; no
renumbering was done.

| ADR | Title |
|---|---|
| [1441](../../1441-passive-probes-skip-disabled-foreign-effects.md) | Passive probes skip a target effect listed in `disabled_foreign_effects` |
| [1442](../../1442-power1-reads-the-measured-maximum-mana.md) | `$POWER1` reads the caster's measured maximum mana |
| [1443](../../1443-opt-in-bonus-healing-and-damage-multiplier-tooltip-readers.md) | Opt-in `$BH` and `$fN` tooltip readers per class file |
| [1444](../../1444-cost-gate-cast-end-and-pushback-placement.md) | Cost gates timed from the cast end; pushback dummy placement and target auras |
| [1445](../../1445-value-reads-the-effect-carrying-the-coefficients.md) | Value scenarios read the effect that carries the coefficients |
| [1446](../../1446-peaceful-resurrect-reads-the-aura-on-the-revived-ally.md) | Peaceful resurrect reads the aura on the revived ally |
| [1447](../../1447-flat-chance-rate-counts-restored-spell-charges.md) | Flat chance rate counts restored spell charges |
| [1448](../../1448-cooldown-trials-may-stop-the-auto-attack.md) | Cooldown trials may stop the auto attack |
| [1449](../../1449-crit-rate-casts-another-spell-on-a-prepared-target.md) | Crit rate casts another spell on a prepared target |
| [1450](../../1450-flat-chance-rate-sums-chained-trial-hits.md) | Flat chance rate sums chained trial hits |
| [1451](../../1451-cost-gate-clears-the-gated-spells-excluding-aura.md) | Cost gate clears the gated spell's excluding aura |
| [1452](../../1452-dispel-count-groups-the-ally-for-a-party-or-raid-dispel.md) | Dispel count groups the ally for a party or raid dispel |
| [1453](../../1453-cast-applies-aura-reads-after-a-ranged-slot-cast.md) | Cast applies aura reads after a ranged-slot cast |
| [1454](../../1454-cast-applies-aura-sets-target-fixture-auras.md) | Cast applies aura sets fixture auras on the dummy |
| [1455](../../1455-flat-chance-charge-slots-set-target-auras.md) | Flat chance charge slots set fixture auras on the dummy |
| [1456](../../1456-hit-ratio-forces-weapon-crits.md) | Hit ratio forces weapon crits |
| [1457](../../1457-cast-time-cut-reads-the-cast-end-by-polls.md) | Cast time cut reads the cast end by polls |
| [1458](../../1458-crit-rate-sums-its-parts-before-the-judge.md) | Crit rate sums its parts before the judge |
| [1459](../../1459-spell-extremum-reads-are-event-evidence.md) | Spell extremum reads are event evidence |
| [1460](../../1460-cast-time-cut-sets-target-fixture-auras.md) | Cast time cut sets fixture auras on the dummy |
| [1461](../../1461-crit-rate-sets-target-auras-for-the-observed-spell.md) | Crit rate sets target auras for the observed spell |
| [1462](../../1462-heal-sum-prepares-each-phase.md) | Heal sum prepares each phase |
| [1463](../../1463-flat-chance-charge-spends-are-their-own-trials.md) | Flat chance charge spends are their own trials |
| [1464](../../1464-a-behaviour-entry-can-restart-its-fixture-auras.md) | A behaviour entry can restart its fixture auras |
| [1465](../../1465-every-stream-caster-keeps-the-entry-ratings.md) | Every stream caster keeps the entry's ratings |
| [1466](../../1466-a-refused-charge-spend-is-unmeasured.md) | A refused charge spend is unmeasured |
| [1467](../../1467-a-flat-chance-can-be-certain-over-critical-trials.md) | A flat chance can be certain over critical trials |
| [1468](../../1468-a-peaceful-resurrect-aura-claim-judges-its-remaining-duration.md) | A peaceful resurrect aura claim judges its remaining duration |
| [1469](../../1469-a-distance-read-is-promised-by-a-knock-back.md) | A distance read is promised by a knock back |
| [1470](../../1470-phase-aura-amounts-can-hold-in-auto-attack-phases.md) | Phase aura amounts can hold in auto-attack phases |

### 5.2 Gaps and observations left to the tool lane

- `tool_gaps_pending` is 0 in the final audit.
- Tool gap 23 (DEC C-99): the second Trueshot of each cycle is refused (reason 111); cause unknown, the row 70 read
  does not depend on it.
- ADR 1470 is opt-in (`swing_phase_aura_amounts`) because applying phase aura amounts to every swing flow would change
  the Cultist's counted scenario 92131 `damage_melee` (Herald of the Depths), whose 16255 -100% suppressor is not in
  force during its swings today; its read filters critical hits, so a crit drops a sample. Observation for the
  Cultist owner, not changed.

## 6. Cost

From COST (window from 2026-12-01 20:00 UTC to the class-end pair preconditions; the controller's own minutes are
not counted; R-1 and the finishing session are not in it):

| Role | Agents | Agent-minutes | Output tokens |
|---|---|---|---|
| Author | 83 | 1915.6 | 6,044,658 |
| Fix | 10 | 361.9 | 784,514 |
| Integrator | 12 | 132.8 | 294,065 |
| Read-only | 2 | 20.5 | 29,500 |
| Total | 107 | 2430.8 | 7,152,737 (plus 236,338 for the controller) |

Input tokens (uncached + cache read + cache write): 1,556,812,387 for the agents, of which 1,527,404,850 cache read;
112,895,983 for the controller.

## 7. What could not be verified, and observations

- **Row 325, Sentinel Glaive 800506 maximum-mana term.** No live data gives the coefficient (M-17); the label reads
  the DBC `$m2` without the server's 0.03 x maximum mana and alerts. Status 2 recorded, the alert kept as evidence.
- **Row 312, Celestial Strike flag on or off.** The ratio band cannot separate `AscensionFlatAfterWeaponPercent` on
  from off (DBC flat 152 + 1..23); both runs' 99% intervals exclude flag off and the flag is proven on Starfire Shot
  and Moonblade. Accepted by the controller (DEC C-101); status 2 text-align.
- **Client rendering of `$562714m2`** (Celestial Strike): "likely 20" is not checked in a client (TA).
- **Short-aura re-set scan** (DEC C-63, P `c2/lot-t5/short-aura-scan.md`): 189 behaviour entry/aura groups across
  the class files re-set an aura that lapsed less than 1500 ms earlier (an assumed threshold) without restarting its
  timer: Templar 87, Witch Hunter 27, Reaper 14, Bloodmage 13, Ranger 12, Starcaller 11, Felsworn 7, Witch Doctor 7,
  Primalist 6, Necromancer 3, Cultist 2. A trial that rolls after such a lapse reads a lower rate (the Scattering
  Blades pattern, 25% instead of 30%). Finished classes are included; not changed here.
- **EventMap timer ids** (DEC C-102): Starcaller event timers store spell ids in `EventMap`'s `uint16` event id, so
  two ids sharing their low 16 bits would share a timer. Not proven to bite; out of scope.
- **`test_behaviours` timeout under load** (DEC C-104): one source/build run failed on the 120 s `test_behaviours`
  timeout at load 8.6 and passed on the rerun. Flaky under load with unchanged inputs.
- **+2.24% mana-term offset** (M13-3, DEC C-109): reads involving the mana term come out about 2.24% to 2.25% above
  the model (the 400% weapon part read +4090 against 4000 for +1000 spell power); unexplained, within the labels'
  tolerance, no action.
- **704759 moonflow_ratio** reads 1.0956..1.1042 in F-1, a mean about 0.003 below 1.1, inside the 0.02 band.
- **806811 `effect_value e0 #0`** (2.4): the compare model omits EffectRealPointsPerLevel; uncited, left as is.
- Runtime scope: every gameplay run used the accelerated simulated clock; the stamps read `VERIFY ALL: INCOMPLETE`
  by design (exploratory scenarios only).

## 8. Verdict archive and finishing steps

- Archive, in `~/coa-resources/conformance-archives/starcaller/`, off the repository (each generation's manifest is
  34 MB; Ranger owner answer Q-r43-1), with its `.sha256`: `starcaller-p1-verdict-set.tar.zst` (1490049 bytes,
  sha256 `91253dd2e441e590cc65d8fee3837270d5c1f5f3f34a10d7240702cfc4618ad1`). The [README](README.md) gives the
  contents and the re-audit command; a re-audit from the unpacked archive reproduces 477 / 476 / 0 / 1.
- `FINISHED_CLASSES` and `GENERATIONS` register class 26 with its digest file `snapshots/starcaller.json` (2066
  generated files) in the commit that adds this report. No file owned by another class names the Starcaller, so
  `tools/coa_file_classes.json` is unchanged.
- Not run: the rerun of the finished classes that the engine changes (`StatSystem.cpp`, `SpellAuraEffects.cpp`)
  print, and the count-of-record entries of the records map (owner question O-4). Both wait for the owner.
- Before publication: `verify_all.py --stages source --base origin/main`, the codestyle linters on the changed C++
  and SQL, the owner's go on push and PR.
