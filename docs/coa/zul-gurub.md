# Zul'Gurub restoration — state of play and plan

This documents the state of Zul'Gurub (map 309) on CoA before `feat/zg-restoration`, compared with the live
Ascension CoA raid, and what the branch is to change. As with [Molten Core](molten-core.md), every row is tagged with
the evidence it rests on, and every open point stays open rather than guessed.

## 1. Summary

Live CoA ran Zul'Gurub on four difficulties — Normal, Heroic, Mythic and Ascended — with per-boss achievements for
each (Normal, Heroic, Mythic, Ascended 10/25, Nightmare). The client still offers all four: `MapDifficulty` 67-70
(difficulty 0-3) and `LFGDungeons` 420/42/435/450 are present and byte-identical to the server's DBC.

The server only has Normal:

- `dungeon_access_template` holds one row for map 309 (id 20, difficulty 0, level 50). There are no 1xxxxx, 2xxxxx
  or 3xxxxx creature templates, every `difficulty_entry_1..3` is 0 and every spawn is `spawnMask` 1, so Heroic,
  Mythic and Ascended cannot be entered.
- Boss health in `coa_boss_flex` is "built, not measured" and runs above the one live clear on record.
- Several boss timers differ from that clear, and some boss, add and trash spells cast live are missing.
- Hakkar's Normal loot lacks the raid cache, the Offering Key and the sigil. Quest reputation, 57 quests and 27
  Zandalar vendor items are missing or wrong.

## 2. Evidence

