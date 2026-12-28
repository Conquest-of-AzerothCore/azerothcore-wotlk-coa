# Pyromancer conformance ADRs

The Pyromancer's (class 24) own conformance decisions: its fixes and its class-scoped method choices. They are numbered
inside this folder from 0001, cited as "Pyromancer ADR 00NN" (in JSON strings without a link), and never renumbered
once published. Decisions that bind every class stay in `docs/adr/` with the shared numbers
([ADR 0583](../../0583-class-conformance-adrs-live-in-a-per-class-folder.md)); this branch adds shared tool ADRs 1653
to 1658.

| ADR | Title | Note |
|---|---|---|
| [0001](0001-pyromancer-base-spells-in-extra-spells.md) | Pyromancer base spells in extra_spells | accepted; data |
| [0002](0002-pyromancer-weapon-sets.md) | Pyromancer weapon sets | accepted; data |
| [0003](0003-pyromancer-shielded-by-flames-dbc-duration.md) | Shielded by Flames keeps its DBC 8 second duration | accepted; server fix F1 |
| [0004](0004-pyromancer-magma-skin-retaliation-without-carrier-level-points.md) | Magma Skin retaliation without the carrier's per-level points | accepted; server fix F4 |
| [0005](0005-pyromancer-cauterize-removes-one-bleed.md) | Cauterize removes one bleed per cast | accepted; server fix F5 |
| [0006](0006-pyromancer-percent-cooldown-cuts-use-the-full-cooldown.md) | Percent cooldown cuts take a share of the full cooldown | accepted; server fix F2 (Q-py-1 B) |
| [0007](0007-pyromancer-ignite-ticks-scale-with-spell-power.md) | Ignite ticks add 0.09 x Fire spell power | accepted; server fix F3 (Q-py-3 B) |
| [0008](0008-pyromancer-reborn-from-ash-self-resurrect-flat-amounts.md) | Reborn from Ash on self restores the flat health and mana | accepted; server fix F6 (Q-py-4 A) |
| [0009](0009-pyromancer-destroyers-maw-cannot-be-resisted.md) | Destroyer's Maw cannot be resisted | accepted; server fix F7 |
| [0010](0010-pyromancer-draconic-tempest-extends-blaze-once.md) | Draconic Tempest extends Blaze once per hit | accepted; server fix F8 |
| [0011](0011-pyromancer-death-from-above-ground-damage-ends-with-soar.md) | Death From Above ground damage ends with Soar | accepted; server fix F9 (areas outlive Soar since 0055) |
| [0012](0012-pyromancer-legacy-of-ragnaros-class-owns-the-charges.md) | Legacy of Ragnaros: the class owns the three charges | accepted; server fix F11 |
| [0013](0013-pyromancer-shielded-by-flames-counts-the-whole-heal.md) | Shielded by Flames counts the whole critical heal | accepted; server fix F12 |
| [0014](0014-pyromancer-lifebinders-fire-embers-only.md) | Lifebinder's Fire stacks only when an Ember is generated | accepted; server fix F14 |
| [0015](0015-pyromancer-rekindle-direct-heals.md) | Rekindle raises direct heals as well as periodic ones | accepted; server fix F15 |
| [0016](0016-pyromancer-ember-spender-talents-reach-every-spender.md) | Alexstrasza's Gift and Fire and Brimstone reach every Ember spender | accepted; server fix F10 (Q-py-5 B) |
| [0017](0017-pyromancer-dark-iron-legacy-next-hit-only.md) | Dark Iron Legacy boosts only the next Explode or Lava Shard | accepted; server fix F13 (Q-py-6 B) |
| [0018](0018-pyromancer-wild-magic-follows-the-talent-text.md) | Wild Magic follows the talent text | accepted; server fix F16 |
| [0019](0019-pyromancer-aspects-blessing-has-a-base-use.md) | Aspect's Blessing has a base use | accepted; server fix F17 |
| [0020](0020-pyromancer-spirit-of-the-phoenix-rebirth-after-the-immunity.md) | Spirit of the Phoenix rebirth once the immunity is gone | accepted; server fix F19 |
| [0021](0021-pyromancer-class-events-evaluate-a-self-targeted-action-once.md) | Class events evaluate a self-targeted action once | accepted; server fix F20 |
| [0022](0022-pyromancer-inferno-keeps-its-dbc-periods.md) | Inferno keeps its DBC periods | accepted; server fix F21 |
| [0023](0023-pyromancer-pyroclasm-cast-cannot-be-resisted.md) | Pyroclasm's cast cannot be resisted | accepted; server fix F23 |
| [0024](0024-pyromancer-cataclysmic-power-adds-per-effect.md) | Cataclysmic Power adds its bonus per periodic effect | accepted; server fix F24 |
| [0025](0025-pyromancer-sulfuron-blast-extends-blaze-once.md) | Sulfuron Blast extends Blaze once per detonation | accepted; server fix F25 |
| [0026](0026-pyromancer-flame-step-path-hit-uses-the-tooltip-numbers.md) | Flame Step's path hit uses the tooltip's numbers | accepted; server fix F26 (retarget replaced by 0037) |
| [0027](0027-pyromancer-supernova-cast-kit.md) | Supernova pulls enemies and wards the channelling caster | accepted; server fix F27 |
| [0028](0028-pyromancer-supernova-explosion-ignores-defences.md) | Supernova's explosion ignores absorbs, resistances and immunities | accepted; server fix F28 |
| [0029](0029-pyromancer-supernova-mark-lengthens-stuns-and-roots.md) | Supernova's mark lengthens stuns and roots | accepted; server fix F29 |
| [0030](0030-pyromancer-spirit-of-the-phoenix-rebirth-at-any-end-of-the-form.md) | Rebirth at any end of the form | accepted; server fix F30 |
| [0031](0031-pyromancer-phoenix-shield-ten-holders-without-chain.md) | Phoenix Shield: at most 10 holders, no chain | accepted; server fix F31 |
| [0032](0032-pyromancer-dormant-phoenix-heals-five-times.md) | Dormant Phoenix heals five times | accepted; server fix F32 |
| [0033](0033-pyromancer-burning-crescendo-reaches-the-phoenix-egg-only.md) | Burning Crescendo reaches the Phoenix Egg only | accepted; server fix F33 |
| [0034](0034-pyromancer-fueling-the-fire-belongs-to-the-summon-owner.md) | Fueling the Fire belongs to the summon's owner | accepted; server fix F34 |
| [0035](0035-pyromancer-supernova-holds-its-channel-on-a-lone-immune-or-resistant-enemy.md) | Supernova holds its channel on a lone immune or resistant enemy | accepted; server fix F35 |
| [0036](0036-pyromancer-dormant-phoenix-heal-is-never-critical.md) | Dormant Phoenix heal is never critical | accepted; server fix F36 (the Phoenix casts 706856 since 0054) |
| [0037](0037-pyromancer-flame-step-hits-once-at-the-cast-in-its-dbc-cone.md) | Flame Step hits once, at the cast, in its DBC cone | accepted; server fix F37 |
| [0038](0038-pyromancer-shielded-by-flames-spirit-share.md) | Shielded by Flames adds 30% of the caster's Spirit | accepted; server fix F18 (Q-py-7 A) |
| [0039](0039-pyromancer-an-ember-generated-at-the-cap-still-counts.md) | An Ember generated at the cap still counts | accepted; server fix F39 |
| [0040](0040-pyromancer-phoenix-egg-period-follows-the-owners-spell-haste.md) | Phoenix Egg period follows the owner's spell haste | accepted; server fix F40 |
| [0041](0041-pyromancer-supernova-explosion-cannot-be-resisted-by-a-player.md) | Supernova's explosion cannot be resisted by a player | accepted; server fix F42 |
| [0042](0042-pyromancer-neltharions-resolve-used-up-by-the-first-fear.md) | Neltharion's Resolve is used up by the first fear it stops | accepted; server fix F22 |
| [0043](0043-pyromancer-ember-spender-talents-reach-firestorm-and-the-roaring-pyre-heal.md) | Ember spender talents reach Firestorm and the Roaring Pyre heal | accepted; server fix F43 (Q-py-5 B) |
| [0044](0044-pyromancer-phoenix-egg-heal-keeps-its-period-while-dormant.md) | Phoenix Egg heal keeps its period while dormant | accepted; server fix F44 |
| [0045](0045-pyromancer-draconic-invocation-embers-are-not-generated-embers.md) | Draconic Invocation's Embers are not generated Embers | accepted; server fix F45 (Q-py-11 A) |
| [0046](0046-pyromancer-fired-up-and-arsonist-reach-every-ember-spender.md) | Fired Up! and Arsonist reach every Ember spender | accepted; server fix F46 (Q-py-12 A) |
| [0047](0047-pyromancer-inferno-counts-the-whole-critical-heal.md) | Inferno counts the whole critical heal | accepted; issue #15772 |
| [0048](0048-pyromancer-scorched-reaches-the-ignis-ultimatus-hit.md) | Scorched reaches the Ignis Ultimatus hit | accepted; issue #15694 |
| [0049](0049-pyromancer-flame-step-surges-the-swim-speed-in-water.md) | Flame Step surges the swim speed in water | accepted; issue #13794 |
| [0050](0050-pyromancer-aspect-of-time-copies-flames-of-neltharion-with-504751.md) | Aspect of Time copies Flames of Neltharion with 504751 | accepted; issue #15198 (chaining revised by 0058) |
| [0051](0051-pyromancer-fiery-passion-spreads-from-a-killed-target.md) | Fiery Passion spreads from a killed target | accepted; issue #15668 (owner ruling 2026-12-15) |
| [0052](0052-pyromancer-fiery-passion-spreads-to-the-enemy-that-needs-it-most.md) | Fiery Passion spreads to the enemy that needs it most | accepted; issue #15671 (owner ruling 2026-12-15) |
| [0053](0053-pyromancer-draconic-aspect-survives-mounting.md) | Draconic Aspect survives mounting | accepted; issue #13827 (owner ruling 2026-12-15) |
| [0054](0054-pyromancer-kaels-command-dormancy-is-707060-on-the-phoenix-which-casts-its-heals.md) | Kael's Command dormancy is 707060 on the Phoenix, which casts its heals | accepted; issue #10224 (owner ruling 2026-12-15) |
| [0055](0055-pyromancer-death-from-above-flies-forward-and-soar-ends-at-landing.md) | Death From Above flies forward and Soar ends at landing | accepted; issue #14407 (owner ruling 2026-12-15) |
| [0056](0056-pyromancer-explode-returns-to-the-bar-before-the-echo-ranks-are-forgotten.md) | Explode returns to the bar before the Echo ranks are forgotten | accepted; issue #7120 (regression since #11283) |
| [0057](0057-pyromancer-pillar-of-flame-primary-target-takes-both-effects.md) | Pillar of Flame primary target takes both effects | accepted; reverses #7802 |
| [0058](0058-pyromancer-aspect-of-time-secondary-pool.md) | Aspect of Time uses Ascension Live's three-secondary-aura pool | accepted; revises 0050 |

