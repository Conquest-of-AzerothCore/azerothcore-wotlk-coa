# Chronomancer conformance ADRs

The Chronomancer's (class 22) own conformance decisions: its fixes and its class-scoped method choices. They are numbered inside this folder from 0001, cited as "Chronomancer ADR 00NN" (in JSON strings without a link), and never renumbered once published. Decisions that bind every class stay in `docs/adr/` with the shared numbers ([ADR 0583](../../0583-class-conformance-adrs-live-in-a-per-class-folder.md)); this branch adds shared tool ADRs 1687 to 1703 (`feat/chronomancer-conformance`, branched from `origin/feat/pyromancer-conformance` `e1bcb6663a` and merged with `origin/main` `74fd367af5`).

| ADR | Title | Note |
|---|---|---|
| [0001](0001-chronomancer-base-spells-in-extra-spells.md) | Chronomancer base spells in extra_spells | accepted; data (Rewind 801294, M-1-7) |
| [0002](0002-chronomancer-weapon-sets.md) | Chronomancer weapon sets | accepted; data |
| [0003](0003-paradox-cannon-period.md) | Paradox Cannon generates an Echo Fragment every 2.5 seconds | accepted; timing baseline |
| [0004](0004-chromatic-shard-stacks.md) | A manual Chromatic Shard cast consumes its cast-time stacks | accepted; server fix F2 (Refs `#14889`, `#15094`) |
| [0005](0005-aeon-of-protection-absorb-without-level-term.md) | Aeon of Protection's shield is half of the Epoch heal, without a level term | superseded by [0008](0008-aeon-of-protection-keeps-the-dbc-level-term.md); F7 withdrawn |
| [0006](0006-continuum-extensions-stop-at-maximum-duration.md) | Continuum extensions stop at the aura's maximum duration | accepted; server fix F6 |
| [0007](0007-caverns-of-time-one-fragment-per-cast.md) | Caverns of Time gives one Echo Fragment per Discordance cast | accepted; server fix F5 |
| [0008](0008-aeon-of-protection-keeps-the-dbc-level-term.md) | Aeon of Protection keeps the DBC level term | accepted; supersedes [0005](0005-aeon-of-protection-absorb-without-level-term.md) |
| [0009](0009-fabric-of-time-buff-spent-by-the-first-aeon.md) | Fabric of Time's buff is spent by the first Aeon | accepted; server fix F14 |
| [0010](0010-reverse-wound-extension-needs-saviour.md) | Reverse Wound extends Accelerated Recovery only with Saviour | accepted; server fix F15 |
| [0011](0011-end-of-time-mind-melt-applied-once.md) | End of Time's Mind Melt bonus applies once | accepted; server fix F10 (Refs `#2292`) |
| [0012](0012-bronze-timeways-two-stacks-per-cast.md) | Bronze Timeways grants 2 Endless Sands per Correct the Mistake cast | accepted; server fix F13 |
| [0013](0013-converge-the-infinite-full-cooldown-cut.md) | Converge the Infinite cuts Fortify Timeline's cooldown by a share of its full cooldown | accepted; server fix F16 (Q-ch-2 B) |
| [0014](0014-bieko-effect-full-cooldown-cut.md) | The Bieko Effect cuts a share of the full cooldown | accepted; server fix F4 (Q-ch-2 B) |
| [0015](0015-black-hole-reaches-chromatic-shard.md) | Black Hole also raises Chromatic Shard against slowed enemies | accepted; server fix F12 (Q-ch-5 A) |
| [0016](0016-infinite-keeper-vortex-target-cap.md) | The Infinite Keeper vortex affects at most eight enemies | accepted; server fix F11 (Q-ch-6 A, SQL `rev_20261208_01`) |
| [0017](0017-renewal-ticks-follow-live.md) | Every Renewal tick heals 25 % of the Epoch heal, as on live | accepted; Q-ch-1 B (`SpellAuraEffects.cpp` guard `560355`) |
| [0018](0018-epoch-spell-power-coefficient.md) | Epoch heals for 0.5 of the spell power through one spell_bonus_data row | accepted; server fix F8 (Q-ch-4 A, SQL `rev_20261208_02`) |
| [0019](0019-chronological-buff-spent-by-the-first-discordance.md) | Chronological's buff is spent by the first Discordance | accepted; server fix F17 |
| [0020](0020-timerend-and-melt-reality-standard-haste.md) | Timerend and Melt Reality tick faster under haste, with their lifespan kept | accepted; Q-ch-8 A |
| [0021](0021-decomposition-accelerates-and-follows-haste.md) | Decomposition accelerates as on live and ticks faster under haste | accepted; Q-ch-7 A |
| [0022](0022-null-orbs-critical-damage-from-crit-chance.md) | Null Orbs multiplies critical Chromatic Shard and Anomaly Spike damage by 1 + spell critical chance | accepted; Q-ch-9 B |
| [0023](0023-renewal-duration-follows-the-script-clock.md) | Renewal's aura duration follows the clock its script schedules ticks with | accepted; server fix F19 |
| [0024](0024-displacement-dispels-snares-natively.md) | Displacement dispels snares through its own DBC effect | accepted; server fix F23 (regression of `#3930`) |
| [0025](0025-fray-magic-silences-after-an-interrupt.md) | Fray Magic silences the unit it interrupted | accepted; server fix F21 |
| [0026](0026-babify-eight-seconds-on-players.md) | Babify and Mass Babify last 8 sec on players | accepted; server fix F22 |
| [0027](0027-discovery-one-stack-per-wand-cast.md) | Discovery gives one stack per Artificer's Wand or Wand of Time cast | accepted; server fix F24 |
| [0028](0028-resonance-one-roll-per-cast.md) | Resonance rolls once per Artificer's Wand cast and per Crystal Cannon launch | accepted; server fix F25 |
| [0029](0029-splitting-time-two-additional-enemies.md) | Splitting Time makes Crystal Cannon strike two additional enemies | accepted; server fix F26 / F26b |
| [0030](0030-threads-of-eternity-consumed-by-wand-of-time.md) | Threads of Eternity: a Wand of Time consumes the Thread for the active Continuum spell's effect | accepted; server fix F27 |
| [0031](0031-shatter-echo-and-discovery-hit-power-terms.md) | Shatter Echo and the Discovery hit add their tooltip power terms in class code | accepted; server fix F28 |
| [0032](0032-power-terms-of-five-chains-through-spell-bonus-data.md) | Five Chronomancer chains take their tooltip power terms through spell_bonus_data rows | accepted; server fix F29 (Q-ch-10 A, SQL `rev_20261208_03`) |
| [0033](0033-erode-armaments-procs-on-the-elder-wand-set.md) | Erode Armaments procs on the Elder Wand set of wand attacks | accepted; server fix F30 (Q-ch-11 A, SQL `rev_20261208_03`) |
| [0034](0034-rapid-acceleration-heal-on-the-received-ticks.md) | Rapid Acceleration heals 15% of the 15 received ticks, times the class factor | accepted; server fix F32 |
| [0035](0035-orderly-protector-resets-fabric-of-time.md) | Orderly Protector resets Fabric of Time through its shipped reset spell | accepted; server fix F35 |
| [0036](0036-timewalking-names-waves-of-time-only.md) | Timewalking's cooldown cut names Waves of Time only | accepted; server fix F37 |
| [0037](0037-slipstream-second-activation-through-a-spell-replacement.md) | Slipstream's second activation through a temporary spell replacement | accepted; server fix F36 (Refs `#12006`) |
| [0038](0038-fabric-of-time-timeblender-rank-takes-the-chain-coefficient.md) | Fabric of Time's Timeblender rank takes the chain's bonus healing coefficient | accepted; Q-ch-17 A (SQL `rev_20261209_02`) |
| [0039](0039-pulse-driver-gates-the-shatter-echo-core-hit.md) | Pulse Driver gates the Singularity Core hit of Shatter Echo | accepted; server fix F43 (SQL `rev_20261209_01`) |
| [0040](0040-chromatic-shard-cannot-be-partly-resisted.md) | Chromatic Shard cannot be partly resisted | accepted; server fix F46 |
| [0041](0041-timerend-spell-power-term-through-spell-bonus-data.md) | Timerend takes a spell power term of 0.19 per tick through spell_bonus_data | accepted; server fix F47 (Q-ch-23 C, SQL `rev_20261209_03`) |
| [0042](0042-chromatic-no-partial-resist-flag-honoured-for-the-class.md) | Every Chronomancer spell with the no-partial-resist flag cannot be partly resisted | accepted; server fix F48 (Q-ch-24 A, builds on [0040](0040-chromatic-shard-cannot-be-partly-resisted.md)) |
| [0043](0043-chaotic-time-damage-bonus-reaches-incarnation-of-chaos.md) | Chaotic Time's damage bonus reaches Incarnation of Chaos | accepted; server fix F40 (Q-ch-14 B) |
| [0044](0044-paradox-cannon-carries-conduction-bursts-shatter-echo-bonus.md) | Paradox Cannon carries Conduction Burst's Shatter Echo bonus | accepted; server fix F31 (Q-ch-15 A) |
| [0045](0045-thread-of-eternity-raises-wand-of-time-damage-taken.md) | Thread of Eternity raises Wand of Time damage taken | accepted; server fix F41 (Q-ch-16 A) |
| [0046](0046-time-loop-lets-chromatic-shard-through.md) | Time Loop lets Chromatic Shard through | accepted; server fix F44 (Q-ch-20 A) |
| [0047](0047-arc-collision-cap-excludes-the-primary-target.md) | Arc Collision counts its cap past the primary target | accepted; server fix F45 (Q-ch-21 B, SQL `rev_20261209_04`) |
| [0048](0048-chronomancer-client-texts-follow-the-server.md) | Chronomancer client texts follow what the server does | accepted; Q-ch-19 A, Q-ch-13 B, Q-ch-18 A, Q-ch-23 C (`rev_20261209_05`) |
| [0049](0049-chronomancer-infinite-live-parity-icds-and-melt-reality-scope.md) | Chronomancer Infinite live parity: Pure Chaos 3 s ICD, Shifting Chaos 1 s ICD, caster-only Melt Reality, and resolved power scaling | accepted; live parity follow-up (SQL-free) |
| [0050](0050-chronomancer-time-artificer-live-parity.md) | Chronomancer Time and Artificer live parity: eight SQL-free fixes | accepted; live parity follow-up (SQL-free) |