| tag | source | what it holds for ZG |
|---|---|---|
| **log** | CoA combat log `2026-08-02-18.28.55 WoWCombatLog.txt` (db.exil.es archive, old-logs) | the longest live run: 11 players, 10 from Gri'lek on. No Jin'do, Hakkar, Gahz'ranka, Hazza'rah, Renataki or Wushoolay |
| **wdb** | client caches (AscensionDB, client captures) | creature ranks, HealthModifier, ManaModifier, displays; quests; items |
| **exiles** | db.exil.es export 2026-09-13 | boss kits (spell lists), absolute health, loot |
| **sub** | db.exil.es dump 2026-10-04 | loot per difficulty for all 13 bosses, spawns, quests, vendors |
| **dbc** | installed game client vs `data/dbc` | Map, MapDifficulty, LFGDungeons, DungeonEncounter, Spell, SpellDifficulty: identical |
| **tavern** | coatavern.com | items, spells and achievements only; NPC and quest pages return 404 |
| **descension** | Project Descension (78dcaeeb) | stock ZG scripts; WDB and Exiles staging rows for the Loa Avatars and Heart of Hakkar |
| **video** | YouTube c7iqfz04PmI (launch-day Normal, 7 bosses incl. Hakkar) and 6ihbw1PKc2E (Mythic, 2026-08-04: Arlokk, Thekal, Mar'li wipes) | Zandalar drops, per-kill runes and commendations, avatars in their temples, Mar'li's Ascended Hatch Eggs bar |

A value found only in an archive (exiles, sub, or a lone wdb row that contradicts other sources) needs approval before
it goes into a fix. Health in exiles and sub does not scale consistently against the log (ratios 5.4x-10.2x), so
neither is used as a health target.

## 3. Access and difficulties

| item | server | expected | evidence |
|---|---|---|---|
| `dungeon_access_template` | id 20, difficulty 0, level 50 | difficulties 0-3, level 60 (LFG target 57-60) | dbc |
| variant templates | none | entry + 100000 / 200000 / 300000 for bosses and trash, `difficulty_entry_1..3` | dbc, sub, tavern |
| attunement | none | Ascended requires an attunement begun "by speaking with the appropriate NPC"; NPC and quest unknown | dbc (`Tutorial.dbc` 142) |
| `lfg_dungeon_template` | none | unknown; nothing shows live ZG in RDF | — |
| release gate | `StageZulGurub` 4, dist `ReleaseStage` 3: closed by default | config decision | — |

Last Checkpoint (tester, 2026-12-04, round 14): the first pull of each boss makes its checkpoint the instance's Last
Checkpoint, and the client's death window offers the button (SMSG 0x767). Its request (CMSG 0x774) revives a dead
player there, corpse or ghost, except while an encounter is in progress or for Ironman, Survivalist and Felforged
characters. Only a pull activates a checkpoint, whether the raid then kills the boss or wipes; a boss that is dead
without a pull recorded since the instance loaded (after a server restart) activates none, and pulling an earlier
boss again does not move it back. Release Spirit is refused during an encounter and otherwise takes the stock path to
the graveyard. The positions are the tester's per-boss `.gps` screenshots, which replace the round-11 spots; Jeklik's
is the later Altar of Hir'eek screenshot. Venoxis's checkpoint (round 16) is the tester's temple stairs screenshot,
0.61 yards lower to stand on the measured floor; Mandokir's, Gri'lek's (Edge of Madness) and Thekal's face the
other way since round 16, toward their boss.

| boss (id) | checkpoint (x, y, z, o) |
|---|---|
| Mar'li (2) | -12314.134, -1649.9927, 130.26102, 1.0714598 |
| Mandokir (6) | -12291.713, -1898.7659, 130.28117, 5.3442239 |
| Arlokk (3) | -11535.33, -1622.0432, 71.32377, 6.2315106 |
| Edge of Madness (9) | -11938.061, -1841.0674, 56.711193, 5.9157417 |
| Jeklik (0) | -12092.36, -1477.7301, 123.008354, 3.0606945 |
| Venoxis (1) | -11989.372, -1643.4437, 34.173439, 4.4133735 |
| Jin'do (7) | -11589.544, -1324.3002, 78.167824, 1.1056631 |
| Thekal (4) | -11716.114, -1903.292, 54.995417, 4.3646051 |
| Hakkar (5) | -11791.329, -1555.1622, 19.605633, 4.760431 |

## 4. Bosses

Measured health per player is net damage taken in the log divided by the group size; flex is assumed linear.

| boss | server `hp_d0` per player | measured per player | timers to retune (script → log) | missing live spells |
|---|---|---|---|---|
| 14517 Jeklik | 497,928 | 370,178 | Mass Fear 48 → 44 s, Greater Heal first 29 → 21 s, Call of Hir'eek first 20 → 22 s | — |
| 14507 Venoxis | 497,928 | 370,221 | Renew 24 → 28 s, Holy Nova 18 → 17 s | — |
| 14510 Mar'li | 497,928 | 370,327 | Web Spray 55 → 45 s, Poison Shock 25 → 45 s | 2118140 Burrow, 2118150 Poison Nova |
| 14509 Thekal | 248,964 | 188,435 | Disrupting Shout → 25.8 s, War Stomp and Speed Slash → 40 s | — |
| 14515 Arlokk | 497,928 | 367,800 | Claw Storm 20 → 55 s | — |
| 11382 Mandokir | 622,364 | 510,568 | Mortal Strike 10 → 12 s | — |
| 14834 Hakkar | 647,307 | 582,793 | Blood Scythe 12 → 15 s, Blood Siphon 90 → 59.5 s first, 79.5 s repeat | 2118607 Pool of Corrupted Blood |
| 15082 Gri'lek | 318,182 (tester video, `rev_20261104_05`) | above 133k (not killed at 11); 3.5 million at 11 in the tester's video | Ground Slam 13 → 24 s first, 25 s repeat | — |
| 11380 Jin'do, 15114 Gahz'ranka, 15083-15085 | — | no log | unknown | unknown |

All bosses and adds: Fierce Blow 975011 and Knockdown 520871 are cast live and absent on the server (Molten Core
precedent: `rev_20261005_10`/`_11`).

Adds still on stock AzerothCore kits, CoA kits seen in the log:

| entry | add | live kit |
|---|---|---|
| 11347 | Zealot Lor'Khan | 2118260 Greater Heal, 2118261-2118263 Storm Shield, 2118267, 2760204 Holy Ward |
| 11348 | Zealot Zath | 2118250 Sinister Strike, 2118252 Blind, 2118255 Disarm, 2118263, 2760204 |
| 14988 | Ohgan | 2106616 Shred Armor, 2106617 Dash, 570147 (role unknown) |
| 15117 | Chained Spirit | 2118426 Resurrection |
| 14750 | Gurubashi Bat Rider | 350048 Infected Bite in place of 16128 |
| 15041 | Spawn of Mar'li | 2118117 Growth |
| 15101 | Zulian Prowler | 2118350 Prowl, 2118351 Shred, 2118352 Shadowstep |
| 11357 | Son of Hakkar | 2118675 Pool of Poisoned Blood |

Archive-only boss points (approval needed):

- Heart of Hakkar: the log has 92005 (wdb rank 3, model 28887, HM 17.55); the script uses 9780022
  (`boss_hakkar_coa.cpp`), an id that is "Netherstorm Fel Quests" in sub.
- Ohgan rank 1, Spawn of Mar'li display 959, Powerful Healing Ward named "Healing Stream Totem" (wdb). Ohgan's
  display 215271 is applied (section 7).
- Exiles-only spells never cast in the Normal logs: Venoxis 2118081, 2118085, 2118045 (the Ascended logs cast all
  three). Jeklik casts 2106125 Bat-tering
  Charge every 20 s in `2026-08-02-19.50.33`.

## 5. Trash and spawns

HealthModifier matches wdb on every trash entry and stays. Live kits from the log (all ids present in the client and
server Spell.dbc):

| entry | trash | change |
|---|---|---|
| 11338 | Hakkari Shadowcaster | 15232 → 350383, 20741 → 350386 |
| 11350 | Gurubashi Axe Thrower | add 2118900, 2118901, 2118905; 8269 → 340021 |
| 11351 | Gurubashi Headhunter | 15708 → 340009 |
| 11352 | Gurubashi Berserker | 15588 → 340080, 11130 → 340164, 8269 → 340021; Trauma 2118910 on every Thunderclap hit |
| 11359 | Soulflayer | 8269 → 340021 |
| 11361, 15068 | Zulian Tiger, Zulian Guardian | no AI: add 24332 Rake, 24333 Ravage |
| 11368 | Bloodseeker Bat | add 2106151 Vampiric Bite, 2106156 Frenzied Dive |
| 11373, 14884 | Razzashi Cobra, Parasitic Serpent | 24097 → 2118075 |
| 11830 | Hakkari Priest | 22883 → 85309 |
| 14532 | Razzashi Venombrood | add 2118914 |
| 14821 | Razzashi Raptor | 8599 → 340031, 24339 → 350048 |
| 15043 | Zulian Crocolisk | 13445 → 340516 |
| 15111 | Mad Servant | 24611 → 350395, 24612 → 350399 |

Fierce Blow 975011 and Berserking 1126297 are cast by almost every trash type live.

wdb corrections: ManaModifier 11339, 11340, 11830, 11831, 14825 → 1.35; 11388 → 0.3375; 14883, 15111 → 0.65.
14826 Sacrificed Troll display 14391 → 27651.

Spawns: server 927, sub 807, 792 guids shared. The gap is AzerothCore pools and random-entry rolls, not extra
creatures. Open, archive-only: entry swaps on 51391 (→ 11338), 51389, 51392, 51394, 91457, 49139, 49195-49197;
sub-only guid 200616 Hakkari Priest; possible stacked duplicates 49149 and 52265-52271. The 37 gameobject templates
match sub.

## 6. Loot, items, reputation, quests, vendors

Tier item ids are confirmed by wdb and tavern: Heroic base + 300000, Mythic base + 1300000, Ascended base + 200000.
All 520 item ids that sub lists in ZG boss loot exist in `item_template`.

| item | server | expected | evidence |
|---|---|---|---|
| Hakkar Normal | no cache, key or sigil | 1400023 Cache of the Blood God 100 %, 97725 Offering Key 100 %, 60108 sigil 1 % | wdb, exiles, sub |
| boss sigils (13) | absent | 1 % each | exiles, sub |
| Edge of Madness blood items 19939-19942 | 20 % | 100 % | sub, TBC data |
| variant loot | unreachable | tiered ids per difficulty | sub only |
| Hakkar caches per tier | — | Heroic 1400039, Mythic 2400039, Ascended 2400039 (sub) or 2500039 (tavern, server item) | uncertain |
| quest reputation, 81 ZG quests | `RewardFactionOverride` → +100/150/200 | override 0 → +250/350/500 | wdb, exiles |
| MinLevel 8048, 8184-8192, 9208-9210 / 8183 | 58 / 58 | 10 / 60 | wdb, sub |
| missing quests | — | Zanza 1508184-1508189, [HEROIC] Paragons 208053-208079, Heart of Hakkar 208183/308183/408183, Inscriptions 208184-208198, Hero's Call 77878 | wdb, questcache; givers unknown |
| Rin'wosho 14921 | 22 items | plus 27 reputation-gated CoA items 195065-195097 | wdb, sub |

Both videos show Zandalar pieces dropping from bosses (Thekal: Zandalar Augur's Hauberk; Arlokk: Zandalar
Freethinker's Armguards), so the sub chances of 3.333 % on the priests, Mandokir and Jin'do are used. Every boss
kill in the Normal video gives each player 175 Runes of Ascension and 2 Raider's Commendations; Hakkar gives 2500
runes, 6 commendations and Dungeon Spoils. 2500 exceeds a loot row's 8-bit count, so Hakkar's script hands those
runes to every player who tapped him. The variants take the Normal amounts. Dungeon Spoils on Hakkar: 2021814 on
Normal (video) and Ascended (as Ragnaros), Heroic 1202039 and Mythic 1027965 (sub). The Hakkar kill shows no Cache
of the Blood God, so Normal Hakkar drops none (user decision 2026-11-04); the higher tiers keep theirs.

Archive-only loot (approval needed): Battleweaver pieces as boss drops (sub only), 0 %-chance CoA pieces on bosses
and 43 trash greens, Edge 12504, Gahz'ranka 12503 and 1022739.

Left as is unless decided otherwise: quests 580290 and 580295 carry local Path to Ascension titles and MinLevel 8.

## 7. Changes on this branch

| change | migration or file | evidence |
|---|---|---|
| Heart of Hakkar is 92005 (rank 3, model 28887, HM 17.55, MM 1.755, faction 28); 9780022 stays an unused template | `rev_20261025_80`, `boss_hakkar_coa.cpp` | log, wdb |
| rank 1 on 11360, 11368, 11387-11391, 14826 (not trigger 14758); ManaModifier corrections; 14826 display 27651; guid 51391 → 11338 | `rev_20261025_81` | wdb, sub |
| Hakkar Normal: 97725 Offering Key 100 %, Cache of the Blood God 1400023 100 %; 13 boss sigils 1 %; Edge of Madness blood items 100 % | `rev_20261025_82` | wdb, exiles, sub |
| access rows for difficulties 0-3 at level 60; every map-309 spawn on `spawnMask` 15 | `rev_20261025_83` | dbc |
| Heroic, Mythic and Ascended templates for 61 families at +100000/+200000/+300000, health and melee damage ×1.44/×1.88/×2.32, `coa_boss_flex` hp_d1..d3 on the same ladder | `rev_20261025_84` | wdb (Hakkar, Mar'li, Arlokk, Bloodseeker Bat), Molten Core precedent |
| own loot ids for 39 boss variants, 642 rows; Hakkar caches 1400039 / 2400039 / 2500039; no Battleweaver pieces | `rev_20261025_85` | sub |
| the 27 Zandalar pieces at 3.333 % on the priests, Mandokir and Jin'do, each tier with its own item ids; Rune of Ascension 375250 ×175 and Raider's Commendation 400750 ×2 at 100 % on all 13 bosses and their variants; Hakkar ×6 commendations, Dungeon Spoils, and 2500 runes from his script | `rev_20261025_93`, `boss_hakkar_coa.cpp` | video, sub, Molten Core ids |
| flex loot: those seven bosses add one extra Zandalar piece at 15-19 players and two at 20-25 (`coa_flex::CountPlayers`), drawn from the tier's 27 pieces without repeating one already in the loot; today's tables stay the 10-14 player baseline | `zzzz_rev_20261220_20`, `ZulGurubFlexLoot.cpp` | user decision 2026-12-20, Molten Core precedent |
| quest reputation from the faction reward index (+250/+350/+500); MinLevel 10 and 60 | `rev_20261025_86` | wdb, exiles |
| Rin'wosho 14921 sells the 27 CoA reputation items | `rev_20261025_87` | wdb, sub |
| trash kits from the log; Fierce Blow 975011 and Berserking 1126297; SmartAI on 11361, 11387, 14880, 15068 | `rev_20261025_88` | log |
| boss timers from the log, Mar'li's Burrow and Poison Nova, Fierce Blow on bosses and adds; zealot, Ohgan, Chained Spirit, Bat Rider, Spawn of Mar'li and Zulian Prowler kits | `modules/mod-coa-raid-difficulty/src/*_coa.cpp`, stock `ZulGurub/*.cpp`, `rev_20261025_89` | log |
| Loa Avatars 666988-666992 (faction 35, level 63): each avatar is a passive spawn in its priest's temple (guids 9999801-9999805), respawned at every reset and pull if a past pull drained it; at 50 % the priest drains it with Drain Power (-99 % damage taken) until it dies, then gains the Gift of the Blood God and its second kit; Hakkar drains the avatar of every living priest at the pull and gains that Aspect when it dies | `rev_20261025_90`, `zg_coa_common.h` (`LoaAvatar`), the five priests, `boss_hakkar_coa.cpp` | wdb, log, dbc, video |
| Mar'li: Hatch Eggs at 17 s and every 30 s, in both forms and on every difficulty; Poison Bolt Volley in both forms | `boss_marli_coa.cpp` | video (DBM bar), tester |
| Thekal: no false death, no zealot revival, no tiger phase at full health; tiger form when the avatar dies; Rip comes only from Speed Slash cuts, and Speed Slash ends after 17 s | `boss_thekal_coa.cpp` | log, tester |
| boss achievements per difficulty: Normal, Heroic, Mythic and Ascended criteria get `achievement_criteria_data` scripts that match the exact difficulty | `rev_20261025_91`, `AscensionAchievementConditions.cpp` | dbc |
| Mandokir: Threatening Gaze 4 s, then Menacing Gaze 4 s; a hostile spell with a power cost on the global cooldown gives Sentenced to Die and Decapitate; Mounted in the fight (see rounds 9 and 10); Bloodlord's Presence (no durability loss) at the pull; Whirlwind as each Berserker Charge lands, in the charge's place when nobody is out of melee (see the 2026-11-04 row) | `boss_mandokir_coa.cpp` | dbc, log |
| Gurubashi Berserker: Trauma lands with every Thunderclap hit, never as a cast of its own | `rev_20261102_93` | log |
| Edge of Madness: the Brazier of Madness has no lock (Gurubashi Mojo Madness not needed) and always summons Gri'lek; the encounter credits Gri'lek | `rev_20261102_94` | wdb, log |
| Jin'do: the Brain Wash Totem casts Brainwash 2118502; the Powerful Healing Ward casts Healing Stream 2118504 (1 % of missing health per second) and loses its stock heal and melee | `boss_jindo_coa.cpp`, `rev_20261025_92` | dbc, wdb (ward named "Healing Stream Totem") |
| tester feedback of 2026-11-03 with Pigeon's spell review: Poisonous Fangs, Furious Strikes, Shredding Claws and Razor Claws proc on melee hits, the snakes' Fangs stack Venoxis's own Virulent Poison while he fights; Gri'lek's Trauma has difficulty spells; Venoxis's and Hakkar's pools vanish on reset and death; Hakkar summons one Son per wave; Jin'do's shades despawn on his death and Banish lands on the pit floor; Mandokir's Mortal Strike needs melee range and his charge keeps threat; the Chained Spirit's resurrection leaves no resurrection timer; Bat Riders can be stunned and die by their Unstable Concoction; Arlokk takes panther form at 50 % for the rest of the fight; Spawn of Mar'li and Zulian Prowlers are elite, Parasitic Serpents level 60 | `rev_20261103_91`, the boss scripts, `boss_jeklik.cpp`, `SpellInfoCorrections.cpp` | tester, live log, dbc |
| tester answers checked against the live logs of 2025-12 to 2026-08: Jeklik's Terrifying Screech fears (2106137) everyone within 20 yards; Mar'li's Web Spray is cast at her victim, so its 20-yard webs land (35 yards since 2026-11-08); the Heart of Hakkar takes the damage it passes to Hakkar, and the siphon ends when it breaks | `boss_jeklik_coa.cpp`, `boss_marli_coa.cpp`, `boss_hakkar_coa.cpp` | tester, live log, dbc |
| tester feedback of 2026-11-04 checked against the live logs: Thekal's War Stomp 2118227 hits his target 12 s into tiger form and every 40 s, Speed Slash picks a new target every 2 s; three Parasitic Serpents 14884 break out when Venoxis's Parasitic Poison 2118041 ends or is dispelled; Arlokk vanishes (2118312) when she becomes a panther, Shadowsteps to a Ravage 11 s later and every 55 s, Claw Storm 18 s and Vanish 26 s after each Ravage (44 s since 2026-11-08), Claw Storm does not apply Razor Claws (it does since 2026-11-08), and her bleeds end with her death or with the bleeding player's death (the DBC keeps Razor Claws 2118326-2118329 through death, so a battle-resurrected player bled out again); Jin'do casts no Hex or Banish, his totems lose one health per hit (Brain Wash Totem 5, ward 15 or 25 above Normal), three Brain Wash Totems (five above Normal) at 16 s, the ward at 21 s and Animate Bones at 23 s, each on a 60/60/30 s cycle, the Blood Pit starts empty and the risen trolls use Fierce Blow; Will of Hakkar only on Mythic and Ascended, at 45 s; the heart floats 8 yd up with model 428001 at scale 2; a Son of Hakkar leaves its pool only where it dies; overlapping Pools of Corrupted Blood hurt like one; Ohgan's abilities start whoever pulls him | the boss scripts, stock `boss_mandokir.cpp`, `rev_20261104_00`, `rev_20261104_01` | tester, live log, dbc |
| Mar'li comes up from Burrow on the player farthest from her and stays on them for 8 s, untauntable, whatever threat the tank holds; the hunted player carries Menacing Gaze 2118141 meanwhile | `boss_marli_coa.cpp` | tester 2026-11-04, user decision |
| the Cache of the Blood God (1400023, 1400039, 2400039, 2500039) opens into one of Hakkar's own items for its tier, never the Heart: each has the loot flag, the `item_coa_dungeon_spoils` opener and Hakkar's 14 items in one equal-chance group; before, none had loot | `rev_20261104_00` | tester 2026-11-04 |
| Mar'li's Hatch Eggs marks the ten free eggs nearest the players, and each hatches one Spawn of Mar'li 10 s later; Infest takes the nearest free egg at once, and Evolve swells it (since 2026-11-13, see round 6) | `boss_marli_coa.cpp` | tester 2026-11-04 |
| Jeklik starts on the ground below her cave (-12273.9, -1407.77, 132.223), where stock landed her, and fights as a troll from the pull without the bat-form descent | `rev_20261104_04`, `boss_jeklik_coa.cpp` | tester and live videos 2026-11-04 |
| Jeklik's Bat-tering Charge 2106125 reaches only players beyond 8 yards and within 25 yards (stock Jeklik's Charge, 8-25 yd); the DBC's 100 yd let her charge ranged players and healers at 30 yd and more | `boss_jeklik_coa.cpp` | tester 2026-11-04, vanilla 22911 |
| Mandokir: Mortal Strike, Mortal Strike, Berserker Charge, and Whirlwind begun as the charge lands, not on its own timer about a second later; a Mortal Strike due during the Whirlwind follows when it ends | `boss_mandokir_coa.cpp` | tester video 2026-11-04, live log 2026-08-02 |
| Gri'lek 15082 has 318,182 health per player on Normal (458,182, 598,182 and 738,182 above), from the tester's video of 3.5 million at 11 players; it was 108,341, about 1.19 million at 11 | `rev_20261104_05` | tester video 2026-11-04, user decision |
| Ohgan (14988 and its tiers) uses display 215271, model 15271 at a client scale of 2, with its own model info (bounding radius 0.7, combat reach 3); he runs in from the arena entrance when Mandokir is pulled instead of appearing at his side | `rev_20261104_03`, `boss_mandokir_coa.cpp` | wdb, dbc, tester 2026-11-04, user decision |
| tester feedback of 2026-11-08 checked against the live logs: Jeklik's Terrifying Screech comes the moment her charge stuns (12 of 12 landed charges), or in its place when nobody is in reach, not on its own timer; each Parasitic Serpent hunts a different player from Venoxis's threat list; serpents have 979 and Spawn of Mar'li 3,304 health per player on the ZG ladder; Gri'lek's Ground Slam is cast at his victim and his melee is calibrated to the live median hit (DamageModifier 85.7 / 123.4 / 161.1 / 198.8); Mar'li's Web Spray webs everyone in sight within 35 yards and she is hidden (display 22452) while burrowed; Mandokir cannot be attacked or selected on his ledge, charges a random player out of melee and rides Ohgan's double-size display 215271; Thekal's tiger form starts War Stomp's 2 s cast at 1 s and Speed Slash as it ends (3 s), Speed Slash keeps his threat list and every cut applies Rip; Arlokk Ravages her highest-threat target, a Claw Storm hit applies Razor Claws with an 8% chance (live: 34 of 452 hits) and Vanish follows 44 s after each Ravage; the Shade of Jin'do 14986 never melees and casts Seeking Shadow Bolts (2118556, a Seeking Shadow Bolt on every player every 4 s) until it dies; Hakkar can be taunted (CreatureImmunitiesId -273); the side Sons of Hakkar 49033/49034 respawn after 2 h; the Jinxed Hoodoo Pile's trap 180244 no longer summons the Gurubashi who casts Will of Hakkar | the boss scripts, `rev_20261108_02` | tester, live log, dbc, user decision |
| tester feedback of 2026-11-12: the Heart of Hakkar 92005 scales with tier and raid size (19,959 / 28,741 / 37,523 / 46,305 per player: Normal measured, the other tiers on Hakkar's ladder by user decision; the Ascended log's 95,396 came with a Hakkar at about 5x Normal); Arlokk's Zulian Prowlers 15101 (3,304 per player, from 36,342 at 11), Bloodseeker Bats 11368 (1,430 / 2,059 / 3,100 / 6,300, also the temple trash bats) and Frenzied Bloodseeker Bats 14965 (33,403 / 69,252 on Mythic and Ascended) get flex rows; Spawn of Mar'li has 8,431 per player on Mythic and 10,680 on Ascended, and its Mythic swing is 322 (DamageModifier 4.776); the Heroic, Mythic and Ascended templates carry the 2.2 raid health that CoA scaling applies on Normal only; Jeklik summons 6 Bloodseeker Bats every 30 s in both phases (raid-size scaled), plus a Frenzied Bloodseeker Bat every 30 s in bat form on Mythic and Ascended; Mar'li's Drain Life splashes to 32 % of the players within 100 yards (8 of 25; live 16 of 25, user: meet in the middle) once her channel starts, and the splash ends with the channel (Bronzebeard log of 2025-12-21); Infest and its festering spiderlings only on Ascended; Gri'lek's Ground Slam hits each player once (it was cast at every player and each cast hit everyone); Mandokir's Decapitate 2118410 and Mortal Strike 2118402 always hit (live: 12 of 12 and about 123 of 123 landed, never dodged, parried or missed, while the tanks dodged about 45 % of his swings); Mar'li's spider cycle is 58 s on Mythic and Ascended (Mythic log of 2026-08-04: 58.5 s; Bronzebeard Ascended of 2025-12-21: 56-58 s), Poison Shock comes 1.8 s after she leaves her Burrow, and her hunt lasts 21 s on Mythic and Ascended (Mythic log: 12-19 s on non-tanks after the shock; Normal and Heroic keep 8 s) | `rev_20261112_05`, `boss_jeklik_coa.cpp`, `boss_marli_coa.cpp`, `boss_grilek_coa.cpp`, `SpellFix.cpp` | tester, live log, user decision |
| tester feedback of 2026-11-12, round 5 (Mythic): Venoxis's Corpse Explosion (first 20 s into the snake form, live 19.9-21.4 s after Poisonous Fangs) and Mar'li's Evolve come on Mythic and Ascended only; Mar'li's Infest moves to her spider form on Ascended (15 s after the change, every 60 s), and its spawn carries Putrid Cloud 2118170 while alive and leaves Festering Cloud 2118176 where it dies (2118174 and 2118179 on Ascended); Mar'li comes up from Burrow at the player she hunts, not where she burrowed; the Heart of Hakkar rises with his size, 8 yards times his scale, so it stays in his chest when Hakkar's Power (24692, +20 % scale per living High Priest) grows him (reported 2026-11-12 from Mythic: well below its spot); a Mythic scenario checks Arlokk's Vanish | `boss_venoxis_coa.cpp`, `boss_marli_coa.cpp`, `boss_hakkar_coa.cpp` | tester, live log, dbc, user decision |
| tester feedback of 2026-11-13, round 6 (Mythic; Hakkar on Normal with four priests alive): Jeklik screeches in place the moment her charge lands instead of chasing her tank first (live: the cast starts 0-80 ms before the stun lands) and charges only players beyond 8 yards; Parasitic Serpents 14884 run 8 yd/s (speed_run 1.14286, the cobra 11373's, estimated; they ran 4 yd/s); Mar'li's Evolve swells the nearest free egg (+200 %, 1.75 to 3.75), which hatches 10 s later as a spawn that carries Evolve and never takes Growth (it hatched at once at scale 3 and grew to 4); Gri'lek gains +5 % damage done 1 s into the fight and every 20 s after, uncapped (hidden stacking aura 92432 at 5 per stack; live Trauma ticks rise 1.41-1.46x by 200 s and 2.0-2.13x by 424 s), and +5 % run speed with each step, uncapped (hidden stacking aura 1002357 at 5 per stack; testers: slow and kiteable at first, faster than players later); Arlokk's Vanish 2118312 survives hostile spell hits (live Mythic: 9.95 s through about 40 area hits; every area spell broke it), her Zulian Prowlers 15101 despawn when she dies, and her Razor Claws bleed keeps each difficulty's DBC amount per stack, 213 on Mythic (2118328) and 250 on Ascended (2118329), as their tooltips show (user decision; live Bronzebeard Mythic showed about 121-138); Hakkar drains the living priests' avatars one at a time, nearest first, the next when the last dies (each new Drain Power channel interrupted the previous one, so only one was devoured); the consumed Aspect of Bethekk gives Hakkar Razor Claws 2118325; Corrupted Blood ends on the raid when Hakkar dies or resets; the four-priest achievement credits a kill with all five priests alive (DBC text); Mandokir stands unmounted before the pull, no longer on Ohgan's display 215271 or with Mounted 2118412, and Ohgan still runs in from the arena entrance (user decision; he mounts Ohgan in the fight since round 9) | `boss_jeklik_coa.cpp`, `boss_mandokir_coa.cpp`, `boss_marli_coa.cpp`, stock `boss_marli.cpp`, `boss_grilek_coa.cpp`, `boss_arlokk_coa.cpp`, `Spell.cpp`, `boss_hakkar_coa.cpp`, `rev_20261113_61`, `rev_20261113_63`, `rev_20261113_64` | tester, live log, dbc, user decision |
| tester feedback of 2026-11-14, round 7 (Mythic; Hakkar on Heroic with priests alive): Ascended Hakkar and Jin'do berserk at 15 minutes with the Ascended raid berserk 2100213 (user decision; Hakkar keeps 26662 at 10 minutes below Ascended, Jin'do has none there); Venoxis's Parasitic Serpents 14884 stay until killed, so Corpse Explosion finds their corpses (the stock smart_scripts proc 23867 -> 23865 made each evade and despawn on its first hit), and a serpent whose prey dies turns on the raid; Mar'li's eggs are Spider Egg creatures 14915 (live client cache) that players can kill: Hatch Eggs makes the ten free eggs nearest the players cast Hatching 2118119 (10 s), each that finishes hatches one spider, a killed egg hatches nothing (live logs of 2026-08-04 and 2025-12-21), Evolve 2118116 is cast on an egg, which then hatches the evolved spawn, and a hatched or killed egg returns 30 s later (the 100 egg objects 179985 give way to creatures 9996100-9996199 on the same spots); Gri'lek's run speed stops at 16 stacks (+80 %) while his damage keeps rising; Thekal's Rip 2118240-2118243 ends on death and when Thekal dies (the DBC let it stay on a dead player, so a battle-resurrected player bled to death again); a stacking flat damage-taken aura such as Thick Pelt 556233 (-354 Physical) counts its stacks once in `Unit::SpellDamageBonusTaken` (the coefficient was multiplied by the stack and the level factor again, so 44 Razor Claws stacks met 44 x 44 x 354); Hakkar's avatars stand around him from the pull and he drains the nearest each time he loses another 15 % of his health, at 85 %, 70 % and so on (live logs of 2025-12-21, 2026-08-02 and 2026-08-09: in seven pulls each avatar died once the damage he took, Heart of Hakkar included, reached the same share of his health, 46-149 s into the pull; the one kill puts the step at 15.0 %; the end of Blood Siphon no longer interrupts a drain that replaced its channel), and Hakkar's Power 24692 keeps its damage and health but no longer grows him; under Menacing Gaze 2118423 every hostile cast of a spell that requires a power source and is on the global cooldown sentences the player, a free cast (Clearcasting) included, while heals and buffs do not (the script skipped casts whose paid cost was 0, so free damaging casts on Mandokir went unpunished); Mandokir's Whirlwind 2118408 hits everyone within 5 yards with 2118409 (100 % weapon damage) once a second, 1-6 s into the spin, as the live logs show (the stock trigger of 2118409 hit nobody; see round 8); Spider Egg health follows the live kills, 1,514 per player on Normal (2026-08-02: 18,171 with 12 players) and 3,812 on Mythic (2026-08-04: 95,307 at 25); Jeklik's Bat-tering Charge skips players within 9 yards instead of 8, 10.89 yards from her bat form's centre since both hitboxes count, so Sixfold Shot (807364, 5 yards) has room (user decision); Jin'do's totems stand on spread spots over the Bloodfire Pit, not 10 yards around him | `boss_hakkar_coa.cpp`, `boss_jindo_coa.cpp`, `zg_coa_common.h`, `boss_venoxis_coa.cpp`, `boss_marli_coa.cpp`, `boss_grilek_coa.cpp`, `boss_thekal_coa.cpp`, `boss_mandokir_coa.cpp`, `boss_jeklik_coa.cpp`, `Unit.cpp`, `rev_20261114_40`, `rev_20261114_41`, `rev_20261114_42` | tester, live log, wdb, user decision |
| tester feedback of 2026-11-15, round 8 (videos from the CoA PTR): Mar'li's Spider Eggs 14915 can be selected but not attacked by players until their own Hatching 2118119 starts, and an egg whose Hatching fails (Mar'li dies or resets mid-cast) is sealed again; Evolve 2118116 still reaches a sealed egg; eggs are immune to every crowd-control mechanic (charm, disorient, distract, fear, grip, root, silence, sleep, snare, stun, freeze, knockout, polymorph, banish, shackle, turn, horror, daze, sap), so no CC holds a Hatching; they gained no interrupt immunity (user decision), but Hatching itself has no prevention type, so Kick, Pummel or Counterspell cannot stop it and only killing the egg or Mar'li does; the Shade detection 24306 that Jin'do's Delusions give ends when the vision 2118511 ends, by expiry or dispel (it stayed, so the player kept seeing shades; round 10 drops 24306 and lets the vision reveal the shade); the Shade of Jin'do 14986 that Delusions summons appears at a random point 15 to 30 yards from Jin'do instead of on the cursed player, on ground no more than 10 yards above or below him, in his sight, out of the water and on walkable ground that his navmesh path reaches, so never on top of a wall or object (user request), or up to 15 yards from him in a random direction, stopping short of the first obstacle, when 32 tries find no such point; the cursed player still summons it, so it keeps that player's phase and its 240 s lifetime (user decision); Mandokir casts Level Up! 2118416 on himself for every kill, so its visual plays, yells "Ding!" (broadcast text 10505) on every kill instead of on streak kills 1, 3, 5, 7 and 10, and grows by stock Level Up's 24312 +20 % scale per kill, uncapped, back to his own size on reset (user decision; 2118416 has no scale effect); once Hakkar consumes the Avatar of Hir'eek six Bloodseeker Bats 11368 come at once and every 45 s, and once he consumes the Avatar of Bethekk four Zulian Prowlers 15101 do, which attack a random player at once instead of walking to Arlokk, and both leave with his death or reset (live logs of 2026-08-01, 2026-08-09 and Bronzebeard 2025-12-21: 108 bats in 15 waves on 2026-08-01); Whirlwind 2118408's periodic effect does name 2118409 (round 7 said it named no spell): the script prevents the stock tick and has Mandokir cast the hit on himself; the Blood Orb 92008 (display 462101) floats over the Blood Pit again as a prop players cannot attack (tester video, CoA log of 2026-08-24; spot, height, level, faction and flags estimated) | `boss_marli_coa.cpp`, `boss_jindo_coa.cpp`, `boss_mandokir_coa.cpp`, `boss_hakkar_coa.cpp`, `rev_20261115_43`, `rev_20261115_44` | tester, live log, wdb, dbc, user decision |
| tester feedback of 2026-11-15, round 9 (Bronzebeard video of 2025-11-13 from 27:10): Mandokir engages the moment his ride down from the ledge ends, not on a 6 s timer from its start (he stood idle about 5 s on the arena floor; a 10 s fallback remains); when Ohgan comes within 10 yards in the fight (15 yards and from 55 s since round 10), Mandokir mounts him for 30 s, riding Ohgan's display 215271 (a passenger seat since round 10) with Mounted 2118412 (+20 % damage done, -20 % taken) while Ohgan carries Mounted 2118411 and keeps attacking his rider's target, and both stay selectable and attackable; 30 s after dismounting he mounts again when Ohgan is in reach (his timers wait while he casts, so a Whirlwind can hold either step back by up to 9 s), and he dismounts for good when Ohgan dies (user decision; neither Mounted aura is in any live log, so the 10 yard reach and the 30 s before the next mount are estimated, the 30 s ride is the tester's measure from 28:07 to 28:40); Whirlwind keeps its first hit about a second into the spin (user decision: the live logs show the first 2118409 hit about 0.95 s after the spin starts, over at least 41 spins) | `boss_mandokir_coa.cpp` | tester video, live log, dbc, user decision |
| tester feedback of 2026-11-16, round 10 (CoA PTR): Mandokir sits on Ohgan's back as a vehicle passenger (vehicle 485, a stand-in seat; no mount display of his own) instead of riding Ohgan's display while Ohgan fights beside him; he mounts no earlier than 55 s into the fight and only with Ohgan within 15 yards (testers; the video mounts 57 s after the pull), rides 30 s and mounts again 45 s after he dismounts (estimated); he casts Berserker Charge himself, on foot, 10 s into the fight and then 25 and 50 s apart in turn while Ohgan lives, as all six charges in the live log of 2026-08-02 do while Ohgan keeps hitting his own tank, and a charge due while he rides dismounts him first (user decision); every third 25 s slot, or every slot once Ohgan is dead or nobody stands out of melee, is a Whirlwind alone, so he still whirls every 25 s as that log shows; Jin'do resets once no living player within 250 yards (estimated) is in combat, whatever his ward, totems or shades still do (testers: he stayed in the fight after a wipe with a ward up; why is not reproduced); a Delusions curse is the vision 2118511 and one damage aura as in the live logs, and the vision itself reveals the Shade of Jin'do, so vanilla's 24306 no longer lands as a third debuff; the shade's own Seeking Shadow Bolts cast 2118556 ended its invisibility 24307 (an invisibility aura ends on a cast that breaks stealth), so every shade showed to everyone, which likely explains the shades dead testers saw (a retest without GM mode confirms it); it now casts without ending its auras; the Blood Orb 92008 is three times its size and the Spider Eggs 14915 1.5 times theirs (user request); Hakkar's Sons, bats and prowlers come up the stairs from the two platforms below him, taking turns (tester positions; the turn order is estimated); the Heart of Hakkar's missing nameplate is an uncertain expectation and unchanged | `boss_mandokir_coa.cpp`, `boss_jindo_coa.cpp`, `boss_hakkar_coa.cpp`, `rev_20261116_40` | tester, live log, dbc, user decision |
| tester feedback of 2026-11-20, round 11: each boss resets once the 2.5 s boundary check finds it past the line the tester marked across its way out, a straight line through the mark at right angles to the direction from the boss's home to the mark (Jeklik from her cave home; Mar'li's, Venoxis's, Thekal's, Mandokir's and Jin'do's homes are their spawns; the Edge of Madness line runs from the summon spot): Jeklik (-12104.9, -1478.3), Venoxis (-11992.4, -1657.1), Mar'li (-12240.4, -1680.8), Thekal (-11716.1, -1864.6), Mandokir (-12285.6, -1905.0), Jin'do (-11614.6, -1360.5) and Gri'lek (-11939.5, -1843.1); Hazza'rah, Renataki and Wushoolay keep their stock scripts and no line, Arlokk's mark is still awaited, and Hakkar keeps his platform height check | `zg_coa_leash.h`, the seven boss scripts | tester |
| tester feedback of 2026-11-20, round 11: Release Spirit revives the player at the nearest checkpoint whose boss is dead (§3), exact 3D distance; with no boss dead the player goes to the entrance as before. Mar'li and Mandokir share one spot, so the most recent kill never has to break a tie; Venoxis has no checkpoint yet | `AscensionDungeonRelease.cpp`, `zg_coa_checkpoints.cpp` | tester, user decision (nearest) |
| tester feedback of 2026-12-01, round 13: Mandokir also resets once he leaves a circle of 85 yards (estimated, between the ledge at 54.8 and the north plateau at 101.2) around the Chained Spirit ring (-12219.7, -1945.0), so a pull down the north-east ramp no longer keeps him in the fight; a Shade of Jin'do aims its Seeking Shadow Bolts bar 2118556 at a player carrying the Delusions vision 2118511, otherwise at a random player, never at a pet or guardian (live bolts hit players only); Razzashi Venombrood's Poison Volley 2118914 applies its poison 2118915 to each target it hits, with Heroic, Mythic and Ascended tiers 2118916-2118918 (live log of 2026-08-02; the volley's two effects are dummies, so it hit for nothing) | `zg_coa_leash.h`, `boss_jindo_coa.cpp`, `rev_20261201_00` | tester, live log, dbc |
| tester feedback of 2026-12-04, round 14: raid rules for every raid and the world boss maps 880-883 and 885-891: battle resurrections 1 up to 15 players, 2 for 16-24 and 3 from 25 (Mandokir 100), shown in the combat resurrection frame (world states 6000/6001) while an encounter is in progress; no free revive when a fight ends; Release Spirit refused during an encounter and otherwise to the graveyard; Last Checkpoint from the client's death window (§3), activated only by a boss's first pull, at the tester's per-boss `.gps` positions, Hakkar included, Jeklik's on the Altar of Hir'eek path; while Arlokk is vanished (2118312) no player detection finds her and no player, pet, guardian or area spell reaches her, which reverses the round-6 area hit by user decision; the leash lines stay as in round 11; Hakkar's room check evades him below Z 40.2 instead of 52, half a yard under the lower wooden stairs (.gps Z 40.73); the Delusions vision's +350% damage against undead also raises the melee, spell and periodic damage of the cursed player's pets and guardians | `AscensionBattleResurrection.cpp`, `AscensionRaidEncounter.cpp`, `AscensionDungeonRelease.cpp`, `zg_coa_checkpoints.cpp`, `zg_coa_leash.h`, `boss_arlokk_coa.cpp`, `boss_hakkar_coa.cpp`, `boss_jindo_coa.cpp` | tester, user decisions |
| tester feedback of 2026-12-06, round 15: Gri'lek's Relentless Pursuit 2118801 fixates him on the hunted player (threat no longer decides), so a tank no longer takes him back (#15067); Delusions of Jin'do 2118510 skips players in a healer specialization while another player within 100 yards is free of the vision 2118511 (user decision; the live logs curse anyone; #15066); Jin'do's Last Checkpoint moves from Z 77.48, 0.68 yards under the floor, to the measured floor at 78.17 (#15064, #15070) | `boss_grilek_coa.cpp`, `boss_jindo_coa.cpp`, `zg_coa_checkpoints.cpp` | tester, user, vmaps |
| tester feedback of 2026-12-09, round 16: Venoxis gets his own Last Checkpoint at the temple stairs, so his pull replaces Jeklik's; the Mandokir, Gri'lek (Edge of Madness) and Thekal checkpoints turn 180° to face their boss; a taunt while Arlokk channels Ravage 2118330 no longer drags her after the taunter, she chases her new target once the channel ends | `zg_coa_checkpoints.cpp`, `boss_arlokk_coa.cpp` | tester |
| tester feedback of 2026-12-19, round 17: the Cache of the Blood God rolls Hakkar's 14 items with equal chance again (PR #16295 had moved it to the Dungeon Spoils specialization pick, so a plate wearer got 18 Bloodsoaked Legplates from 25 caches); Mark of Arlokk 2118310 can land on the tank; under Threatening Gaze only a cast at Mandokir, or an untargeted hostile cast, brings Decapitate, not one at Ohgan; Speed Slash never sends Thekal to the player the last dash went to while another non-tank player is there; a wipe seals Mar'li's living eggs at once, so an egg her Hatch Eggs woke no longer stays open to players | `CoADungeonSpoils.cpp`, `boss_arlokk_coa.cpp`, `boss_mandokir_coa.cpp`, `boss_thekal_coa.cpp`, `boss_marli_coa.cpp` | tester, live log |

Normal boss health is unchanged except Gri'lek's and the Heart of Hakkar's. Knockdown 520871 is not added: it is a player ability, and the bosses are immune
to it in the log.

## 8. Still open

1. Normal health: the measured per-player values above, from one 11-12 player clear, are not applied.
2. Ascended attunement: `Tutorial.dbc` 142 says Ascended needs an attunement begun at an NPC. Neither the NPC nor
   the quest is in any source, so Ascended opens without one; no NPC is invented.
3. Missing quests: their givers are unknown.
4. Rune, commendation and Dungeon Spoils amounts on Heroic, Mythic and Ascended copy Normal; Ascended Dungeon
   Spoils is 2021814 as on Ragnaros. Only the Normal video shows them.
5. The Mythic Heart of Hakkar 1319802 is inferred from the tier offset; the dump has no Mythic row.
6. Trash variants keep the Normal loot id; Edge of Madness variants use the sub 11.111 % chances.
7. DamageModifier follows the health ladder as in Molten Core; no log measures variant melee damage.
8. The logs carry no timings for trash abilities and Berserking: the Molten Core windows are used.
9. Archive-only spawn swaps other than 51391, the sub-only Hakkari Priest and the possible stacked duplicates.
10. Mar'li's Burrow lasts an estimated 3 s, and the gaze aura on her hunted player is chosen here (no log shows
    it); Storm Shield stays on Lor'Khan, although the log mostly shows it on Zath; 2118267 "Storm Shield - Extra" and Shred's Razor Claws part are not scripted.
11. Estimated, not in any data: the avatars' level 63, faction 35 and position (the temple spots, a 10 yd
    ring around Hakkar); Ohgan's arena entrance (-12274.7, -1913.96), the gap in the chained spirits' ring on
    the north-west side; the order drain → death → Gift and Aspect; Mandokir's gaze order and Bloodlord's Presence once
    at the pull; which totem casts which spell; exact-difficulty achievement credit (no credit for a lower
    difficulty).
12. Left out for lack of data: Realm of the Blood God 2118425 (its phase 4 content is missing), Jin'do's Rise 2118561 (his shades cast Seeking Shadow Bolts since 2026-11-08), Hakkar's Dormant Heart 2118651, Animate
    Blood 2118640/2118641, Rain of Blood 2118642 and the meteor split 2118646.
13. Tester questions of 2026-11-04 that await a decision: Sons of Hakkar loot, the shades' area damage and
    Mandokir's items. Jinxed Hoodoo's Will of Hakkar was removed on 2026-11-08 (user decision). Decided without a change here: the battle resurrection limit gets its own change (the Blood Orb returned in round 8). Estimated: Jeklik's facing on the ground, and the 100 yd
    reach of Mar'li's egg search.
14. Checked only in game: the number and paths of the risen trolls (the totem spots: §8 item 19).
15. Tester remarks of 2026-11-04 without a change:
    - Mandokir's Whirlwind "feels short": its 3 s cast and 6 s spin match the DBC and the live log, and a scenario
      checks the full 6 s.
    - Frenzy 2106613 at 65 % attack speed on Normal and Heroic, with extra damage on Mythic and Ascended: the
      server DBC, the client DBC, the Exiles DB and the SUB dump all give 30 % haste and 30 % more damage taken,
      with no tier variant. In the live log of 2026-08-02 his median swing drops from 2.47 s to 1.80 s under
      Frenzy, about 1.4 times faster, not the 1.65 of 65 %. Kept at 30 % (user decision, 2026-11-04).
    - Jin'do's shades taking no area damage may come from one class's ability; the tester retests it. Round 11
      keeps their area immunity and lets a Necromancer's commanded minions reach the chosen shade (item 21).
16. Tester feedback of 2026-11-08:
    - Not changed, the live logs disagree: Thekal's Frenzy every 90 s, Mandokir charging only ranged players, a
      bleed from Ohgan, Arlokk's melee bleeding everyone, a 30 s Arlokk cycle, and Hakkar's click box (the client model, identical on live). Hakkar's Dungeon Spoils already drop
      (§6).
    - No source yet: the distance of Jin'do's totems. The raid revive checkpoints came in round 11 (§3, §7).
    - Gri'lek's melee: the live logs carry no armor, so the calibrated DamageModifier is a floor. The server's mean
      hit before armor with his avatar was 4,598; the live median hit is 17,520.
17. Tester feedback of 2026-11-12:
    - Estimated here: Spawn of Mar'li's Ascended 10,680 (Bronzebeard Ascended/Normal ratio), the frenzied bat's
      30 s interval and first spawn, the 0.32 Drain Life share, and Mar'li's 21 s hunt on Mythic and Ascended
      (1.8 s, the 4 s Poison Shock and about 15 s of melee). Mar'li's hunt is kept rather than replaced by a
      threat reset; Heroic has no Mar'li log and keeps the Normal timings.
    - Checked without a change: Jin'do's Brain Wash Totems (5 per wave, 5 hits each) and Healing Stream Totem
      (25 hits) in the Ascended log of 2026-08-02 match the script.
    - Estimated here: the festering spawn is Spawn of Mar'li 15041 (the Festering Spawn creature 80638 is in no
      server table), and Infest hatches its egg at once (on live about 15 s later).
    - Kept on a user decision: Mandokir's damage and Gri'lek's slam values (the DBC).
    - Not changed yet: Bat Rider 14914, School of Fish 80633, and Hakkar's damage (no source).
18. Tester feedback of 2026-11-13 (round 6):
    - Estimated here: the serpents' 8 yd/s and the evolved egg's 10 s hatch (live hatched a Juvenile 92018, which
      no server table has, about 10.2 s after Evolve).
    - Not changed, the live logs disagree or it is already decided: festering spiders on Mythic (Ascended only),
      Mandokir unmounted before the pull, the priests spawning at Hakkar, the other three aspects staying buffs, and
      Hakkar's Dungeon Spoils (§6).
    - Awaiting the tester: which Mandokir aura lasts 90 s after Ohgan dies (Frenzy 2106613 lasts until his death),
      and an in-game check of the Mythic Whirlwind damage (the reported 2,300 per tick matches the Normal value).
    - Observed, not changed: the evolved spawn still takes Full Grown 24088 at 24 s; Berserker Trauma and Mar'li's
      Poison Bolt Volley also rise over a live fight. Trauma 2118802 already has its SpellDifficulty row 72451
      (2118803-2118805), so Mythic ticks 1,000.
19. Tester feedback of 2026-11-14 (round 7):
    - Spider Egg health from the damage killed eggs took in live CoA logs, overkill removed: Normal 18,171 twice
      with 12 players (2026-08-02) and 39,065-39,325 in a 24-26 player raid (2026-08-24), 0.41 % of Mar'li's own
      health in both; Mythic 95,307 four times (2026-08-04). Estimated: Heroic 2,663 and Ascended 4,961 per player,
      halfway steps on the line through Normal and Mythic (no CoA log; the one Bronzebeard Ascended kill of
      2025-12-21, 41,437, sits below CoA Mythic, and Bronzebeard Normal eggs were 7,168-8,297 with 13 players), the
      egg's level 60 and faction 28, and the 30 s refill (the Hatch Eggs interval: no source shows how the arena
      fills again).
    - Observed, not changed: live Normal Mar'li took about 370,000 per player (4.44 million with 12 players,
      9.60 million in the larger raid); `coa_boss_flex` gives her 497,928 (built, not measured).
    - Observed, not changed: live casts Hatch Eggs once per pull in the logs; the script keeps every 30 s. A drain
      can overlap Blood Siphon.
    - Hakkar's drains follow his health instead of the 45 s/50 s timers first chosen: the live deaths came at
      different times (46-149 s) but always at the same damage, so time only matched the one Normal pull.
      `Unit::SpellHealingBonusTaken` multiplies its coefficient by the stack the same way; no report covers healing.
    - Jeklik's charge minimum rises from 8 to 9 yards on a decision. Both it and Sixfold Shot's 5-yard minimum
      count the hitboxes, and her bat form's is only 0.389 yards, so the circle under her looks wider than it is.
    - Not changed on a decision: Mandokir's Whirlwind (the tooltip names no initial hit) and the 10-minute
      enrage on every Mythic boss (Ascended Hakkar and Jin'do only).
    - Menacing Gaze 2118423's tooltip says "any active hostile action" and then defines active actions as all
      casts that require a power source and are on the global cooldown: the script punishes hostile casts that
      meet the definition, whatever they cost at the moment, and not heals or buffs (the tester, clarified).
      The damaging casts on Mandokir that went unpunished fit the old exclusion of casts whose paid cost was 0.
    - Mandokir's Whirlwind dealt no damage. 2118408's periodic effect (aura 23, every 1,000 ms) names 2118409
      as its trigger spell, yet the hit the live logs show once a second within 5 yards (about one melee hit,
      3,786 on the tank on Normal, about 9,563 on Mythic) never happened; why the stock trigger missed is
      unexplained, with its target selection from a self aura the likely cause. A spell script now prevents
      the default tick and has Mandokir cast 2118409 on himself, so every tick hits all within 5 yards.
    - The two videos of 2026-11-13 were recorded on the CoA PTR.
    - Jin'do's totems spread over the Bloodfire Pit instead of a 10 yd ring around him (the tester marked the
      whole open area on a screenshot). Estimated: the ten spots, which are trash pack spawns of the arena, and the
      20 yd spacing; the live video (Bronzebeard, 2025-11-13) does not show where the totems stand. A totem takes a
      free spot within its spell's 100 yd range of Jin'do and the Brain Wash Totem a player within that range of
      itself; away from the pit the totems keep the 10 yd ring.
20. Tester feedback of 2026-11-15 (round 8):
    - Estimated here: the bats and prowlers appear at Hakkar's position (the logs hold no positions), their
      first wave comes as the Aspect lands (live: bats 0.4-11 s and prowlers within 7 s after the avatar's
      death), and the waves keep their 45 s cadence through Blood Siphon.
    - The 100 egg creatures of round 7 stay (user decision, after asking whether only the eggs Mar'li spawns
      should be creatures): six live logs show egg creatures from instance load with GUID lows 0x257-0x2be
      beside Mar'li's own (104 distinct lows, all hatched, up to 78 in one pull), and refills with higher lows.
    - Not changed: Whirlwind's first tick (live lands about 0.95 s into the spin, as ours does); Blood Scythe
      2118632 staying through death (as on live, user decision); Hakkar's enrage (Normal 10 minutes, Ascended
      15 minutes, live 899 s; the 2023 DBM file is outdated); the Son of Hakkar's spot (no live
      position); an uncursed owner's guardians attacking a shade (matches live; the tester was asked whether the
      owner was cursed); Hethiss, Shadra and Shirvallah adds, Mandokir's live streak thresholds, the egg respawn
      time and the Hatch Eggs recast; Jeklik and Venoxis (the videos show no defect).
    - The Blood Orb 92008 is back as a prop (user: the orb over the pit at 1:04:48 of a Bronzebeard clear video;
      the round-8 tester calls it a flavour prop). The live client cache gives its name, rank, type, flags,
      modifiers and display 462101 (`SPELLSloodgolem_orb.m2`); the CoA log of 2026-08-24 names it only in
      the Jin'do fight, as a friendly NPC. Estimated: the spot over the centre of the old Sacrificed Troll ring,
      20 yards above the pit floor (z 97, from the video), level 63, faction 35 and its not-selectable flags.
    - Unexplained: why 2118408's stock trigger of 2118409 dealt no damage; target selection of the triggered
      spell from a self aura is the likely cause.
    - Jin'do's totems no longer stand on the ten fixed spots of round 7 (user: random, in the same area). Each
      takes a random point inside the area the outer six spots enclose (about 4,900 square yards), on the floor
      those spots stand on (76.6-81.2), out of the water, in Jin'do's sight and within the spell's 100 yd range,
      keeping the 20 yd spacing where the floor allows. Estimated: the area's edges and the floor band.