## Count of record

**404 claims: 404 behaviour, 0 data, 0 unproven** (`not_measured` 65, pending tool gaps 0), from one full run of the
class on the final head, the owner's choice of record (2026-12-08).

The run: head `7feb33a2f6` (`origin/main` `136f2dc7a2`), worldserver sha256
`22f70e9b177f7ad2f67f5879cad1a0fba83584d933629685d6ef3e8ed1227315` (`compare` prints judged commit `78f945bb978c`, with
no `src` change between it and the head), stamp `20261208-090625`, simulated clock. Generation: 2,351 scenarios, 135
entries without a scenario, no stack generation. All 2,351 scenarios passed. The `verify_all` result is
`VERIFY ALL: INCOMPLETE`, not a pass: the gameplay stage is unavailable only because "only exploratory scenarios ran;
they passed natively, without combined verification".

`compare`: 2,460 ok, 2 tolerated, 30 alert, 67 unreadable, 311 unmodelled, 41 ambiguous tooltip, 1 insufficient trials,
7 unmeasured, 218 measured, 2 closed, 65 not measured. No claim cites one of the 30 alert labels, and each was already
in the pair's alert lists. One is a behaviour label (`800796 attribution_phoenix`); the others are value, passive and
`max_stacks` reads, not re-investigated on this run.