## Count of record

**392 claims: 392 behaviour, 0 data, 0 unproven** (`not_measured` 39, `tool_gaps_pending` 0), measured from one full run of the class on the final build (`11695d65a4d3`, single-run audit without `--base-results`; `0` disagreeing labels).

The run: server commit `11695d65a4d30e6d1bf0e3b30430d43d57d5d93d` (`origin/main` `3138e4bf6715d89e5c640ad3e79389992002bb8a`), worldserver SHA-256 `cda7dabc1b23a1316e9442b807446ff0a4b52b7ba812d9aa2824634a3e2bf3c1`, `Spell.dbc` SHA-256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`, stamp `20261209-145903`, simulated clock (`315.9 s`, 15 lanes, `--gameplay-jobs 2 --gameplay-cpu-spread`). Generation: `1,857` generated scenarios, `132` entries without a scenario, no stack generation. All `1,857` scenarios passed (`1857 passed, 0 failed, 0 not_run, 0 passed_on_isolated_rerun`). The `verify_all` status is `VERIFY ALL: INCOMPLETE` (`gameplay UNAVAILABLE` only because "only exploratory scenarios ran; they passed natively, without combined verification").

`compare` (`2,781` total verdicts over `2,466` distinct labels; `1857 scenarios with a result, 0 without, 0 refused as another build`): `ok=2278`, `tolerated=0`, `alert=13`, `unreadable=41`, `unmodelled=297`, `ambiguous_tooltip=21`, `insufficient_trials=0`, `unmeasured=6`, `measured=82`, `closed=4`, `not_measured=39`. None of the 13 alert labels (`300873 e0 melee_crit_chance_refreshed`, `524853 aura_duration_ms #2`, `555737 effect_value 572378e1 #0`, `706779 e0 spell_done_crit_chance 804679`, `707829 e0 spell_done_crit_chance 804679`, `805851 e0 spell_done_crit_chance 574345`/`807310`, `806203 aura_duration_ms #1`, `806216 effect_value 806203e1 #2`, `807691 e0 spell_effect_value`/`spell_modifier 803897`, `807894 e0 spell_done_crit_chance 574345`/`807310`) is cited by any claim.