21. Tester feedback of 2026-11-20 (round 11):
    - Already works, no change: a pet or guardian sees and can attack a Shade of Jin'do while its own owner carries
      the Delusions vision 2118511, and loses sight once the vision ends, because a controlled unit detects with
      its owner's detection (`WorldObject::CanDetect`). A Warlock's Imp and a Mage's Mirror Images in one grouped
      instance prove it, each only for its own cursed owner; the CoA hounds and Necromancer minions are guardians
      with an owner too (summon properties 61 and 64). Observation, not changed: the Witch Hunter hound (50224)
      keeps an attack it already started on a shade after its owner's vision ends, because its AI never drops a
      victim it can no longer see. Uncertain expectation: the tester's report that the other pet classes
      (Farstrider Ranger, Wildwalker Primalist, Houndmaster Witch Hunter) could not help; the tester is asked which
      pet failed and whether its owner was cursed.
    - Necromancer minions dealt no damage to a shade (#11573): seeing it was not the problem. The shade's
      creature immunities -95 make it immune to area damage, so the area and cone command attacks of the Ghoul
      (801514), Skeletal Warriors (570042), Decaying Colossus (505229), Zombie Plague (504022) and Bonestorm
      (801411) never selected it. The shades stay immune to area damage (user decision, 2026-11-21); only the
      target of Command: Undead 504868 is added to its minions' area and cone command attacks, when it stands
      within the effect's radius, arc and line of sight. A second shade beside it takes no damage.
22. Tester feedback of 2026-12-01 (round 13):
    - Already works, no change: Arlokk's temple Zulian Panthers' Ravage 24333 stun diminishes (3, 1.5, 0.75 s,
      reset after 15 s) as on live, and her Zulian Prowlers have no stun; Soul Tap 24619 is a 10 s banish into the
      Blood Realm with no damage effect in any source and no damage in 66 live casts; Intoxicating Venom 24596 has no
      damage effect in any source either.
    - Kept on a decision: Jin'do's Delusions curse stays on a random player, tanks and healers included, as in the
      live logs. Replaced in round 15: the curse spares players in a healer specialization while
      another player can take it (#15066).
    - Decided with the arena circle: Mandokir's Berserker Charge and Threatening Gaze pick only players inside it,
      and his Sentence leap skips a player outside it, so his own 100 yard abilities cannot carry him out and reset
      the fight. If no eligible player is inside the circle, he uses Whirlwind in the charge's slot. He can still
      charge an eligible player inside the circle when another player is outside it.
    - Uncertain expectation, the tester is asked: Bloodvine 19726 drops at 15 % from the 19 pooled herbs per
      instance only while the herbalist carries Blood Scythe 19727, as in vanilla; no data removes the herbs. The
      Flask of Supreme Power 13512/17628 keeps through death (AttributesEx3 0x100000 in every source, no override,
      no removal in about 330 live holder deaths); the tester is asked about elixirs and the flask's remaining time.
      Thekal has no Whirlwind: his tiger-phase area spells are Speed Slash 2118233 (5 yards) and War Stomp 2118228
      (50 yards), with the live radii; the tester is asked which spell. Gri'lek's release point follows the round-11
      nearest dead boss rule: with Gri'lek alive, Mar'li's spot is the nearest; the tester is asked whether Gri'lek
      was already dead.
    - The shades' Seeking Shadow Bolt 2118551 has no visual in any source, live 2118553 included; only the bar's
      missile shows, and only to cursed players, who now are its target. The tester is asked to look again.
23. Tester feedback of 2026-12-04 (round 14):
    - A Witch Hunter's Shadowhound 50124, a Wildwalker Primalist's spirit beast 1188 and a Warlock's Imp 416 see a
      Shade of Jin'do while their owner carries the Delusions vision 2118511, may attack it and a Sacrificed Troll
      14826, and wound the shade. The vision's damage bonus against undead sat on the owner only, so the companions
      hit for plain damage; it now applies to the owner's pets and guardians as well.
    - The per-boss `.gps` screenshots are checkpoints, not leash marks (user, 2026-12-04); only Hakkar's two
      screenshots set a boundary. Jeklik has two: the first (-12239.66, -1680.64, Z 129.78) lies about 300 yards south
      of her cave home, beside Mar'li's, and the one labelled "Jeklik Checkpoint if you wipe" is on the Altar of
      Hir'eek path (-12092.36, -1477.7301, Z 123.008354); the latter is used.
    - Mar'li's and Gri'lek's first screenshots were blurred, and their orientations were misread (1.57146 and
      2.3741); the tester's sharper screenshots give 1.0714598 and 2.774149, and Gri'lek's Z 56.711193.
    - World boss maps 885-888 and 891 have no creature spawns, so their raid rules do nothing until content exists.
24. Tester feedback of 2026-12-06 (round 15):
    - Gri'lek's Relentless Pursuit gave the hunted player 1,000,000 bonus threat, which a tank could out-threat
      (#15067). The hunted player is now his fixate target (`ThreatManager::FixateTarget`), lifted when the next
      pursuit starts or the fight ends.
    - Jin'do's Last Checkpoint stood 0.68 yards under the floor of the map 309 vmaps and maps (`point_ground_gap`),
      and players revived there fell through the map (#15064, #15070). It moves to the measured floor at
      Z 78.167824; the other seven checkpoints measured within 0.03 yards of their floor and are unchanged.
    - Decided by the user against the live logs: Delusions of Jin'do skips players in a healer specialization
      (`BossControlRoles::HealerSpecializations`) while another player within 100 yards is free of the vision, since
      healers cannot kill the shades (#15066); with only healers left, it curses one of them.
25. Tester feedback of 2026-12-09 (round 16):
    - Venoxis had no checkpoint, so a wipe on him left Jeklik's active, or none, and Last Checkpoint stayed greyed
      out. The tester's screenshot stood 0.61 yards above the floor; the checkpoint uses the measured floor.
    - A wipe on Venoxis with his cobras alive, in troll or snake form, ends the encounter and brings him back home
      with four cobras in the scenarios. What kept the tester's fight going (a player or pet still alive, or out of
      reach) is not known; the tester is to be asked.
    - Ravage allows actions while it channels, so a taunt made Arlokk follow the taunter while Ravage kept hitting
      its target. A new victim during the channel is now only attacked, and chased after it.
    - Not changed: the boss respawn time after a leash or wipe (the tester is to be asked which boss and how long),
      and the off-center battle resurrection text, which the client draws (a CoA64 client change).
26. Tester feedback of 2026-12-19 (round 17):
    - The Cache of the Blood God (1400023, 1400039, 2400039, 2500039) went into the Dungeon Spoils specialization
      pick with PR #16295, which keeps only gear in the opener's best armor class and profile. It rolls Hakkar's
      14 items with equal chance again; Dungeon Spoils and Treasures of Azeroth keep the pick.
    - Mark of Arlokk took a random player below the top of her threat list, so the tank never carried it. The
      tooltip names no exception; the pick covers the whole list.
    - Threatening Gaze punished a hostile cast at any target, so a cast at Ohgan brought Decapitate. Both
      Decapitates in the live log of 2026-08-02 follow casts at Mandokir; a cast at another enemy no longer counts.
    - Speed Slash could pick the same player twice in a row, which in a small group looked like Thekal chasing the
      second player. A dash now skips the last dash's player while another non-tank player is there.
    - A wipe despawns Mar'li for 5 s, so her reset never reached living eggs, and an egg whose Hatching ended in
      that gap stayed open to players. Her evade now seals every living egg.
    - Already works, kept as scenarios: Normal Venoxis casts Holy Wrath 2118020 on his tank (live log of
      2026-08-02: every 15 s from 18 s while a troll); Ascended Poison Bolt Volley's poison 2118113 ticks for its
      tooltip 1500 every 3 s; Ascended Seeking Shadow Bolts hit with 2118554 (1326-1576) every 4 s on every
      player from each shade, as the Ascended log of 2026-08-02 does (median gap 4.09 s, median 759 taken after
      resists and absorbs, about 190 per second from one shade). A game master is not a target.
    - Not changed, against the live logs: Crazed Bat Riders 14914 begin Volatile Concoction 2106175 0-2 s after
      their bat dives and they can be hit, having taken 0-8,383 damage of the 17,522-841,467 taken by their death
      (one rider 62,237 of 152,098; logs of 2026-08-01 and 2026-08-04), not at low health. Mar'li runs at stock's
      speed_run 2.14286 like every Zul'Gurub boss, and the fight has no anti-kite rule; the tester is asked what
      they compare it with. Zul'Gurub has no flex loot table (only Molten Core); the tiers' Hakkar drops the Heart
      at 100 %, and the per-size boss loot awaits a decision.