Before it, a class-end pair at head `696bbcfba8`:

| Step | Claims | Behaviour | Data | Unproven | Verdict alerts | Scenarios pass / fail |
|---|---:|---:|---:|---:|---:|---|
| Run 1 (`20261208-080051`) | 404 | 402 | 0 | 2 | 37 | 2,356 / 1 |
| Run 2 (`20261208-080944`) | 404 | 403 | 0 | 1 | 37 | 2,356 / 1 |
| With the focused 5x reruns | 404 | 403 | 0 | 1 | | |

Both pair runs ended `VERIFY ALL: FAILED` on one scenario, `value-802170`. The diagnosis of the pair residue found no
server defect, and the corrections (`7feb33a2f6`, class file and ledger only) are test corrections with existing keys:

- claim 298 (`804301`): test defect, an update-order race between Blaze's last tick and the Flamecasting expiry; the
  entry `wreath_lasts_15s` reads one single Infernus 706874 tick;
- claim 239 (`707217 reset_firefall`): stale expectation, 6,500 ms and not 5,000 (the cooldown starts when the 2 s cast
  ends);
- `value-802170`: it read an effect that F8 removed; `removed_own_effects` entry (ADR 1654), no claim;
- `502112 hit_mean`: listed in `unresisted_rank_hits` (F7), no claim;
- `805378` on 707110: stale since F33, listed in `passive_targets`;
- Inferno Barrier ranks 1 to 5 keep their alerts (the Spirit share is added at retaliation), no claim.