Before this run, a class-end pair at head `2684537af5` (worldserver SHA-256 `74e726f7e1c20359f1ddae61bf8d6c71b28a9974be4b328cafee4f3a6b9e126b`, `1,849` generated scenarios x2) ran and passed `1849/0` on both runs (`20261209-140504` in `340.2 s` and `20261209-141056` in `331.1 s`), with `386 behaviour / 0 data / 6 unproven` on single-run audit. Stabilisation fixed only test fixtures and ledger indices across `7ae7267671`, clean `origin/main` merge `58fe6e1b87`, and `11695d65a4` (`16255 -100` crit suppression verified 6/6 `ok` across 2 focused runs `20261209-145723` and `20261209-145815`), with zero server source defects.

Class 22 is registered in `FINISHED_CLASSES` and `GENERATIONS` (`chronomancer/all`) in `apps/coa-gameplay-test/conformance/snapshots.py` with its snapshot digest `apps/coa-gameplay-test/conformance/snapshots/chronomancer.json`.

Records map: `chronomancer/all` in `records.json` of the [records repository](https://github.com/Conquest-of-AzerothCore/coa-conformance-records), `records/chronomancer-all/`, holds the final run's `compare` output.

## Shared tool ADRs

Tool changes added on this branch (`docs/adr/1687` through `1703`):

- [1687](../../1687-exact-stat-and-known-aura-factor-reads-in-the-conformance-tool.md) Exact stat and known aura factor reads
- [1688](../../1688-removed-target-effects-and-reference-healing-power-in-the-conformance-tool.md) Removed target effects and reference healing power
- [1689](../../1689-extra-target-direction-kind-in-the-conformance-tool.md) Extra target direction kind
- [1690](../../1690-periodic-aura-crit-chance-as-a-readback-in-the-conformance-tool.md) Periodic aura crit chance as a readback
- [1691](../../1691-class-files-are-parsed-once-per-process.md) Class files are parsed once per process
- [1692](../../1692-own-cast-position-reads-as-behaviour-in-the-conformance-tool.md) Own-cast position reads as behaviour
- [1693](../../1693-recorded-shift-option-for-a-restored-state.md) Recorded shift option for a restored state
- [1694](../../1694-spirit-stat-slope-in-the-conformance-tool.md) Spirit stat slope
- [1695](../../1695-cooldown-reset-rate-casts-at-the-caster-in-the-conformance-tool.md) Cooldown reset rate casts at the caster
- [1696](../../1696-binder-activate-before-a-home-teleport-in-the-conformance-tool.md) Binder activate before a home teleport
- [1697](../../1697-a-cast-while-dead-claim-for-peaceful-resurrections.md) A cast while dead claim for peaceful resurrections
- [1698](../../1698-a-before-reading-floor-for-metric-delta-in-the-conformance-tool.md) A before-reading floor for `metric_delta`
- [1699](../../1699-cooldown-reset-rate-counts-several-clear-packets-per-reset.md) Cooldown reset rate counts several clear-cooldown packets per reset
- [1700](../../1700-a-script-hit-value-can-read-the-class-file-base-points.md) A script hit value can read the class file base points
- [1701](../../1701-a-metric-delta-reading-can-be-timed-from-the-gate-learn.md) A metric delta reading can be timed from the gate learn
- [1702](../../1702-a-scripted-hit-factor-can-come-from-a-consumed-caster-aura-modifier.md) A scripted hit factor can come from a consumed caster aura modifier
- [1703](../../1703-conformance-tool-guards-for-floors-own-cast-position-dead-claim-value-overrides-and-clear-packets.md) Tool guards for floors, own-cast position, dead claim, value overrides, and clear packets

## Pending SQL and engine separation

Eight pending world SQL files live under `data/sql/updates/pending_db_world/` (`rev_20261208_01`..`_03`, `rev_20261209_01`..`_05`) and require the maintainer's `sql-change-authorized` PR label (`rev_20261209_05_chronomancer_client_spell_descriptions.sql` holds the approved client text overrides, checked in client lab against the server values).

Client lab checks in D3F (`b7f89cf7b1`, slot 3) verified `704197` spell tooltip (`99`), `704197` buff `ToolTip` invariant to stack count (`99` at 1 and 3 stacks, `120` under Divine Spirit `48073`), and `520458` (`152`); on owner decision of 2026-12-09, `520457` buff `ToolTip` (previously `"10 of your maximum health"`) was aligned to match `520458` in `rev_20261209_05` (SQL-checked only, not re-deployed to a lab slot).

One engine-wide follow-up (`Unit::CalcAbsorbResist` honouring `SPELL_ATTR5_NO_PARTIAL_RESISTS`, owner card Q-ch-25, shared ADR `1704`) lives on separate branch `fix/coa-no-partial-resists-flag`; Chronomancer's own F48 fix in `src/server/coa/` stands on its own.

## How to reproduce

The full class 22 audit (`20261209-145903`) ran against `Spell.dbc` `4e4ed9ba...`; after merging `origin/main` `74fd367af5` (`#15339`), refreshing `snapshots/chronomancer.json` against the 2026-12-09 `Spell.dbc` (`e264f6855ee33141ba471904545924720df2636d2fe84830428509b151d7ba39`) changed only `manifest.json` (`0` scenario hash changes). From the repository root, with the 2026-12-09 DBC set installed (`coa-verify` wraps `tools/verify_all.py`):

```sh
python3 -B apps/coa-gameplay-test/conformance/conformance.py generate --class 22 \
    --out .cache/conformance/chronomancer-final
coa-verify --ram --stages gameplay --gameplay-jobs 2 --gameplay-cpu-spread \
    --scenario .cache/conformance/chronomancer-final/scenarios/*.json
coa-verify --ram --stages source --base origin/main
```
