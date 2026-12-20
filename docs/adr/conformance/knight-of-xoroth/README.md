# Knight of Xoroth conformance ADRs

The Knight of Xoroth's (class 17) own conformance decisions: its fixes, their regressions and its class-scoped method
choices. They are numbered inside this folder from 0001, cited as "Knight of Xoroth ADR 00NN" (in JSON strings without
a link), and never renumbered once published. Decisions that bind every class stay in `docs/adr/` with the shared
numbers ([ADR 0583](../../0583-class-conformance-adrs-live-in-a-per-class-folder.md)). The shared tool decisions this
pass made are ADRs 1500 to 1534 there (provisional numbers 1471 to 1505 until the merge with main, which took 1471 to
1499 for other tool changes).

| ADR | Title | Status |
|---|---|---|
| [0001](0001-knight-of-xoroth-base-spells-in-extra-spells.md) | Knight of Xoroth base spells in extra_spells | accepted |
| [0002](0002-knight-of-xoroth-weapon-sets.md) | Knight of Xoroth weapon sets | accepted |
| [0003](0003-combusting-blade-rank-one-cuts-five-rage.md) | Combusting Blade rank 1 cuts Infernal Strike by 5 Rage | accepted (mentor M-3-A1, 2026-12-02) |
| [0004](0004-invasion-reads-its-highest-learned-rank.md) | Invasion reads its highest learned rank | accepted (mentor M-3-A2, 2026-12-02) |
| [0005](0005-demonic-grit-health-reads-the-owned-passive.md) | Demonic Grit health reads the caster's owned passive | accepted (mentor M-3-A4, 2026-12-02) |
| [0006](0006-chop-shop-counts-demons-blood.md) | Chop Shop counts Demon's Blood stacks | accepted (mentor M-4-A2, 2026-12-02) |
| [0007](0007-consuming-blade-gore-crit-follows-the-dbc.md) | Consuming Blade Gore critical strike chance follows the DBC | accepted (mentor M-4-A3, 2026-12-02) |
| [0008](0008-imprison-and-hellbound-leash-player-durations.md) | Imprison and Hellbound Leash use their tooltip durations on players | accepted (mentor M-5-A1, 2026-12-02) |
| [0009](0009-knight-of-xoroth-class-tuning-aura-is-a-known-aura.md) | The Knight of Xoroth class tuning aura 887005 is a known aura | accepted (mentor M-6-A1, 2026-12-02) |
| [0010](0010-demonskin-armor-follows-the-dbc-modifier.md) | Demonskin armor follows the DBC spell modifier | accepted (mentor M-6-A3, 2026-12-03) |
| [0011](0011-burning-swings-adds-its-charges-to-burning-blade.md) | Burning Swings adds its charges to Burning Blade | accepted (mentor M-8-A, 2026-12-03) |
| [0012](0012-bloodrider-keeps-path-of-hellfire-at-its-chance.md) | Bloodrider keeps Path of Hellfire at its stated chance | accepted (mentor M-7-A3, 2026-12-03) |
| [0013](0013-hellfire-embers-reads-the-owned-passive.md) | Hellfire Embers reads the caster's owned passive | accepted (mentor M-10-A1, 2026-12-03) |
| [0014](0014-legions-presence-imp-fire-gates-on-effect-one.md) | Legion's Presence imp Fire bonus gates on the imp's effect 1 | accepted (mentor M-10-A2, 2026-12-03) |
| [0015](0015-annihilation-health-bonus-ticks-from-its-state-aura.md) | Annihilation's health bonus ticks from its state aura | accepted (mentor M-10-A3, 2026-12-03) |
| [0016](0016-war-heal-and-partners-in-flames-target-the-caster.md) | War Heal and Partners in Flames target the caster | accepted (mentor M-11-A1, 2026-12-03) |
| [0017](0017-burning-means-any-harmful-fire-periodic-aura.md) | Burning means any harmful Fire periodic aura (owner Q-kx-2 a) | accepted (owner ruling Q-kx-2 a, 2026-12-03; mentor M-12-A2) |
| [0018](0018-demonic-grit-reduces-summon-damage-taken.md) | Demonic Grit reduces summon damage taken (owner Q-kx-3 b against the data) | accepted (owner ruling Q-kx-3 b, 2026-12-03; mentor M-12-A3) |
| [0019](0019-suffuse-reduces-damage-taken-by-an-owner-value.md) | Suffuse reduces damage taken by an owner value of 10% | accepted, provisional value (owner ruling Q-kx-8 c, 2026-12-03; mentor M-12-A7) |
| [0020](0020-hellfire-reprimand-firebolt-deals-strength-only.md) | Hellfire Reprimand Firebolt deals Strength only (owner Q-kx-13 a) | accepted (owner ruling Q-kx-13 a, 2026-12-03; mentor M-12-A10) |
| [0021](0021-xorothian-warsteed-keeps-its-own-20-percent.md) | Xorothian Warsteed keeps its own 20% against the riding-skill rule | accepted (owner Q-kx-4 a, 2026-12-03; mentor M-12 A4) |
| [0022](0022-hellfire-advance-is-refused-in-combat.md) | Hellfire Advance is refused in combat | accepted (owner Q-kx-5 a, 2026-12-03; mentor M-12 A5) |
| [0023](0023-mounted-champion-warsteed-cooldown-applied-by-knight-code.md) | Mounted Champion's Warsteed cooldown is applied by the Knight's code | accepted (owner Q-kx-10 b, 2026-12-03; mentor M-12 A8) |
| [0024](0024-inferno-blast-reads-burning-through-a-class-17-engine-condition.md) | Inferno Blast reads Burning through a class-17 engine condition | accepted (owner ruling Q-kx-2 a, 2026-12-03; mentor M-12-A2) |
| [0025](0025-burning-rage-is-usable-under-gouge-type-effects.md) | Burning Rage is usable under Gouge-type effects | accepted (owner ruling Q-kx-6 b, 2026-12-03; mentor M-12-A6) |
| [0026](0026-greater-imp-scaling-owner-ratios.md) | Greater Imp Scaling uses provisional owner stat ratios | accepted, provisional values (owner ruling, 2026-12-08) |
| [0027](0027-skulltaker-demonfire-scaling-follows-dbc-and-live-logs.md) | Skulltaker Demonfire scaling follows Spell.dbc 500906 and post-June 2026 live logs | accepted (live combat logs and DBC, 2026-12-08) |
| [0028](0028-live-parity-audit-fixes.md) | Live-parity audit fixes across War, Hellfire, and Defiance | accepted (Spell.dbc, live combat logs, and Rexxar logs, 2026-12-20) |

## Count of record

414 claim parts: **412 final** (99.5%): status 1 = 410, status 4 = 1 (claim 346), status 5 = 1 (claim 81), not final
= 2 (claims 248 and 263). Two worldserver builds hold the record: `54d03e13` (the class-end pair, `final01`, runs
`20261203-141039` and `20261203-142948`) and `190aaf2b` (the post-pair focused pair, `20261203-150625` and
`20261203-150756`, 82 scenarios, the same sources built in another worktree path). The causes of the open parts, the
owner rulings of 2026-12-03 and the finished-class rerun waiver (owner ruling C-112) are in
[the completion note](../../../coa/knight-of-xoroth-completion.md). Knight of Xoroth has no earlier count: the empty
record, as for the Reaper and the Ranger.

Class 17 is registered in `FINISHED_CLASSES` and `GENERATIONS` with its digest file `snapshots/knight_of_xoroth.json`
(2550 generated files: 2549 scenarios plus `manifest.json`; ADR 0590).

The verdict set (guide 9.9) is not archived: the working record is `.agents/plans/knight-of-xoroth-conformance`
(gitignored) on the workstation. The records map of `rerun --short --records` was not edited; the owner's choice of
record (owner question O-4, ADR 1438) is open.