Class 24 is in `FINISHED_CLASSES` and `GENERATIONS` (`pyromancer/all`) with its snapshot digest
`apps/coa-gameplay-test/conformance/snapshots/pyromancer.json`.

## Re-auditable verdict set

The set (guide 9.9) is not in the repository: its two manifests are about 67 MB each. It is archived on the workstation
in `~/Projects/coa-conformance-records/pyromancer-20261208-7feb33a2f6/` (`MANIFEST.md`, `SHA256SUMS`): the final run's
`compare` output, both pair `compare` outputs, the manifests, the audits, the three `verify_all` reports, the class file
and ledger, and the logs. A re-audit needs the server DBC set whose `Spell.dbc` sha256 starts `4e4ed9ba`; `MANIFEST.md`
gives the command, checked on 2026-12-08.

Records map: `pyromancer/all` in `records.json` of the
[records repository](https://github.com/Conquest-of-AzerothCore/coa-conformance-records),
`records/pyromancer-all/`, holds the final run's `compare` output.

## Server fixes

44 fixes, each with an ADR. F41 (Rekindle on the Ignis Ultimatus heal) already worked: no code and no ADR. Commit
trailers name `Fixes #11857` (F17) and `Refs #14152` (F3).

| Lane | Fix | ADR |
|---|---|---|
| F1 | Shielded by Flames lasts its DBC 8 s, not 10 s | 0003 |
| F2 | Percent cooldown cuts take a share of the full cooldown | 0006 |
| F3 | Ignite adds 0.09 x Fire spell power per tick | 0007 |
| F4 | Magma Skin retaliation no longer adds the carrier's per-level points | 0004 |
| F5 | Cauterize removes one bleed per cast | 0005 |
| F6 | Self Reborn from Ash restores the flat health and mana | 0008 |
| F7 | Destroyer's Maw cannot be resisted | 0009 |
| F8 | Draconic Tempest extends Blaze once per hit | 0010 |
| F9 | Death From Above ground areas end with Soar | 0011 |
| F10 | Alexstrasza's Gift and Fire and Brimstone reach every Ember spender | 0016 |
| F11 | Legacy of Ragnaros gives its three charges | 0012 |
| F12 | Shielded by Flames counts the whole heal, overheal included | 0013 |
| F13 | Dark Iron Legacy boosts the next hit only | 0017 |
| F14 | Lifebinder's Fire no longer stacks from melee swings | 0014 |
| F15 | Rekindle raises direct heals | 0015 |
| F16 | Wild Magic uses 16.5% of Intellect | 0018 |
| F17 | Flames of Fate gives three Echo casts | 0019 |
| F18 | Shielded by Flames adds 30% of the caster's Spirit | 0038 |
| F19 | Spirit of the Phoenix rebirth restores health and mana | 0020 |
| F20 | A self-targeted action is evaluated once by the class events | 0021 |
| F21 | Inferno keeps its DBC periods | 0022 |
| F22 | Neltharion's Resolve is used up by the first fear (class script, no SQL) | 0042 |
| F23 | Pyroclasm's cast cannot be resisted | 0023 |
| F24 | Cataclysmic Power adds instead of compounding | 0024 |
| F25 | Sulfuron Blast extends Blaze once | 0025 |
| F26 | Flame Step's path hit uses the tooltip's numbers | 0026 |
| F27 | Supernova pulls and wards the caster | 0027 |
| F28 | Supernova's explosion ignores defences | 0028 |
| F29 | Supernova's mark lengthens stuns and roots (class hook) | 0029 |
| F30 | Rebirth also comes when the form ends early | 0030 |
| F31 | Phoenix Shield: 10 holders, no chain | 0031 |
| F32 | Dormant Phoenix heals five times | 0032 |
| F33 | Burning Crescendo speeds the Phoenix Egg only | 0033 |
| F34 | Fueling the Fire is read on the summon's owner | 0034 |
| F35 | Supernova keeps its channel on a lone immune or resistant enemy | 0035 |
| F36 | The dormant Phoenix heal never crits | 0036 |
| F37 | Flame Step hits once, at the cast, in its DBC cone | 0037 |
| F39 | An Ember generated at 5 Embers still counts | 0039 |
| F40 | Phoenix Egg period follows spell haste | 0040 |
| F42 | A player cannot resist Supernova's explosion | 0041 |
| F43 | Spender talents reach Firestorm and the Roaring Pyre heal | 0043 |
| F44 | The Phoenix Egg heal keeps its period during dormancy | 0044 |
| F45 | Draconic Invocation's Embers give no generation bonus | 0045 |
| F46 | Fired Up! and Arsonist reach every Ember spender | 0046 |

An external read-only review (2 Critical, 5 Important, 7 Minor as reported) was verified before any change; its
confirmed findings led to F42 to F46 and the tool item T-i1. Stored scenarios that learned an Echo of Nozdormu rank
without talent 520937 were repaired to learn the talent.

## Client texts

`data/sql/updates/pending_db_world/rev_20261207_05_pyromancer_client_texts.sql`, 26 rows of
`coa_client_spell_description`:

| Spells | Change |
|---|---|
| Dragon's Wrath 802173 | adds the per-level points the server applies |
| Ignite 800791, 502020 to 502031 (13) | per-level points of the dispel backlash; total with 0.09 spell power per tick over 7 ticks |
| Cataclysm 520218 | launch and landing per-level points |
| Meteor 500135, 500649 to 500652, 502055, 502056 (7) | "Enough direct damage will break the effect." |
| Death From Above 520402 | damage period reads 1 sec |
| Shielded by Flames 704275 | names the level term and the 30% of Spirit |
| Grace of Alexstrasza 802167 | the immunity reaches nearby allies |
| Neltharion's Resolve 520488 | the first fear stopped uses up the whole party's ward |

The planned Incinerator 807510 row was not written: the text already shows the level 60 value. The SQL needs the
maintainer's `sql-change-authorized` PR label.

Client rendering check (2026-12-08, server `696bbcfba8`, level 60): the six checked descriptions (Ignite 502029,
Cataclysm 520218, Shielded by Flames 704275, Meteor 502056, Death From Above 520402, Dragon's Wrath 802173) render as
expected; the preflight was red (the installed client's DBC tables differ from the server set, though the records these
texts read are identical), so the check is formally inconclusive. The Cataclysm buff tooltip was not observed: the
client never listed the aura.

## Owner rulings applied

From the owner's answers of 2026-12-07 and 2026-12-08 (questionnaire page):

| Card | Answer |
|---|---|
| Q-py-1 | B: percent cooldown cuts take a share of the full cooldown |
| Q-py-2 | A: the server keeps the DBC per-level points; the texts are aligned |
| Q-py-3 | B: Ignite adds 0.09 spell power per tick |
| Q-py-4 | A: self Reborn from Ash restores the flat health and mana, as on an ally |
| Q-py-5 | B: "Ember spenders" in Alexstrasza's Gift and Fire and Brimstone is every Ember spender |
| Q-py-6 | B: Dark Iron Legacy boosts the next Explode or Lava Shard only |
| Q-py-7 | A: Shielded by Flames adds 0.30 x the healer's Spirit |
| Q-py-8 | A: Ignis Ultimatus keeps its text (resistances ignored), no change |
| Q-py-9 | A: two new pending SQL files authorised; F22 needed none, so only the text file exists |
| Q-py-10 | B, with questions on rows 5 (Meteor) and 6 (Death From Above), answered by Q-py-10b |
| Q-py-10b | A: both corrections approved (given in conversation, recorded on the page) |
| Q-py-11 | A: Draconic Invocation's Embers are not "generated", as on live |
| Q-py-12 | A: Fired Up! and Arsonist reach every Ember spell |

## Shared tool changes

All are test tooling with no in-game effect.

| Item | Change | ADR |
|---|---|---|
| T1 | opt-in `code_rank_chains` (Echo of Nozdormu's ten ranks); `$spi` read like `$SPI` | 1653 |
| T2 | a removed effect read by another spell is unmeasurable; opt-in `rolled_done_damage_fold` | 1654 |
| T3 | reagents in `cast_combat`, resisted-buff dispel shape, "unlock" loot promises | 1655 |
| T-g1 | a player cast may carry `target_owner`; `ally_setup_casts` gains `target` and `auras` (harness C++ in `CoAGameplayTest.cpp`) | 1656 |
| T-h1 | `cancel_aura_after_ms` option (client cancel after the trigger) | 1657 |
| T-i1 | `duration_mod_effect`, added earlier on this branch, removed in favour of `talent_arm`, with its first ADR | none |
| T-j1 | opt-in `per_tick_literal_totals`: a listed literal total is judged per tick | 1658 |

## Verification

The owner's rule for this class: no full or class-wide rerun of the finished classes; target only what the shared
changes reach; one full run, of the Pyromancer. The owner will rerun all classes once the 21 are done. The
`conformance.py rerun` command printed by the source stage (for `CoAGameplayTest.cpp`) was therefore **not run**.

- The 16 other finished classes regenerate identical to their committed digests (source stage, 82 passed, 0 failed,
  `20261208-072528`; checked again with the finishing commit).
- The only shared line a finished class executes is the player cast with `target_owned_entry` (Tinker), unchanged in
  behaviour by code reading. Stored scenarios `tinker-repair-shot-overcharges-full-beacon-10018` and
  `witch-doctor-summons-fear-immune-14724`: `VERIFY ALL: PASSED` twice (`20261208-075106`, `-075146`). Tinker `prove`
  of 524834 and 801801: 15 labels `ok` in both runs, no flip (inner runs `INCOMPLETE`, exploratory-only set).
- Source stage before the pair: `VERIFY ALL: PASSED`, 82 passed, 0 failed (`20261208-075503`).
- `audit-extra --strict`: extra 29, excluded 1, unaccounted 0, missing DBC 0.
- Verdicts of the finished classes' stored runs were not replayed: the digests do not cover `compare` judging, which
  was argued by code reading.

## Known differences and observations not fixed

- **PvP factors on Supernova (F42).** On a player the explosion does 774 against 1,771 on creature 36 (x0.35 between
  the two reads). The player figure is 2,214 x 0.70 (class PvP aura 887112) x 0.50 (Resilient Constitution 560034).
- **F45 depends on script order.** It relies on the shared resource script registering before the class script
  (`CoAScriptLoader.cpp:511` against `:552`); its regression fails if the order changes.
- **Ignite single-reading limit.** 24 Ignite `aura_amount` labels are `measured` (one read of a rolled rank, ADR 0018
  D4) and 25 `effect_value` labels `not_measured`. A wrong per-tick amount inside roll / 7 is not caught by one read;
  claim 264's behaviour labels cover the tick count and totals. The `*7` of the tooltip does not follow a duration
  modifier.
- **Death From Above 520403 spell power.** No gap: the tick is (676 + spell power x 1.0) x 0.8, the coefficient of the
  text. The class aura 887012 scales every tick by 0.8 and Draconic Aspect 802117 adds 39 spell power from Intellect,
  so the entries read 572 at 0 added spell power and 1,372 at 1,000.
- **Death From Above flight** is not implemented (#14407), so Soar runs its full 10 s.
- **Alert `800796 attribution_phoenix`.** Phoenix heals are credited to the player. No tooltip names the source; no
  change, no claim.
- **Supernova stun and root lengthening (I3, M7).** Order against the 10 s PvP cap on a refresh is unsettled; with a
  Witch Doctor field two +50% sources give 2.25; `AURA_UNIQUE` re-applications could compound (latent). No stun or root
  carries `SPELL_ATTR7_NO_TARGET_DURATION_MOD` today (reviewer's scan).
- **Neltharion's Resolve.** A holder already fear-immune from another source still loses the ward; a fear among other
  effects leaves it; two Pyromancers' wards on one holder go together. Live data says nothing on the three.
- **Log shape.** Magma Skin's retaliation is `SPELL_DAMAGE` of 524623 here, `DAMAGE_SHIELD` of 680387 on live. Sulfur
  Fumes stack to 5 and multiply the blast; 503864 cuts no cooldown (no text contradicts them).
- **Other open points.** 520826 against Magic debuff-resistance auras; Phoenix Dive's shield under the two spender
  talents; live gains of 3 Embers in one line with no identified source; the Phoenix model during a dive in dormancy.
- **Not placed in the tool.** `803546 no_resist_player` (no option puts the aura on the enemy player; the F42
  regression stands) and a stronger `520488 ward_used_up_caster` design.
- **Engine lead, not a class claim.** The breakable crowd-control damage allowance at levels 55 to 58 may be double
  live's.
- **Other classes (M-2-11), read only, nothing measured or fixed.** `ModifyHealReceived` overrides with fixed argument
  names in `AscensionStarcallerContracts.cpp:374`, `AscensionCultistContracts.cpp:388`,
  `AscensionWildcardSkillcards.cpp:995, 1028`, `AscensionCrowsCache.cpp:1076`,
  `AscensionMysticEnchantBonus.cpp:294` and `AscensionMysticEnchantScripts.cpp:152` (line numbers at `81323f249d`); the
  same `outgoing` event shape in Barbarian, Felsworn, Guardian, Necromancer, Starcaller, Templar, Witch Doctor, Witch
  Hunter and Knight of Xoroth; Cultist 800432's rolled-damage verdict would change without the opt-in fold key.

## How to reproduce

From the repository root, with the DBC set above (`coa-verify` is the workstation wrapper of `tools/verify_all.py`):

```
python -B apps/coa-gameplay-test/conformance/conformance.py generate --class 24 \
    --out .cache/conformance/pyromancer-final
coa-verify --ram --stages gameplay --gameplay-jobs 2 --gameplay-cpu-spread \
    --scenario .cache/conformance/pyromancer-final/scenarios/*.json
coa-verify --ram --stages source --base origin/main
```

Then `conformance.py compare --build` and `audit` on the run.

## Cost

`conformance.py cost --transcripts ~/.claude/projects/<controller project> --since 2026-12-07T00:00:00+00:00` on
2026-12-08, before the finishing commit: 1,112.1 M input tokens of which 1,090.9 M cache reads, 5.20 M output tokens.
Of these, 3 subagents (42.7 agent-minutes) used 28.7 M input and 0.21 M output; the rest is in the top-level session
transcripts of the project directory, for which the tool records no agent-minutes.

Not recorded: the Gemini children of the Antigravity provider (outside Claude transcripts), sessions that ran outside
that project directory, and whatever ran after the measurement, including the agent that wrote this file. Dollar cost
is not computed.
