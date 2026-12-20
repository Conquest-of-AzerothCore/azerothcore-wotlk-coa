-- Sepulcher, from World Edit: a Silverpine Deathguard (17869) walks a 28-point, 293 yd loop through the Sepulcher
UPDATE `creature` SET `position_x` = 482.527, `position_y` = 1549.934, `position_z` = 128.069, `orientation` = 1.5671, `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 17869 AND `id` = 7489;
DELETE FROM `creature_addon` WHERE `guid` = 17869;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(17869, 178690, 0, 0, 1, 0, 0, '');

DELETE FROM `waypoint_data` WHERE `id` = 178690;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(178690, 1, 482.527, 1549.934, 128.069, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 2, 482.347, 1581.412, 126.290, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 3, 483.392, 1612.047, 126.613, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 4, 485.061, 1615.704, 126.975, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 5, 488.197, 1616.928, 126.915, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 6, 502.392, 1617.631, 126.219, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 7, 517.593, 1617.174, 126.171, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 8, 520.344, 1610.408, 126.140, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 9, 520.766, 1591.182, 127.261, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 10, 522.448, 1588.948, 127.424, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 11, 526.477, 1585.074, 127.640, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 12, 530.808, 1582.569, 127.750, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 13, 537.264, 1583.977, 127.761, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 14, 543.836, 1584.667, 127.906, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 15, 558.076, 1588.329, 130.742, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 16, 563.307, 1588.248, 130.968, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 17, 568.135, 1583.188, 131.322, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 18, 567.875, 1574.919, 131.792, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 19, 567.529, 1564.425, 132.266, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 20, 566.673, 1553.974, 132.458, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 21, 564.232, 1546.768, 132.920, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 22, 559.751, 1545.639, 133.283, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 23, 550.486, 1544.655, 133.562, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 24, 539.987, 1544.710, 133.021, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 25, 511.769, 1544.209, 129.959, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 26, 501.176, 1543.950, 128.756, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 27, 491.769, 1543.401, 127.701, NULL, 0, 0, 0, 0, 0, 100, 0),
(178690, 28, 488.798, 1545.620, 127.703, NULL, 0, 0, 0, 0, 0, 100, 0);

-- The Sepulcher's traveling riding NPCs: Sheri Foss <Traveling Mount Merchant> (449162), Jason Jet <Traveling Riding
-- Trainer> (449163) and a Brown Skeletal Horse (11155) by the covered wagon and purple tent on the arrival road
-- (Noobhealer stream y68IE5e6hPk 3:10-3:14, uploaded 2026-07-03). Names, subnames, type flags and health modifiers
-- come from the realm creature cache; levels and the Orgrimmar faction from the tooltips; Sheri's greeting and her
-- "I would like to buy from you." option from the gossip window at 3:14 (realm npc cache text 55). Flags follow the
-- other traveling pairs (Garion and Pol Hunter, Sylindra Starweave and Maelira Rider, Haldi Jer). Realm displays
-- 449162/449163 are not in the client, so both wear presets rebuilt from the footage on the plain undead bodies.
-- Sheri's vendor list is not recorded: by inference from Haldi Jer's racial rams, she sells the Forsaken skeletal
-- horses that Zachariah Post (4731) sells. Jason Jet trains from Velma Warnam's skeletal horse riding list
-- (trainer 41, menu 4015) and gives the Horde Novice Rider quests, like Sylindra and Garion for the Alliance.
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`,
    `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`,
    `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`,
    `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`,
    `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`,
    `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`,
    `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`,
    `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`)
VALUES
(449162, 0, 0, 0, 0, 0, 'Sheri Foss', 'Traveling Mount Merchant', NULL, 55, 45, 45, 0, 29, 129, 1,
    1.14286, 1, 1, 18, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1,
    1.58, 1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(449163, 0, 0, 0, 0, 0, 'Jason Jet', 'Traveling Riding Trainer', NULL, 4015, 50, 50, 0, 29, 83, 1,
    1.14286, 1, 1, 18, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1,
    1.66, 1, 1, 1, 0, 0, 1, 0, 2, '', 0)
ON DUPLICATE KEY UPDATE `difficulty_entry_1` = VALUES(`difficulty_entry_1`),
    `difficulty_entry_2` = VALUES(`difficulty_entry_2`), `difficulty_entry_3` = VALUES(`difficulty_entry_3`),
    `KillCredit1` = VALUES(`KillCredit1`), `KillCredit2` = VALUES(`KillCredit2`), `name` = VALUES(`name`),
    `subname` = VALUES(`subname`), `IconName` = VALUES(`IconName`), `gossip_menu_id` = VALUES(`gossip_menu_id`),
    `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `exp` = VALUES(`exp`),
    `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `speed_walk` = VALUES(`speed_walk`),
    `speed_run` = VALUES(`speed_run`), `speed_swim` = VALUES(`speed_swim`), `speed_flight` = VALUES(`speed_flight`),
    `detection_range` = VALUES(`detection_range`), `rank` = VALUES(`rank`), `dmgschool` = VALUES(`dmgschool`),
    `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`),
    `RangeAttackTime` = VALUES(`RangeAttackTime`), `BaseVariance` = VALUES(`BaseVariance`),
    `RangeVariance` = VALUES(`RangeVariance`), `unit_class` = VALUES(`unit_class`),
    `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`),
    `dynamicflags` = VALUES(`dynamicflags`), `family` = VALUES(`family`), `type` = VALUES(`type`),
    `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `pickpocketloot` = VALUES(`pickpocketloot`),
    `skinloot` = VALUES(`skinloot`), `PetSpellDataId` = VALUES(`PetSpellDataId`), `VehicleId` = VALUES(`VehicleId`),
    `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`), `AIName` = VALUES(`AIName`),
    `MovementType` = VALUES(`MovementType`), `HoverHeight` = VALUES(`HoverHeight`),
    `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`),
    `ArmorModifier` = VALUES(`ArmorModifier`), `ExperienceModifier` = VALUES(`ExperienceModifier`),
    `RacialLeader` = VALUES(`RacialLeader`), `movementId` = VALUES(`movementId`),
    `RegenHealth` = VALUES(`RegenHealth`), `CreatureImmunitiesId` = VALUES(`CreatureImmunitiesId`),
    `flags_extra` = VALUES(`flags_extra`), `ScriptName` = VALUES(`ScriptName`),
    `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (449162, 449163);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(449162, 0, 58, 1, 1, 0),
(449163, 0, 57, 1, 1, 0);

-- Sheri: undead woman, teal shoulder-length hair, Darkmoon Robe (Robe_A_03Purple: mauve top, purple skirt, orange
-- hem). Jason: undead man, bare-chested, short spiky blond hair, Leather_Horde_A_01 pieces (dark red fur-cuffed
-- pants, brown gloves and belt), barefoot. Face, skin and Jason's hair style are the closest reads of a small figure.
DELETE FROM `creature_display_preset` WHERE `entry` IN (449162, 449163);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`,
    `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`,
    `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(449162, 58, 5, 1, 1, 4, 4, 2, 5, 0, 0, 0, 0, 0, 44535, 0, 0, 0, 0, 0, 0, 0),
(449163, 57, 5, 0, 1, 0, 0, 12, 3, 0, 0, 0, 0, 0, 0, 5105, 7926, 0, 0, 11161, 0, 0);

DELETE FROM `npc_text` WHERE `ID` = 55;
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`, `em0_0`,
    `text1_0`, `text1_1`, `BroadcastTextID1`, `lang1`, `Probability1`, `em1_0`, `text2_0`, `text2_1`,
    `BroadcastTextID2`, `lang2`, `Probability2`, `em2_0`, `text3_0`, `text3_1`, `BroadcastTextID3`, `lang3`,
    `Probability3`, `em3_0`, `VerifiedBuild`) VALUES
(55, 'Greetings $N! I have traveled from Undercity to offer my collection of mounts to aspiring Heroes such as yourself. I believe I have some mounts that will suit you well.', 'Greetings $N! I have traveled from Undercity to offer my collection of mounts to aspiring Heroes such as yourself. I believe I have some mounts that will suit you well.', 0, 0, 1, 0, '', '', 0, 0, 0, 0, '', '', 0, 0, 0, 0, '', '', 0, 0, 0, 0, 0);

DELETE FROM `gossip_menu` WHERE `MenuID` = 55;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(55, 55);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 55;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`,
    `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`,
    `BoxBroadcastTextID`) VALUES
(55, 0, 1, 'I would like to buy from you.', 0, 3, 128, 0, 0, 0, 0, '', 0);

DELETE FROM `npc_vendor` WHERE `entry` = 449162;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(449162, 0, 13331, 0, 0, 0, 0),
(449162, 0, 13332, 0, 0, 0, 0),
(449162, 0, 13333, 0, 0, 0, 0),
(449162, 0, 13334, 0, 0, 0, 0),
(449162, 0, 18791, 0, 0, 0, 0),
(449162, 0, 46308, 0, 0, 0, 0),
(449162, 0, 47101, 0, 0, 0, 0);

DELETE FROM `creature_default_trainer` WHERE `CreatureId` = 449163;
INSERT INTO `creature_default_trainer` (`CreatureId`, `TrainerId`) VALUES
(449163, 41);

DELETE FROM `creature_queststarter` WHERE `id` = 449163
    AND `quest` IN (4420431, 4420434, 4420435, 4420437, 4420438);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(449163, 4420431),
(449163, 4420434),
(449163, 4420435),
(449163, 4420437),
(449163, 4420438);
DELETE FROM `creature_questender` WHERE `id` = 449163
    AND `quest` IN (4420431, 4420434, 4420435, 4420437, 4420438);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(449163, 4420431),
(449163, 4420434),
(449163, 4420435),
(449163, 4420437),
(449163, 4420438);

-- Footage layout: Jason in front of the wagon beside its barrels, the horse under the tent's east edge with the
-- crates behind it, Sheri in front of the horse; the player arrives from the cemetery gate to the north.
DELETE FROM `creature` WHERE `guid` BETWEEN 12142610 AND 12142612;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`,
    `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`,
    `CreateObject`, `Comment`) VALUES
(12142610, 449163, 0, 0, 0, 1, 1, 0, 486.6, 1508.1, 130.067, 6.1, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0,
    'Jason Jet, traveling riding trainer, by the covered wagon on the Sepulcher arrival road'),
(12142611, 449162, 0, 0, 0, 1, 1, 0, 484.8, 1511.6, 130.088, 0.6, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0,
    'Sheri Foss, traveling mount merchant, under the purple tent beside Jason Jet'),
(12142612, 11155, 0, 0, 0, 1, 1, 0, 483.4, 1511.0, 130.132, 4.71, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0,
    'Brown Skeletal Horse on show beside Sheri Foss');

DELETE FROM `game_event_creature` WHERE `guid` BETWEEN 12142610 AND 12142612;

DELETE FROM `ascension_npc_overhead_icons` WHERE `creature_entry` = 449162;
INSERT INTO `ascension_npc_overhead_icons` (`creature_entry`, `spell_id`, `enabled`) VALUES
(449162, 982754, 1);

-- The Shining Strand (Silverpine), from World Edit: the Troubled Fisherman, the Old Crossbow and a Mageroyal node moved
-- in around his shack
UPDATE `creature` SET `position_x` = 1180.631, `position_y` = 1040.911, `position_z` = 34.307, `orientation` = 2.7837 WHERE `guid` = 12105140 AND `id` = 764544;
UPDATE `gameobject` SET `position_x` = 1180.499, `position_y` = 1032.257, `position_z` = 34.312, `orientation` = 2.0769, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.861619, `rotation3` = -0.507556 WHERE `guid` = 201876 AND `id` = 1620;
UPDATE `gameobject` SET `position_x` = 1183.939, `position_y` = 1041.824, `position_z` = 35.091, `orientation` = 3.0271, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.998362, `rotation3` = -0.057215 WHERE `guid` = 6940542 AND `id` = 518318;

-- Sepulcher arrival road, from World Edit: two Silverpine Deathguards moved
UPDATE `creature` SET `position_x` = 501.141, `position_y` = 1500.579, `position_z` = 125.288, `orientation` = 5.4745 WHERE `guid` = 17674 AND `id` = 7489;
UPDATE `creature` SET `position_x` = 511.842, `position_y` = 1505.706, `position_z` = 123.887, `orientation` = 4.9326 WHERE `guid` = 17643 AND `id` = 7489;

-- Silverpine, from World Edit: one Moonrage Whitescalp (19165) removed from the road south of the Sepulcher
DELETE FROM `creature_addon` WHERE `guid` = 19165;
DELETE FROM `creature` WHERE `guid` = 19165 AND `id` = 1769;

-- Conquest of Azeroth Silverpine caravans: two more Tirisfal Caravan Carts (50473) on the main Silverpine
-- road, on the routes the contributor set (2026-11-28). Generated by
-- .agents/plans/coa-world/tools/gen_caravans_silverpine.py from
-- .agents/plans/coa-world/research/caravans/route-silverpine.md.
--
-- EVIDENCE
--   Noobhealer stream y68IE5e6hPk (2026-07-03), 1:38-2:20: on the main Silverpine road two Tirisfal
--   Caravan Carts (tooltip ID 50473, Undercity) pass each other going opposite ways near Valgan's Field
--   (1:44); the southbound one is followed over the wooden chasm bridge and along the fenced cobbled lane
--   to the red tent at the Sepulcher entrance (2:12-2:18). The tooltip shows level 32; the template keeps
--   migration 50's level 1.
--
-- THE ROUTES (contributor spec, map 0)
--   A 9006300: from the Sepulcher gates (588.804, 1401.026, 92.848), where the Sepulcher meets the road,
--     along the main road north out of Silverpine into Tirisfal Glades to the Ruins of Lordaeron, once
--     around the road triangle in front of the Ruins, then back the same way to the Sepulcher gates.
--   B 9006301: from the turnoff in front of Ivar's Patch (1279.437, 1077.825, 54.055) south along the
--     main Silverpine road, past the Sepulcher, to the Shadowfang Keep turnoff (-363.642, 1193.589,
--     65.269), then back.
--
-- WHAT RIDES AND HOW
--   Both spawns are migration 50's Tirisfal Caravan Cart 50473 (vehicle 1529, npc_coa_caravan_cart,
--   spell-click 46598 refused in combat) with its template crew: 314864 Undead Caravan Master and the
--   skeletal warhorses 314865/314866. This file adds only the spawns and their paths. Carts run at
--   14 yd/s (RUN) with smoothTransition 1, one spline per leg between stops.
--   A: points 1-198 the road out, 199-217 the triangle (north-east branch, the wide road south toward the
--   Ruins, the west branch), 218 back on the fork, 219-414 the road back. It waits 45 s at the Sepulcher
--   gates (point 1, half turn) and 45 s on the wide road in front of the Ruins (point 208, facing the
--   Ruins, no turn).
--   B: points 1-182 out, 183-362 back; it waits 63.192 s at the Ivar turnoff and 63.193 s at the
--   Shadowfang Keep turnoff, turning back at each.
--
-- PASSING
--   A and B share the main road from the Sepulcher junction to the Ivar Patch turnoff (A points 13-87).
--   B's stops are lengthened from 45 s so that both round trips last 384.987 s (server spline
--   durations), and both carts start when the world loads their grids, so they meet at the same two
--   places every cycle: A northbound passes B southbound at A point 57 (1040, 1264) and A southbound
--   passes B northbound at A point 44 (933, 1334), by Valgan's Field as in the footage. Along A points
--   41-79 (tapering over 39-40 and 80-81) the two lines run as passing lanes 3.0 yd either side of the
--   road centre (A east, B west), so the rigs clear each other by 0.75 yd; the schedule tolerates a drift
--   of B by -6..+4 s. Elsewhere both keep to the road centre, including the 10-yd chasm bridge.
--
-- WHERE EACH VALUE COMES FROM
--   routes and their ends  contributor (DESIGN). Points  midpoints of the road-core texture band
--     (SILVERPINEROAD, TIRISFALLSTONEROAD; client ADTs) every 5 yd, smoothed and resampled to 10 yd, with
--     hand fixes at the Sepulcher junction, the chasm bridge deck and the street lamp on the Ruins fork;
--     every z the server floor (DERIVED, surface.py). Notes per point: gen_caravans_silverpine.py.
--   speed and the 45-s stops  migration 50. B's 63.2-s stops and the lanes  DERIVED (equal round trips,
--     as migration 51's caravan C; research/caravans/car4-silverpine/timing4.py).
--   half-turn facings  1.7 degrees past the reverse heading, so the turn is clockwise (at the Sepulcher
--     gates the other way would sweep the rig within 0.83 yd of Silverpine Deathguard 17868).
--
-- Id block: creature guid 9006300-9006399 (9006300-9006301 used), waypoint path 900630000-900639999
--   (guid x 100), outside migration 50's delete ranges (9006000-9006199, 900600000-900619999) and
--   migration 51's guids. No template or stock row is changed.

-- ---------------------------------------------------------------------------
-- 1. Spawns: cart 50473 on its first stop, facing the way it leaves; path guid x 100
-- ---------------------------------------------------------------------------
-- 9006300 A: point 1 Sepulcher gates (588.804, 1401.026) waits 45 s facing 5.164, point 208 Ruins of Lordaeron
--   (1956.0, 235.0) waits 45 s facing 3.142; 217 road points, 414 path points, 4118 yd round trip, path 900630000.
-- 9006301 B: point 1 Ivar's Patch turnoff (1279.437, 1077.825) waits 63.192 s facing 2.18, point 182 Shadowfang Keep
--   turnoff (-363.642, 1193.589) waits 63.193 s facing 0.02; 182 road points, 362 path points, 3612 yd round trip,
--   path 900630100.
DELETE FROM `creature` WHERE `guid` IN (9006300, 9006301);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`)
VALUES
(9006300, 50473, 0, 0, 0, 1, 1, 0, 588.804, 1401.026, 92.849, 5.164, 60, 0, 0, 1, 0, 2, 0, 0, 0, '', NULL, 0, 'Silverpine caravan A, Sepulcher gates stop'),
(9006301, 50473, 0, 0, 0, 1, 1, 0, 1279.437, 1077.825, 54.055, 2.18, 60, 0, 0, 1, 0, 2, 0, 0, 0, '', NULL, 0, 'Silverpine caravan B, Ivar''s Patch turnoff stop');

DELETE FROM `creature_addon` WHERE `guid` IN (9006300, 9006301);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`)
VALUES
(9006300, 900630000, 0, 0, 0, 0, 3, NULL),
(9006301, 900630100, 0, 0, 0, 0, 3, NULL);

-- ---------------------------------------------------------------------------
-- 2. Road paths; each stop waits facing the way the cart leaves
-- ---------------------------------------------------------------------------
DELETE FROM `waypoint_data` WHERE `id` IN (900630000, 900630100);
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`)
VALUES
(900630000, 1, 588.804, 1401.026, 92.849, 5.164, 14, 45000, 1, 1, 0, 100, 0),
(900630000, 2, 592.9, 1391.9, 90.71, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 3, 597, 1382.8, 89.262, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 4, 601.7, 1374, 87.905, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 5, 605.8, 1364.9, 86.861, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 6, 609.8, 1355.7, 86.248, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 7, 614.2, 1346.8, 85.786, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 8, 618.8, 1337.9, 85.39, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 9, 623.5, 1329.1, 84.624, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 10, 628.8, 1320.6, 83.957, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 11, 635, 1310, 84.279, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 12, 642.5, 1303, 85.217, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 13, 651.5, 1302.5, 84.312, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 14, 662.1, 1308.1, 83.013, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 15, 670.3, 1313.8, 81.984, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 16, 678.8, 1319.2, 81.024, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 17, 686.5, 1325.5, 79.936, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 18, 694.7, 1331.1, 78.829, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 19, 702.9, 1336.9, 77.829, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 20, 710.6, 1343.2, 76.728, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 21, 718.4, 1349.6, 75.957, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 22, 726.9, 1354.6, 75.353, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 23, 736.3, 1357.8, 74.681, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 24, 745.5, 1361.7, 73.73, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 25, 755.1, 1364.4, 72.507, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 26, 765, 1363.7, 71.201, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 27, 774.8, 1362.1, 69.696, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 28, 784.8, 1361.3, 67.738, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 29, 794.8, 1361.9, 65.392, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 30, 805, 1360.8, 63.168, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 31, 815, 1360.5, 61.007, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 32, 825, 1360.5, 59.055, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 33, 834.5, 1360.5, 57.207, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 34, 844, 1360.5, 55.36, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 35, 853.5, 1360.5, 53.513, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 36, 863, 1360.5, 52.079, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 37, 872.8, 1359.3, 51.04, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 38, 882.5, 1356.7, 49.674, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 39, 892.1, 1354.3, 47.938, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 40, 901.9, 1351.6, 46.436, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 41, 911, 1348.5, 45.485, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 42, 919.5, 1344.7, 45.385, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 43, 927.4, 1339.3, 45.244, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 44, 934.8, 1332.7, 45.112, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 45, 943.3, 1326.7, 45.424, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 46, 952.2, 1322, 45.751, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 47, 960.8, 1316.9, 46.034, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 48, 969.3, 1311.8, 46.106, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 49, 978, 1306.8, 45.958, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 50, 986.8, 1301.6, 45.958, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 51, 996, 1298, 45.686, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 52, 1003.6, 1292.4, 45.485, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 53, 1011.2, 1286.1, 45.562, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 54, 1019.2, 1279.9, 45.991, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 55, 1027.2, 1273.9, 45.923, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 56, 1035, 1267.9, 46.157, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 57, 1042.7, 1261.5, 45.95, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 58, 1050.1, 1255, 45.834, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 59, 1057.3, 1248.3, 45.88, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 60, 1064.1, 1241, 45.576, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 61, 1071.1, 1233.8, 45.579, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 62, 1078.4, 1226.7, 45.73, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 63, 1086.5, 1220.4, 45.678, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 64, 1095, 1214.9, 46.039, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 65, 1103.2, 1209.4, 46.387, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 66, 1111.3, 1203.4, 46.634, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 67, 1119.8, 1197.8, 46.9, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 68, 1128.6, 1193, 47.423, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 69, 1136.8, 1187.8, 47.889, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 70, 1144.9, 1182, 48.326, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 71, 1153, 1176.3, 48.369, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 72, 1160.9, 1170.2, 48.087, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 73, 1169.3, 1164.4, 47.629, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 74, 1178, 1159.1, 46.871, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 75, 1186.5, 1154.3, 46.714, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 76, 1194.6, 1148.7, 46.891, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 77, 1202.5, 1142.6, 47.05, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 78, 1210.5, 1136.6, 47.431, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 79, 1218.6, 1130.8, 47.664, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 80, 1227.4, 1125.9, 48.542, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 81, 1236.2, 1120.9, 49.716, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 82, 1244.2, 1115, 50.708, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 83, 1251.6, 1108.3, 51.574, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 84, 1259, 1101.6, 52.295, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 85, 1266.4, 1094.9, 53.159, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 86, 1273.1, 1087.5, 53.745, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 87, 1279.6, 1079.8, 53.94, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 88, 1286.3, 1072.5, 54.241, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 89, 1293, 1065.1, 54.178, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 90, 1299.6, 1057.5, 54.305, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 91, 1305.7, 1049.6, 54.59, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 92, 1310.8, 1041.1, 54.357, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 93, 1315.1, 1032, 54.48, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 94, 1319.6, 1023.1, 54.649, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 95, 1323.5, 1013.9, 54.566, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 96, 1326.9, 1004.5, 54.546, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 97, 1329.8, 995, 54.631, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 98, 1332.6, 985.4, 54.666, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 99, 1335.3, 975.7, 54.704, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 100, 1337.5, 966, 54.744, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 101, 1339.6, 956.2, 54.435, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 102, 1341.5, 946.4, 54.281, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 103, 1343, 936.5, 54.098, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 104, 1345.3, 926.8, 53.867, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 105, 1347.3, 917, 53.644, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 106, 1349.6, 907.3, 53.391, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 107, 1353.6, 898.2, 53.15, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 108, 1357.5, 889, 52.803, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 109, 1360.2, 879.4, 52.54, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 110, 1361.4, 869.5, 51.898, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 111, 1363.1, 859.7, 51.502, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 112, 1367.8, 850.8, 51.254, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 113, 1372.4, 842, 50.431, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 114, 1376.4, 832.8, 50.065, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 115, 1380.6, 823.7, 49.698, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 116, 1384.2, 814.4, 49.455, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 117, 1387.7, 805.1, 48.867, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 118, 1392.2, 796.2, 48.431, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 119, 1396.4, 787.1, 48.029, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 120, 1400.2, 777.8, 47.612, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 121, 1404.2, 768.7, 47.209, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 122, 1408.4, 759.6, 46.781, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 123, 1412.8, 750.7, 46.401, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 124, 1417.3, 741.8, 45.929, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 125, 1421.4, 732.6, 45.685, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 126, 1424.9, 723.3, 45.136, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 127, 1428.6, 714, 44.724, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 128, 1434.7, 706.1, 44.587, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 129, 1439.5, 697.4, 44.848, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 130, 1443.9, 688.4, 45.4, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 131, 1449.6, 680.2, 45.78, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 132, 1455.6, 672.2, 46.087, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 133, 1461.6, 664.3, 46.392, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 134, 1468.1, 656.6, 46.541, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 135, 1474.9, 649.3, 46.653, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 136, 1481.7, 642, 46.79, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 137, 1488.7, 634.9, 46.675, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 138, 1496.2, 628.3, 46.977, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 139, 1503.6, 621.5, 47.143, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 140, 1510.9, 614.8, 47.355, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 141, 1518.7, 608.5, 47.494, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 142, 1526.5, 602.3, 46.779, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 143, 1534.9, 596.8, 45.639, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 144, 1543.5, 591.7, 44.47, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 145, 1552.4, 587.2, 43.336, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 146, 1561.5, 583.1, 42.38, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 147, 1570.6, 579, 41.418, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 148, 1579.7, 574.8, 40.192, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 149, 1589, 571.1, 38.983, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 150, 1598.4, 567.7, 37.643, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 151, 1607.8, 564.4, 36.103, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 152, 1617.3, 561.3, 34.691, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 153, 1626.9, 558.6, 33.939, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 154, 1636.7, 556.4, 33.613, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 155, 1646.4, 554, 33.438, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 156, 1656.1, 551.6, 33.396, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 157, 1665.9, 549.7, 33.396, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 158, 1675.7, 548, 33.441, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 159, 1685.6, 546.2, 33.414, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 160, 1695.4, 544.5, 33.396, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 161, 1705.3, 542.8, 33.538, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 162, 1715, 540.4, 33.606, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 163, 1724.5, 537.4, 33.462, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 164, 1734.1, 534.7, 33.397, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 165, 1743.9, 532.9, 33.396, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 166, 1753.7, 531, 33.396, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 167, 1763.3, 528.2, 33.396, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 168, 1773, 525.5, 33.396, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 169, 1782.6, 523.1, 33.408, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 170, 1792.3, 520.3, 33.396, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 171, 1801.8, 517.4, 33.43, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 172, 1811.3, 514.2, 33.459, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 173, 1820.7, 511, 33.615, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 174, 1830.1, 507.4, 33.932, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 175, 1839.1, 503.2, 34.314, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 176, 1847.7, 498.1, 34.618, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 177, 1855.7, 492.1, 34.746, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 178, 1863.1, 485.4, 34.705, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 179, 1869.6, 477.8, 34.387, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 180, 1875.1, 469.4, 34.194, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 181, 1879.7, 460.6, 34.102, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 182, 1883.8, 451.5, 33.994, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 183, 1887.6, 442.2, 33.871, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 184, 1890.9, 432.8, 33.903, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 185, 1893.6, 423.2, 34.254, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 186, 1895.9, 413.4, 34.215, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 187, 1898.3, 403.7, 34.347, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 188, 1900.8, 394.1, 34.273, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 189, 1903.9, 384.6, 34.313, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 190, 1907.6, 375.3, 34.069, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 191, 1911.7, 366.2, 33.984, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 192, 1916.1, 357.2, 34.038, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 193, 1920.7, 348.3, 34.202, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 194, 1925.3, 339.5, 34.711, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 195, 1930, 330.7, 35.483, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 196, 1934.9, 321.9, 36.265, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 197, 1939.7, 313.2, 36.963, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 198, 1946, 306, 37.899, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 199, 1948.5, 294, 38.769, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 200, 1952.5, 284, 38.607, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 201, 1956.5, 277.5, 38.363, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 202, 1961, 271, 38.393, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 203, 1965.5, 264, 38.013, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 204, 1970, 257, 37.736, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 205, 1974, 249.5, 37.469, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 206, 1972, 240.5, 37.836, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 207, 1965, 235.5, 39.245, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 208, 1956, 235, 41.367, 3.142, 14, 45000, 1, 1, 0, 100, 0),
(900630000, 209, 1947, 235, 43.505, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 210, 1938.5, 236.5, 45.535, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 211, 1934, 243.5, 46.606, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 212, 1935.5, 252.5, 45.977, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 213, 1939, 261, 44.737, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 214, 1942.5, 267.5, 43.247, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 215, 1946, 276, 40.791, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 216, 1948, 285, 39.061, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 217, 1947.5, 295.5, 38.694, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 218, 1946, 306, 37.899, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 219, 1939.7, 313.2, 36.963, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 220, 1934.9, 321.9, 36.265, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 221, 1930, 330.7, 35.483, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 222, 1925.3, 339.5, 34.711, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 223, 1920.7, 348.3, 34.202, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 224, 1916.1, 357.2, 34.038, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 225, 1911.7, 366.2, 33.984, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 226, 1907.6, 375.3, 34.069, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 227, 1903.9, 384.6, 34.313, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 228, 1900.8, 394.1, 34.273, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 229, 1898.3, 403.7, 34.347, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 230, 1895.9, 413.4, 34.215, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 231, 1893.6, 423.2, 34.254, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 232, 1890.9, 432.8, 33.903, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 233, 1887.6, 442.2, 33.871, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 234, 1883.8, 451.5, 33.994, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 235, 1879.7, 460.6, 34.102, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 236, 1875.1, 469.4, 34.194, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 237, 1869.6, 477.8, 34.387, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 238, 1863.1, 485.4, 34.705, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 239, 1855.7, 492.1, 34.746, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 240, 1847.7, 498.1, 34.618, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 241, 1839.1, 503.2, 34.314, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 242, 1830.1, 507.4, 33.932, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 243, 1820.7, 511, 33.615, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 244, 1811.3, 514.2, 33.459, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 245, 1801.8, 517.4, 33.43, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 246, 1792.3, 520.3, 33.396, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 247, 1782.6, 523.1, 33.408, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 248, 1773, 525.5, 33.396, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 249, 1763.3, 528.2, 33.396, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 250, 1753.7, 531, 33.396, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 251, 1743.9, 532.9, 33.396, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 252, 1734.1, 534.7, 33.397, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 253, 1724.5, 537.4, 33.462, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 254, 1715, 540.4, 33.606, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 255, 1705.3, 542.8, 33.538, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 256, 1695.4, 544.5, 33.396, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 257, 1685.6, 546.2, 33.414, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 258, 1675.7, 548, 33.441, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 259, 1665.9, 549.7, 33.396, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 260, 1656.1, 551.6, 33.396, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 261, 1646.4, 554, 33.438, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 262, 1636.7, 556.4, 33.613, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 263, 1626.9, 558.6, 33.939, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 264, 1617.3, 561.3, 34.691, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 265, 1607.8, 564.4, 36.103, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 266, 1598.4, 567.7, 37.643, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 267, 1589, 571.1, 38.983, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 268, 1579.7, 574.8, 40.192, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 269, 1570.6, 579, 41.418, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 270, 1561.5, 583.1, 42.38, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 271, 1552.4, 587.2, 43.336, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 272, 1543.5, 591.7, 44.47, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 273, 1534.9, 596.8, 45.639, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 274, 1526.5, 602.3, 46.779, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 275, 1518.7, 608.5, 47.494, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 276, 1510.9, 614.8, 47.355, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 277, 1503.6, 621.5, 47.143, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 278, 1496.2, 628.3, 46.977, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 279, 1488.7, 634.9, 46.675, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 280, 1481.7, 642, 46.79, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 281, 1474.9, 649.3, 46.653, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 282, 1468.1, 656.6, 46.541, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 283, 1461.6, 664.3, 46.392, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 284, 1455.6, 672.2, 46.087, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 285, 1449.6, 680.2, 45.78, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 286, 1443.9, 688.4, 45.4, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 287, 1439.5, 697.4, 44.848, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 288, 1434.7, 706.1, 44.587, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 289, 1428.6, 714, 44.724, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 290, 1424.9, 723.3, 45.136, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 291, 1421.4, 732.6, 45.685, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 292, 1417.3, 741.8, 45.929, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 293, 1412.8, 750.7, 46.401, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 294, 1408.4, 759.6, 46.781, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 295, 1404.2, 768.7, 47.209, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 296, 1400.2, 777.8, 47.612, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 297, 1396.4, 787.1, 48.029, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 298, 1392.2, 796.2, 48.431, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 299, 1387.7, 805.1, 48.867, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 300, 1384.2, 814.4, 49.455, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 301, 1380.6, 823.7, 49.698, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 302, 1376.4, 832.8, 50.065, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 303, 1372.4, 842, 50.431, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 304, 1367.8, 850.8, 51.254, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 305, 1363.1, 859.7, 51.502, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 306, 1361.4, 869.5, 51.898, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 307, 1360.2, 879.4, 52.54, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 308, 1357.5, 889, 52.803, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 309, 1353.6, 898.2, 53.15, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 310, 1349.6, 907.3, 53.391, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 311, 1347.3, 917, 53.644, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 312, 1345.3, 926.8, 53.867, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 313, 1343, 936.5, 54.098, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 314, 1341.5, 946.4, 54.281, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 315, 1339.6, 956.2, 54.435, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 316, 1337.5, 966, 54.744, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 317, 1335.3, 975.7, 54.704, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 318, 1332.6, 985.4, 54.666, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 319, 1329.8, 995, 54.631, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 320, 1326.9, 1004.5, 54.546, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 321, 1323.5, 1013.9, 54.566, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 322, 1319.6, 1023.1, 54.649, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 323, 1315.1, 1032, 54.48, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 324, 1310.8, 1041.1, 54.357, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 325, 1305.7, 1049.6, 54.59, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 326, 1299.6, 1057.5, 54.305, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 327, 1293, 1065.1, 54.178, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 328, 1286.3, 1072.5, 54.241, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 329, 1279.6, 1079.8, 53.94, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 330, 1273.1, 1087.5, 53.745, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 331, 1266.4, 1094.9, 53.159, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 332, 1259, 1101.6, 52.295, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 333, 1251.6, 1108.3, 51.574, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 334, 1244.2, 1115, 50.708, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 335, 1236.2, 1120.9, 49.716, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 336, 1227.4, 1125.9, 48.542, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 337, 1218.6, 1130.8, 47.664, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 338, 1210.5, 1136.6, 47.431, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 339, 1202.5, 1142.6, 47.05, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 340, 1194.6, 1148.7, 46.891, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 341, 1186.5, 1154.3, 46.714, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 342, 1178, 1159.1, 46.871, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 343, 1169.3, 1164.4, 47.629, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 344, 1160.9, 1170.2, 48.087, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 345, 1153, 1176.3, 48.369, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 346, 1144.9, 1182, 48.326, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 347, 1136.8, 1187.8, 47.889, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 348, 1128.6, 1193, 47.423, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 349, 1119.8, 1197.8, 46.9, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 350, 1111.3, 1203.4, 46.634, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 351, 1103.2, 1209.4, 46.387, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 352, 1095, 1214.9, 46.039, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 353, 1086.5, 1220.4, 45.678, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 354, 1078.4, 1226.7, 45.73, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 355, 1071.1, 1233.8, 45.579, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 356, 1064.1, 1241, 45.576, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 357, 1057.3, 1248.3, 45.88, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 358, 1050.1, 1255, 45.834, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 359, 1042.7, 1261.5, 45.95, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 360, 1035, 1267.9, 46.157, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 361, 1027.2, 1273.9, 45.923, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 362, 1019.2, 1279.9, 45.991, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 363, 1011.2, 1286.1, 45.562, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 364, 1003.6, 1292.4, 45.485, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 365, 996, 1298, 45.686, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 366, 986.8, 1301.6, 45.958, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 367, 978, 1306.8, 45.958, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 368, 969.3, 1311.8, 46.106, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 369, 960.8, 1316.9, 46.034, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 370, 952.2, 1322, 45.751, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 371, 943.3, 1326.7, 45.424, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 372, 934.8, 1332.7, 45.112, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 373, 927.4, 1339.3, 45.244, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 374, 919.5, 1344.7, 45.385, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 375, 911, 1348.5, 45.485, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 376, 901.9, 1351.6, 46.436, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 377, 892.1, 1354.3, 47.938, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 378, 882.5, 1356.7, 49.674, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 379, 872.8, 1359.3, 51.04, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 380, 863, 1360.5, 52.079, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 381, 853.5, 1360.5, 53.513, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 382, 844, 1360.5, 55.36, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 383, 834.5, 1360.5, 57.207, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 384, 825, 1360.5, 59.055, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 385, 815, 1360.5, 61.007, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 386, 805, 1360.8, 63.168, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 387, 794.8, 1361.9, 65.392, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 388, 784.8, 1361.3, 67.738, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 389, 774.8, 1362.1, 69.696, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 390, 765, 1363.7, 71.201, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 391, 755.1, 1364.4, 72.507, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 392, 745.5, 1361.7, 73.73, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 393, 736.3, 1357.8, 74.681, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 394, 726.9, 1354.6, 75.353, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 395, 718.4, 1349.6, 75.957, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 396, 710.6, 1343.2, 76.728, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 397, 702.9, 1336.9, 77.829, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 398, 694.7, 1331.1, 78.829, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 399, 686.5, 1325.5, 79.936, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 400, 678.8, 1319.2, 81.024, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 401, 670.3, 1313.8, 81.984, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 402, 662.1, 1308.1, 83.013, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 403, 651.5, 1302.5, 84.312, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 404, 642.5, 1303, 85.217, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 405, 635, 1310, 84.279, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 406, 628.8, 1320.6, 83.957, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 407, 623.5, 1329.1, 84.624, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 408, 618.8, 1337.9, 85.39, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 409, 614.2, 1346.8, 85.786, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 410, 609.8, 1355.7, 86.248, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 411, 605.8, 1364.9, 86.861, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 412, 601.7, 1374, 87.905, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 413, 597, 1382.8, 89.262, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630000, 414, 592.9, 1391.9, 90.71, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 1, 1279.437, 1077.825, 54.055, 2.18, 14, 63192, 1, 1, 0, 100, 0),
(900630100, 2, 1273.1, 1087.5, 53.745, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 3, 1266.4, 1094.9, 53.159, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 4, 1259, 1101.6, 52.295, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 5, 1251.6, 1108.3, 51.574, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 6, 1244.2, 1115, 50.708, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 7, 1236.2, 1120.9, 49.716, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 8, 1229.2, 1128.3, 48.619, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 9, 1222.2, 1135.6, 47.749, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 10, 1214.1, 1141.4, 47.322, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 11, 1206.1, 1147.4, 47.069, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 12, 1198.2, 1153.5, 46.749, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 13, 1189.7, 1159.3, 46.64, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 14, 1181, 1164.3, 47.032, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 15, 1172.5, 1169.4, 47.709, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 16, 1164.5, 1175, 48.076, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 17, 1156.6, 1181.1, 48.511, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 18, 1148.3, 1186.8, 48.395, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 19, 1140.2, 1192.8, 47.789, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 20, 1131.6, 1198.2, 47.39, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 21, 1122.8, 1203, 47.046, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 22, 1114.7, 1208.4, 46.685, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 23, 1106.6, 1214.4, 46.421, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 24, 1098.2, 1219.9, 45.997, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 25, 1089.9, 1225.2, 45.802, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 26, 1082.4, 1231.3, 45.724, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 27, 1075.3, 1238, 45.723, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 28, 1068.5, 1245.2, 45.695, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 29, 1061.5, 1252.5, 45.698, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 30, 1054.1, 1259.4, 45.892, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 31, 1046.5, 1266.1, 45.909, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 32, 1038.8, 1272.5, 46.086, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 33, 1030.8, 1278.7, 45.977, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 34, 1022.8, 1284.7, 45.785, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 35, 1015, 1290.7, 45.72, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 36, 1007.2, 1297.2, 45.313, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 37, 998.8, 1303.2, 45.699, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 38, 989.4, 1307, 45.917, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 39, 981, 1312, 45.981, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 40, 972.3, 1317, 46.025, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 41, 963.8, 1322.1, 46.064, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 42, 955.2, 1327.2, 45.915, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 43, 946.5, 1331.9, 45.591, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 44, 938.6, 1337.5, 45.505, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 45, 931, 1344.1, 45.574, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 46, 922.5, 1349.9, 45.393, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 47, 912.8, 1354.3, 45.267, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 48, 902.3, 1354.6, 46.35, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 49, 892.1, 1354.3, 47.938, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 50, 882.5, 1356.7, 49.674, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 51, 872.8, 1359.3, 51.04, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 52, 863, 1360.5, 52.079, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 53, 853.5, 1360.5, 53.513, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 54, 844, 1360.5, 55.36, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 55, 834.5, 1360.5, 57.207, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 56, 825, 1360.5, 59.055, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 57, 815, 1360.5, 61.007, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 58, 805, 1360.8, 63.168, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 59, 794.8, 1361.9, 65.392, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 60, 784.8, 1361.3, 67.738, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 61, 774.8, 1362.1, 69.696, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 62, 765, 1363.7, 71.201, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 63, 755.1, 1364.4, 72.507, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 64, 745.5, 1361.7, 73.73, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 65, 736.3, 1357.8, 74.681, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 66, 726.9, 1354.6, 75.353, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 67, 718.4, 1349.6, 75.957, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 68, 710.6, 1343.2, 76.728, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 69, 702.9, 1336.9, 77.829, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 70, 694.7, 1331.1, 78.829, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 71, 686.5, 1325.5, 79.936, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 72, 678.8, 1319.2, 81.024, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 73, 670.3, 1313.8, 81.984, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 74, 663, 1308.4, 82.909, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 75, 655.7, 1301.8, 83.932, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 76, 647.5, 1299.5, 84.85, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 77, 638.5, 1296.5, 85.713, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 78, 629.5, 1291.5, 86.617, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 79, 620, 1287.8, 87.059, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 80, 610.4, 1281.3, 87.278, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 81, 602.1, 1275.6, 87.245, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 82, 594.1, 1269.8, 87.195, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 83, 587.4, 1262.4, 86.947, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 84, 581.4, 1254.5, 86.785, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 85, 574.5, 1247.3, 86.501, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 86, 566.5, 1241.3, 86.313, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 87, 557.8, 1236.3, 86.211, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 88, 548.5, 1232.9, 86.957, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 89, 538.8, 1230.6, 87.985, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 90, 528.9, 1229.1, 88.909, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 91, 518.9, 1228.8, 89.245, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 92, 509, 1228.1, 89.073, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 93, 499, 1227.3, 88.9, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 94, 489.1, 1226.9, 88.733, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 95, 479.1, 1227.7, 88.527, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 96, 469.1, 1228.2, 88.361, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 97, 459.2, 1228.5, 88.179, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 98, 449.2, 1229.2, 87.925, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 99, 439.3, 1230.2, 87.263, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 100, 429.3, 1230.8, 86.314, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 101, 419.3, 1231.3, 85.17, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 102, 409.7, 1233.7, 84.099, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 103, 399.8, 1234.9, 83.166, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 104, 389.8, 1234.4, 82.578, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 105, 379.9, 1235.5, 82.265, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 106, 370, 1236.6, 81.981, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 107, 360.1, 1237.6, 81.649, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 108, 350.3, 1239.5, 81.308, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 109, 340.4, 1240.9, 80.924, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 110, 331.4, 1244.9, 80.614, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 111, 322.8, 1250.1, 80.213, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 112, 313.5, 1253.4, 79.704, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 113, 303.8, 1256.1, 78.945, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 114, 294.3, 1259, 78.069, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 115, 285.3, 1263.3, 77.105, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 116, 276.3, 1267.5, 76.869, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 117, 266.4, 1268.4, 76.795, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 118, 256.4, 1269.4, 76.773, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 119, 246.5, 1269.1, 76.454, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 120, 236.6, 1267.6, 76.083, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 121, 226.7, 1267.9, 75.225, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 122, 216.8, 1268.1, 74.615, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 123, 208, 1263.6, 74.014, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 124, 199.6, 1258.3, 73.079, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 125, 190.1, 1255.1, 72.147, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 126, 180.4, 1252.9, 71.185, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 127, 170.5, 1251.5, 70.558, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 128, 160.6, 1250.7, 70.376, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 129, 151.1, 1247.9, 70.56, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 130, 142.2, 1243.4, 70.664, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 131, 132.9, 1239.9, 70.536, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 132, 123.4, 1236.6, 69.918, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 133, 113.9, 1233.6, 69.196, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 134, 104.3, 1230.8, 68.879, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 135, 94.9, 1227.7, 68.022, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 136, 85.3, 1224.9, 67.449, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 137, 75.6, 1222.6, 67.241, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 138, 65.9, 1220.2, 66.586, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 139, 56.1, 1218.4, 66.324, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 140, 46.2, 1216.7, 65.788, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 141, 36.6, 1213.9, 65.696, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 142, 27, 1211.2, 65.43, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 143, 17.3, 1209.1, 64.864, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 144, 7.7, 1206.2, 64.765, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 145, -1.9, 1203.5, 64.468, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 146, -11.6, 1201.3, 64.539, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 147, -20.3, 1196.5, 64.579, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 148, -28.9, 1191.5, 64.194, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 149, -38.4, 1188.4, 64.345, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 150, -47.8, 1185.2, 64.065, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 151, -57.2, 1181.8, 64.086, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 152, -66.9, 1179.5, 63.959, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 153, -76.8, 1178.5, 63.848, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 154, -86.8, 1177.9, 63.959, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 155, -96.8, 1177.9, 63.486, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 156, -106.8, 1177.9, 63.077, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 157, -116.7, 1177.7, 62.844, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 158, -126.7, 1176.9, 63.049, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 159, -136.6, 1176, 63.59, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 160, -146.6, 1176.6, 64.291, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 161, -156.5, 1177.8, 64.393, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 162, -166.5, 1178.3, 64.147, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 163, -176.4, 1178.5, 63.64, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 164, -186.3, 1179.8, 63.303, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 165, -195.8, 1182.8, 63.412, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 166, -205.5, 1185.1, 63.492, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 167, -215.5, 1185.1, 63.606, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 168, -225.4, 1184.4, 63.725, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 169, -235.4, 1184, 63.598, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 170, -245.4, 1183.5, 63.784, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 171, -255.3, 1183.7, 63.805, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 172, -265.2, 1185.2, 63.876, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 173, -275, 1187.2, 63.572, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 174, -284.9, 1188.5, 63.647, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 175, -294.8, 1189.8, 63.504, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 176, -304.7, 1190.9, 63.458, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 177, -314.6, 1191.6, 63.345, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 178, -324.6, 1192.3, 63.418, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 179, -334.6, 1192.9, 63.392, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 180, -344.5, 1193.7, 63.997, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 181, -354.3, 1193.5, 64.595, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 182, -363.642, 1193.589, 65.269, 0.02, 14, 63193, 1, 1, 0, 100, 0),
(900630100, 183, -354.3, 1193.5, 64.595, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 184, -344.5, 1193.7, 63.997, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 185, -334.6, 1192.9, 63.392, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 186, -324.6, 1192.3, 63.418, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 187, -314.6, 1191.6, 63.345, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 188, -304.7, 1190.9, 63.458, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 189, -294.8, 1189.8, 63.504, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 190, -284.9, 1188.5, 63.647, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 191, -275, 1187.2, 63.572, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 192, -265.2, 1185.2, 63.876, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 193, -255.3, 1183.7, 63.805, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 194, -245.4, 1183.5, 63.784, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 195, -235.4, 1184, 63.598, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 196, -225.4, 1184.4, 63.725, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 197, -215.5, 1185.1, 63.606, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 198, -205.5, 1185.1, 63.492, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 199, -195.8, 1182.8, 63.412, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 200, -186.3, 1179.8, 63.303, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 201, -176.4, 1178.5, 63.64, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 202, -166.5, 1178.3, 64.147, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 203, -156.5, 1177.8, 64.393, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 204, -146.6, 1176.6, 64.291, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 205, -136.6, 1176, 63.59, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 206, -126.7, 1176.9, 63.049, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 207, -116.7, 1177.7, 62.844, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 208, -106.8, 1177.9, 63.077, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 209, -96.8, 1177.9, 63.486, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 210, -86.8, 1177.9, 63.959, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 211, -76.8, 1178.5, 63.848, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 212, -66.9, 1179.5, 63.959, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 213, -57.2, 1181.8, 64.086, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 214, -47.8, 1185.2, 64.065, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 215, -38.4, 1188.4, 64.345, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 216, -28.9, 1191.5, 64.194, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 217, -20.3, 1196.5, 64.579, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 218, -11.6, 1201.3, 64.539, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 219, -1.9, 1203.5, 64.468, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 220, 7.7, 1206.2, 64.765, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 221, 17.3, 1209.1, 64.864, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 222, 27, 1211.2, 65.43, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 223, 36.6, 1213.9, 65.696, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 224, 46.2, 1216.7, 65.788, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 225, 56.1, 1218.4, 66.324, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 226, 65.9, 1220.2, 66.586, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 227, 75.6, 1222.6, 67.241, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 228, 85.3, 1224.9, 67.449, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 229, 94.9, 1227.7, 68.022, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 230, 104.3, 1230.8, 68.879, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 231, 113.9, 1233.6, 69.196, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 232, 123.4, 1236.6, 69.918, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 233, 132.9, 1239.9, 70.536, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 234, 142.2, 1243.4, 70.664, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 235, 151.1, 1247.9, 70.56, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 236, 160.6, 1250.7, 70.376, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 237, 170.5, 1251.5, 70.558, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 238, 180.4, 1252.9, 71.185, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 239, 190.1, 1255.1, 72.147, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 240, 199.6, 1258.3, 73.079, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 241, 208, 1263.6, 74.014, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 242, 216.8, 1268.1, 74.615, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 243, 226.7, 1267.9, 75.225, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 244, 236.6, 1267.6, 76.083, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 245, 246.5, 1269.1, 76.454, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 246, 256.4, 1269.4, 76.773, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 247, 266.4, 1268.4, 76.795, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 248, 276.3, 1267.5, 76.869, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 249, 285.3, 1263.3, 77.105, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 250, 294.3, 1259, 78.069, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 251, 303.8, 1256.1, 78.945, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 252, 313.5, 1253.4, 79.704, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 253, 322.8, 1250.1, 80.213, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 254, 331.4, 1244.9, 80.614, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 255, 340.4, 1240.9, 80.924, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 256, 350.3, 1239.5, 81.308, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 257, 360.1, 1237.6, 81.649, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 258, 370, 1236.6, 81.981, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 259, 379.9, 1235.5, 82.265, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 260, 389.8, 1234.4, 82.578, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 261, 399.8, 1234.9, 83.166, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 262, 409.7, 1233.7, 84.099, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 263, 419.3, 1231.3, 85.17, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 264, 429.3, 1230.8, 86.314, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 265, 439.3, 1230.2, 87.263, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 266, 449.2, 1229.2, 87.925, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 267, 459.2, 1228.5, 88.179, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 268, 469.1, 1228.2, 88.361, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 269, 479.1, 1227.7, 88.527, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 270, 489.1, 1226.9, 88.733, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 271, 499, 1227.3, 88.9, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 272, 509, 1228.1, 89.073, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 273, 518.9, 1228.8, 89.245, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 274, 528.9, 1229.1, 88.909, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 275, 538.8, 1230.6, 87.985, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 276, 548.5, 1232.9, 86.957, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 277, 557.8, 1236.3, 86.211, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 278, 566.5, 1241.3, 86.313, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 279, 574.5, 1247.3, 86.501, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 280, 581.4, 1254.5, 86.785, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 281, 587.4, 1262.4, 86.947, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 282, 594.1, 1269.8, 87.195, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 283, 602.1, 1275.6, 87.245, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 284, 610.4, 1281.3, 87.278, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 285, 620, 1287.8, 87.059, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 286, 629.5, 1291.5, 86.617, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 287, 638.5, 1296.5, 85.713, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 288, 647.5, 1299.5, 84.85, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 289, 655.7, 1301.8, 83.932, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 290, 663, 1308.4, 82.909, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 291, 670.3, 1313.8, 81.984, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 292, 678.8, 1319.2, 81.024, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 293, 686.5, 1325.5, 79.936, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 294, 694.7, 1331.1, 78.829, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 295, 702.9, 1336.9, 77.829, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 296, 710.6, 1343.2, 76.728, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 297, 718.4, 1349.6, 75.957, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 298, 726.9, 1354.6, 75.353, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 299, 736.3, 1357.8, 74.681, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 300, 745.5, 1361.7, 73.73, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 301, 755.1, 1364.4, 72.507, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 302, 765, 1363.7, 71.201, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 303, 774.8, 1362.1, 69.696, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 304, 784.8, 1361.3, 67.738, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 305, 794.8, 1361.9, 65.392, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 306, 805, 1360.8, 63.168, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 307, 815, 1360.5, 61.007, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 308, 825, 1360.5, 59.055, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 309, 834.5, 1360.5, 57.207, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 310, 844, 1360.5, 55.36, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 311, 853.5, 1360.5, 53.513, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 312, 863, 1360.5, 52.079, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 313, 872.8, 1359.3, 51.04, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 314, 882.5, 1356.7, 49.674, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 315, 892.1, 1354.3, 47.938, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 316, 902.3, 1354.6, 46.35, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 317, 912.8, 1354.3, 45.267, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 318, 922.5, 1349.9, 45.393, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 319, 931, 1344.1, 45.574, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 320, 938.6, 1337.5, 45.505, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 321, 946.5, 1331.9, 45.591, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 322, 955.2, 1327.2, 45.915, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 323, 963.8, 1322.1, 46.064, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 324, 972.3, 1317, 46.025, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 325, 981, 1312, 45.981, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 326, 989.4, 1307, 45.917, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 327, 998.8, 1303.2, 45.699, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 328, 1007.2, 1297.2, 45.313, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 329, 1015, 1290.7, 45.72, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 330, 1022.8, 1284.7, 45.785, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 331, 1030.8, 1278.7, 45.977, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 332, 1038.8, 1272.5, 46.086, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 333, 1046.5, 1266.1, 45.909, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 334, 1054.1, 1259.4, 45.892, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 335, 1061.5, 1252.5, 45.698, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 336, 1068.5, 1245.2, 45.695, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 337, 1075.3, 1238, 45.723, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 338, 1082.4, 1231.3, 45.724, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 339, 1089.9, 1225.2, 45.802, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 340, 1098.2, 1219.9, 45.997, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 341, 1106.6, 1214.4, 46.421, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 342, 1114.7, 1208.4, 46.685, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 343, 1122.8, 1203, 47.046, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 344, 1131.6, 1198.2, 47.39, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 345, 1140.2, 1192.8, 47.789, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 346, 1148.3, 1186.8, 48.395, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 347, 1156.6, 1181.1, 48.511, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 348, 1164.5, 1175, 48.076, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 349, 1172.5, 1169.4, 47.709, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 350, 1181, 1164.3, 47.032, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 351, 1189.7, 1159.3, 46.64, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 352, 1198.2, 1153.5, 46.749, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 353, 1206.1, 1147.4, 47.069, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 354, 1214.1, 1141.4, 47.322, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 355, 1222.2, 1135.6, 47.749, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 356, 1229.2, 1128.3, 48.619, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 357, 1236.2, 1120.9, 49.716, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 358, 1244.2, 1115, 50.708, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 359, 1251.6, 1108.3, 51.574, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 360, 1259, 1101.6, 52.295, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 361, 1266.4, 1094.9, 53.159, NULL, 14, 0, 1, 1, 0, 100, 0),
(900630100, 362, 1273.1, 1087.5, 53.745, NULL, 14, 0, 1, 1, 0, 100, 0);

-- Sheri Foss (449162) and Jason Jet (449163) belong to the Undercity faction (68), set by the contributor
UPDATE `creature_template` SET `faction` = 68 WHERE `entry` IN (449162, 449163);

-- Wrecked cart beside the Silverpine road near the Shining Strand, as in Noobhealer y68IE5e6hPk (2026-07-03)
-- 1:54.4-1:56.0: the cart lies tipped onto its side and sunk, crates in its bed, a harnessed Purple Skeletal
-- Warhorse at the shafts, a Deathguard bent over the front corner and one kneeling by the wheels (no nameplates)
UPDATE `gameobject` SET `position_z` = 69.8, `orientation` = 0.1745, `rotation0` = 0.215616, `rotation1` = 0.018864,
  `rotation2` = 0.08509, `rotation3` = 0.972581 WHERE `guid` = 12105110 AND `id` = 99021;

DELETE FROM `gameobject` WHERE `guid` IN (12143900, 12143901);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
  `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12143900, 179970, 0, 0, 0, 1, 1, 772.2, 1348.6, 70.95, 0.1745, 0.215616, 0.018864, 0.08509, 0.972581, 300, 0, 1, '', 0, 'Crate in the wrecked Silverpine road cart'),
(12143901, 179969, 0, 0, 0, 1, 1, 770, 1348.7, 71.1, 0.6981, 0.203387, 0.074027, 0.333913, 0.917418, 300, 0, 1, '', 0, 'Crate in the wrecked Silverpine road cart');

DELETE FROM `creature` WHERE `guid` IN (12143900, 12143901, 12143902);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12143900, 14558, 0, 0, 0, 1, 1, 0, 776.6, 1352.3, 69.14, 0.65, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Purple Skeletal Warhorse at the wrecked Silverpine road cart shafts'),
(12143901, 7489, 0, 0, 0, 1, 1, 1, 770, 1353.3, 70.47, 4.98, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard kneeling at the wrecked road cart'),
(12143902, 7489, 0, 0, 0, 1, 1, 0, 774.6, 1346.9, 68.64, 2.54, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard working on the wrecked road cart');

DELETE FROM `creature_addon` WHERE `guid` IN (12143901, 12143902);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12143901, 0, 0, 8, 1, 0, 0, ''),
(12143902, 0, 0, 0, 1, 69, 0, '');

-- Groundskeeper Moriarty (360009), Sepulcher graveyard. Look from the Modern Dad Mode stream MGocPWZ-ntk (July 2026,
-- 1:15:14.8-1:15:16.0, tooltip "Groundskeeper Moriarty / Level 8 / Undercity / ID 360009"): Forsaken man in a brown
-- wide-brimmed hat, white shirt, blue-violet trousers, yellow gloves and black boots with bare toes, carrying a shovel.
-- Routine set by the contributor: he walks the graveyard lanes and the cobbled path, kneels and works at six
-- headstones and looks over the fountain court, where the stream shows him walking
DELETE FROM `creature_display_preset` WHERE `entry` = 360009;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(360009, 57, 5, 0, 1, 8, 5, 4, 2, 0, 0, 14442, 0, 7889, 0, 0, 153200, 1795, 0, 21751, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 360009;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(360009, 1, 3334, 0, 0, 0);

UPDATE `creature` SET `position_x` = 510.45, `position_y` = 1605.58, `position_z` = 126.699, `orientation` = 1.316, `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 12105136 AND `id` = 360009;
DELETE FROM `creature_addon` WHERE `guid` = 12105136;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12105136, 121051360, 0, 0, 1, 0, 0, '');

DELETE FROM `waypoint_data` WHERE `id` = 121051360;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(121051360, 1, 510.45, 1605.58, 126.699, 1.316, 0, 15000, 0, 0, 0, 100, 0),
(121051360, 2, 508.3, 1604.2, 126.805, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051360, 3, 506.45, 1605.77, 126.82, 1.759, 0, 15000, 0, 0, 0, 100, 0),
(121051360, 4, 504.0, 1604.1, 126.888, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051360, 5, 501.85, 1605.95, 126.859, 1.478, 0, 15000, 0, 0, 0, 100, 0),
(121051360, 6, 499.8, 1603.8, 126.88, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051360, 7, 499.8, 1592.1, 126.989, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051360, 8, 504.3, 1592.0, 127.167, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051360, 9, 506.03, 1593.04, 127.222, 1.573, 0, 15000, 0, 0, 0, 100, 0),
(121051360, 10, 508.2, 1592.2, 127.336, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051360, 11, 510.44, 1593.62, 127.362, 1.682, 0, 15000, 0, 0, 0, 100, 0),
(121051360, 12, 511.6, 1591.2, 127.388, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051360, 13, 514.6, 1589.5, 127.458, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051360, 14, 518.6, 1589.4, 127.459, 5.03, 0, 6000, 0, 0, 0, 100, 0),
(121051360, 15, 519.2, 1596.0, 127.083, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051360, 16, 527.6, 1600.0, 127.263, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051360, 17, 530.95, 1599.57, 127.343, 1.571, 0, 15000, 0, 0, 0, 100, 0),
(121051360, 18, 524.0, 1601.2, 126.768, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051360, 19, 519.0, 1606.5, 126.091, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051360, 20, 514.8, 1604.6, 126.438, NULL, 0, 0, 0, 0, 0, 100, 0);

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 360009;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 360009 AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 36000900 AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(360009, 0, 0, 0, 108, 0, 100, 0, 1, 121051360, 0, 0, 0, 0, 80, 36000900, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Moriarty - On Waypoint 1 Reached - Run Script (tend a headstone)'),
(360009, 0, 1, 0, 108, 0, 100, 0, 3, 121051360, 0, 0, 0, 0, 80, 36000900, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Moriarty - On Waypoint 3 Reached - Run Script (tend a headstone)'),
(360009, 0, 2, 0, 108, 0, 100, 0, 5, 121051360, 0, 0, 0, 0, 80, 36000900, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Moriarty - On Waypoint 5 Reached - Run Script (tend a headstone)'),
(360009, 0, 3, 0, 108, 0, 100, 0, 9, 121051360, 0, 0, 0, 0, 80, 36000900, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Moriarty - On Waypoint 9 Reached - Run Script (tend a headstone)'),
(360009, 0, 4, 0, 108, 0, 100, 0, 11, 121051360, 0, 0, 0, 0, 80, 36000900, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Moriarty - On Waypoint 11 Reached - Run Script (tend a headstone)'),
(360009, 0, 5, 0, 108, 0, 100, 0, 17, 121051360, 0, 0, 0, 0, 80, 36000900, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Moriarty - On Waypoint 17 Reached - Run Script (tend a headstone)'),
(36000900, 9, 0, 0, 0, 0, 100, 0, 500, 500, 0, 0, 0, 0, 90, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Moriarty - Actionlist - Kneel'),
(36000900, 9, 1, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 0, 0, 17, 69, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Moriarty - Actionlist - Set Emote State Use Standing'),
(36000900, 9, 2, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 0, 0, 91, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Moriarty - Actionlist - Stand up'),
(36000900, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 17, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Moriarty - Actionlist - Set Emote State None');

-- Sepulcher traveling riding pair, as in MGocPWZ-ntk 1:14:20 (nameplates Blue, Black and Brown Skeletal Horse): a
-- Blue and a Black Skeletal Horse (34238: dark body, pale blue bones, as in the frame) side by side along the covered
-- wagon, heads toward Jason Jet, clear of its shafts; Sheri Foss turns to the Brown Skeletal Horse and works on it
-- (emote state 69), set by the contributor
DELETE FROM `creature` WHERE `guid` IN (12142613, 12142614);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142613, 11154, 0, 0, 0, 1, 1, 0, 489.64, 1505.96, 129.795, 2.53, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Blue Skeletal Horse, Sepulcher traveling riding pair'),
(12142614, 34238, 0, 0, 0, 1, 1, 0, 489.32, 1504.47, 129.89, 2.53, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Black Skeletal Horse, Sepulcher traveling riding pair');

UPDATE `creature` SET `orientation` = 3.547 WHERE `guid` = 12142611 AND `id` = 449162;
DELETE FROM `creature_addon` WHERE `guid` = 12142611;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12142611, 0, 0, 0, 1, 69, 0, '');

-- Thalia Darkrend (360007), set by the contributor: walks back and forth on the Sepulcher's cobbled road between the
-- hearse and the south tents, bending around Nadia Vernon, Andrea Boynton, the street lamp and the pumpkin
UPDATE `creature` SET `position_x` = 565.255, `position_y` = 1546.845, `position_z` = 132.958, `orientation` = 1.5379, `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 12105114 AND `id` = 360007;
DELETE FROM `creature_addon` WHERE `guid` = 12105114;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12105114, 121051140, 0, 0, 1, 0, 0, '');

DELETE FROM `waypoint_data` WHERE `id` = 121051140;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(121051140, 1, 565.255, 1546.845, 132.958, 4.5909, 0, 4000, 0, 0, 0, 100, 0),
(121051140, 2, 564.4, 1556.0, 132.434, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051140, 3, 565.0, 1563.5, 132.39, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051140, 4, 565.6, 1571.0, 132.082, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051140, 5, 566.805, 1593.934, 130.874, 1.6417, 0, 4000, 0, 0, 0, 100, 0),
(121051140, 6, 565.6, 1571.0, 132.082, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051140, 7, 565.0, 1563.5, 132.39, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051140, 8, 564.4, 1556.0, 132.434, NULL, 0, 0, 0, 0, 0, 100, 0);

-- Aliana Treese (360013), from World Edit: kneeling at a grave in the Sepulcher graveyard (footage MGocPWZ-ntk
-- 1:15:14 shows her at a tombstone) with a new look
UPDATE `creature` SET `position_x` = 529.866, `position_y` = 1589.171, `position_z` = 127.663, `orientation` = 1.5742 WHERE `guid` = 12105138 AND `id` = 360013;
DELETE FROM `creature_addon` WHERE `guid` = 12105138;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12105138, 0, 0, 8, 1, 0, 0, '');

DELETE FROM `creature_display_preset` WHERE `entry` = 360013 AND `display_id` = 58;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(360013, 58, 5, 1, 1, 2, 18, 1, 1, 0, 0, 0, 0, 0, 9700, 0, 0, 52019, 0, 0, 0, 0);

-- Gina Walders (360012), Sepulcher graveyard. Name, type and health from the realm creaturecache; level and faction
-- as her block siblings 360011-360016. Stream MGocPWZ-ntk (Modern Dad Mode, July 2026) 1:14:40 shows her plate among
-- the tombstones over a Forsaken woman in a violet robe with tall dark hair (720p, about 35 px). Patrol set by the
-- contributor: a slow walk around the graveyard paths, kept to the east half, away from Groundskeeper Moriarty
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `family`, `type`, `type_flags`, `lootid`, `mingold`, `maxgold`, `AIName`, `HealthModifier`, `ManaModifier`, `RegenHealth`, `flags_extra`, `VerifiedBuild`) VALUES
(360012, 'Gina Walders', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0) ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `subname` = VALUES(`subname`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `rank` = VALUES(`rank`), `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `family` = VALUES(`family`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`), `AIName` = VALUES(`AIName`), `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`), `RegenHealth` = VALUES(`RegenHealth`), `flags_extra` = VALUES(`flags_extra`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 360012;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(360012, 0, 58, 1, 1, 0);

-- Bride-style tall hair (style 5, near-black green 15) and a violet Necromancer's Soulreaper Robe
DELETE FROM `creature_display_preset` WHERE `entry` = 360012;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(360012, 58, 5, 1, 1, 2, 3, 5, 15, 0, 0, 0, 0, 0, 142320, 0, 0, 0, 0, 0, 0, 0);

DELETE FROM `creature` WHERE `guid` = 12142620;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`,
  `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`,
  `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142620, 360012, 0, 0, 0, 1, 1, 0, 537, 1582.2, 127.793, 3.1416, 300, 0, 0, 0, 0, 2, 0, 0, 0, '', 0, 0, 'Gina Walders (graveyard paths)');

DELETE FROM `creature_addon` WHERE `guid` = 12142620;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12142620, 121051410, 0, 0, 1, 0, 0, '');

-- North path by the gate, around the east side of the fountain, down the south path to the south gate, back through
-- the opening in the path fence along the first grave row, past William Bentley's grave and up the north path
DELETE FROM `waypoint_data` WHERE `id` = 121051410;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(121051410, 1, 537, 1582.2, 127.793, 3.1416, 0, 10000, 0, 0, 0, 100, 0),
(121051410, 2, 531.2, 1580.2, 127.823, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 3, 528.6, 1574.6, 128.149, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 4, 522.6, 1571.3, 128.085, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 5, 517, 1574, 127.923, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 6, 511, 1576.4, 127.609, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 7, 505.2, 1578.7, 127.294, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 8, 498, 1580.2, 126.534, 0, 0, 10000, 0, 0, 0, 100, 0),
(121051410, 9, 504.2, 1578.3, 127.334, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 10, 504.6, 1574.6, 127.927, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 11, 509.5, 1573.3, 128.045, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 12, 512, 1571.6, 128.136, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 13, 515, 1569.2, 128.175, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 14, 519.5, 1568.8, 128.223, 5.036, 0, 8000, 0, 0, 0, 100, 0),
(121051410, 15, 523.2, 1570.6, 128.118, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 16, 529, 1574.4, 128.163, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 17, 531.2, 1580.2, 127.823, NULL, 0, 0, 0, 0, 0, 100, 0);

-- Sepulcher crypts, Hadrec's war room: the Brown Table (12106200) at 1.3 (stock 1.0 was too small, the first 1.74 too
-- large), top 1.74 yd up, with the scrolls and map raised onto it
UPDATE `gameobject_scale` SET `scale` = 1.3 WHERE `guid` = 12106200;
UPDATE `gameobject` SET `position_z` = 93.07 WHERE `guid` IN (12106202, 12106203, 12106204, 12106205, 12106206, 12106207);

-- Sepulcher, from World Edit: William Bentley and Frederick Lind moved; Nadia Vernon moved down into the crypts
UPDATE `creature` SET `position_x` = 520.429, `position_y` = 1561.904, `position_z` = 128.895, `orientation` = 4.737 WHERE `guid` = 12105137 AND `id` = 360011;
UPDATE `creature` SET `position_x` = 536.23, `position_y` = 1573.1, `position_z` = 128.488, `orientation` = 4.7244 WHERE `guid` = 12105139 AND `id` = 360016;
UPDATE `creature` SET `position_x` = 598.759, `position_y` = 1665.661, `position_z` = 94.474, `orientation` = 3.4685 WHERE `guid` = 17620 AND `id` = 9553;

-- Sepulcher, from World Edit: a new Silverpine Deathguard walks the road down from the Sepulcher to its south gate
-- and back (6 points, 247 yd round trip), waiting 10 seconds at the top
DELETE FROM `creature` WHERE `guid` = 12142615;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142615, 7489, 0, 0, 0, 1, 1, 1, 508.649, 1498.767, 122.358, 1.9919, 300, 0, 0, 0, 0, 2, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard, Sepulcher road patrol (World Edit)');

DELETE FROM `creature_addon` WHERE `guid` = 12142615;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12142615, 121426150, 0, 0, 1, 0, 0, '');

DELETE FROM `waypoint_data` WHERE `id` = 121426150;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(121426150, 1, 508.649, 1498.767, 122.358, 1.9919, 0, 10000, 0, 0, 0, 100, 0),
(121426150, 2, 513.643, 1490.745, 117.999, NULL, 0, 0, 0, 0, 0, 100, 0),
(121426150, 3, 548.754, 1459.314, 104.569, NULL, 0, 0, 0, 0, 0, 100, 0),
(121426150, 4, 561.994, 1442.391, 99.824, NULL, 0, 0, 0, 0, 0, 100, 0),
(121426150, 5, 578.237, 1421.906, 96.254, NULL, 0, 0, 0, 0, 0, 100, 0),
(121426150, 6, 586.504, 1407.853, 94.048, NULL, 0, 0, 0, 0, 0, 100, 0),
(121426150, 7, 578.237, 1421.906, 96.254, NULL, 0, 0, 0, 0, 0, 100, 0),
(121426150, 8, 561.994, 1442.391, 99.824, NULL, 0, 0, 0, 0, 0, 100, 0),
(121426150, 9, 548.754, 1459.314, 104.569, NULL, 0, 0, 0, 0, 0, 100, 0),
(121426150, 10, 513.643, 1490.745, 117.999, NULL, 0, 0, 0, 0, 0, 100, 0);

-- Sepulcher, from World Edit: Sister Florence kneels at a grave west of the road (footage MGocPWZ-ntk 0:58:35 puts her
-- in the graveyard just inside the wall); William Bentley nudged
UPDATE `creature` SET `position_x` = 498.155, `position_y` = 1566.178, `position_z` = 127.863, `orientation` = 4.6717 WHERE `guid` = 12105119 AND `id` = 360119;
DELETE FROM `creature_addon` WHERE `guid` = 12105119;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12105119, 0, 0, 8, 1, 0, 0, '');
UPDATE `creature` SET `position_x` = 520.564, `position_y` = 1561.572, `position_z` = 128.91, `orientation` = 4.6913 WHERE `guid` = 12105137 AND `id` = 360011;

-- Sage Greenhorn <Lorespeakers> (45841) beside Mura Runetotem at the Sepulcher, as in y68IE5e6hPk 4:30 (the two
-- tauren together by the low stone wall) and _ptwXCFnWbI 2:58:16. Name, subname, display 7628 and health/mana modifiers
-- from the realm creature cache; level 28 and Thunder Bluff from the _ptwXCFnWbI tooltip; other fields copied from
-- Mura Runetotem (8385), with a mana class for his mana modifier. His commissions are in rev_20261126_71.
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`,
    `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`,
    `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`,
    `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`,
    `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`,
    `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`,
    `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`,
    `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`)
VALUES
(45841, 0, 0, 0, 0, 0, 'Sage Greenhorn', 'Lorespeakers', NULL, 0, 28, 28, 0, 104, 2, 1, 1.14286, 1, 1, 18, 0, 0, 1,
    2000, 2000, 1, 1, 2, 4608, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.2775, 1.19333, 1, 1, 0, 0, 1, 0,
    2, '', 12340)
ON DUPLICATE KEY UPDATE `difficulty_entry_1` = VALUES(`difficulty_entry_1`), `difficulty_entry_2` = VALUES(`difficulty_entry_2`),
    `difficulty_entry_3` = VALUES(`difficulty_entry_3`), `KillCredit1` = VALUES(`KillCredit1`),
    `KillCredit2` = VALUES(`KillCredit2`), `name` = VALUES(`name`), `subname` = VALUES(`subname`),
    `IconName` = VALUES(`IconName`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`),
    `maxlevel` = VALUES(`maxlevel`), `exp` = VALUES(`exp`), `faction` = VALUES(`faction`),
    `npcflag` = VALUES(`npcflag`), `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`),
    `speed_swim` = VALUES(`speed_swim`), `speed_flight` = VALUES(`speed_flight`),
    `detection_range` = VALUES(`detection_range`), `rank` = VALUES(`rank`), `dmgschool` = VALUES(`dmgschool`),
    `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`),
    `RangeAttackTime` = VALUES(`RangeAttackTime`), `BaseVariance` = VALUES(`BaseVariance`),
    `RangeVariance` = VALUES(`RangeVariance`), `unit_class` = VALUES(`unit_class`),
    `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`),
    `dynamicflags` = VALUES(`dynamicflags`), `family` = VALUES(`family`), `type` = VALUES(`type`),
    `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `pickpocketloot` = VALUES(`pickpocketloot`),
    `skinloot` = VALUES(`skinloot`), `PetSpellDataId` = VALUES(`PetSpellDataId`),
    `VehicleId` = VALUES(`VehicleId`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`),
    `AIName` = VALUES(`AIName`), `MovementType` = VALUES(`MovementType`), `HoverHeight` = VALUES(`HoverHeight`),
    `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`),
    `ArmorModifier` = VALUES(`ArmorModifier`), `ExperienceModifier` = VALUES(`ExperienceModifier`),
    `RacialLeader` = VALUES(`RacialLeader`), `movementId` = VALUES(`movementId`),
    `RegenHealth` = VALUES(`RegenHealth`), `CreatureImmunitiesId` = VALUES(`CreatureImmunitiesId`),
    `flags_extra` = VALUES(`flags_extra`), `ScriptName` = VALUES(`ScriptName`),
    `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 45841;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(45841, 0, 7628, 1, 1, 0);

DELETE FROM `creature` WHERE `guid` = 12143910;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12143910, 45841, 0, 0, 0, 1, 1, 0, 455.11, 1610.66, 140.972, 5.43, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Sage Greenhorn, beside Mura Runetotem');

-- Sepulcher crypts, the hall behind the crypt fence: mindless undead shuffling about, as seen through the fence in
-- Noobhealer's stream y68IE5e6hPk (4:48-4:56, about eight small figures, ghouls and zombies). Fodder ghouls and the
-- existing friendly Mindless Zombie (143015) wander 2.5-3 yd on the lower floor, non-attackable and immune to players
-- and NPCs (per-spawn unit_flags 770).
DELETE FROM `creature` WHERE `guid` BETWEEN 12143930 AND 12143937;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12143930, 361229, 0, 130, 228, 1, 1, 0, 531, 1630, 103.312, 4.1, 300, 3, 0, 1, 0, 1, 0, 770, 0, '', 0, 0, 'Fodder penned in the crypt hall'),
(12143931, 143015, 0, 130, 228, 1, 1, 0, 545, 1629, 103.312, 3.6, 300, 3, 0, 1, 0, 1, 0, 770, 0, '', 0, 0, 'Mindless Zombie penned in the crypt hall'),
(12143932, 361229, 0, 130, 228, 1, 1, 0, 522.5, 1621.5, 103.312, 0.4, 300, 3, 0, 1, 0, 1, 0, 770, 0, '', 0, 0, 'Fodder penned in the crypt hall'),
(12143933, 143015, 0, 130, 228, 1, 1, 0, 534.5, 1617, 102.871, 5.3, 300, 3, 0, 1, 0, 1, 0, 770, 0, '', 0, 0, 'Mindless Zombie penned in the crypt hall'),
(12143934, 361229, 0, 130, 228, 1, 1, 0, 547.5, 1613, 103.312, 2.2, 300, 2.5, 0, 1, 0, 1, 0, 770, 0, '', 0, 0, 'Fodder penned in the crypt hall'),
(12143935, 143015, 0, 130, 228, 1, 1, 0, 537, 1604, 102.871, 1.3, 300, 3, 0, 1, 0, 1, 0, 770, 0, '', 0, 0, 'Mindless Zombie penned in the crypt hall'),
(12143936, 361229, 0, 130, 228, 1, 1, 0, 527, 1599.5, 103.312, 0.9, 300, 2.5, 0, 1, 0, 1, 0, 770, 0, '', 0, 0, 'Fodder penned in the crypt hall'),
(12143937, 143015, 0, 130, 228, 1, 1, 0, 546.5, 1599, 103.312, 2.8, 300, 3, 0, 1, 0, 1, 0, 770, 0, '', 0, 0, 'Mindless Zombie penned in the crypt hall');

-- Sepulcher crypts: the three Fodder ghouls by "Cuddles", moved with World Edit and wrapped in green plague clouds as in
-- the footage (the stock Disease Cloud 41290: the cloud visual only, a dummy aura with no damage)
UPDATE `creature` SET `position_x` = 537.486, `position_y` = 1680.137, `position_z` = 103.313, `orientation` = 1.6078 WHERE `guid` = 12105126 AND `id` = 361229;
UPDATE `creature` SET `position_x` = 538.364, `position_y` = 1680.169, `position_z` = 103.313, `orientation` = 1.6078 WHERE `guid` = 12105125 AND `id` = 361229;
UPDATE `creature` SET `position_x` = 541.98, `position_y` = 1680.303, `position_z` = 103.313, `orientation` = 1.6078 WHERE `guid` = 12105124 AND `id` = 361229;

DELETE FROM `creature_addon` WHERE `guid` IN (12105124, 12105125, 12105126);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12105124, 0, 0, 0, 1, 0, 0, '41290'),
(12105125, 0, 0, 0, 1, 0, 0, '41290'),
(12105126, 0, 0, 0, 1, 0, 0, '41290');

-- Sepulcher crypts, from World Edit: a Silverpine Scientist moved and set to work (emote state 69)
UPDATE `creature` SET `position_x` = 631.586, `position_y` = 1646.528, `position_z` = 94.164, `orientation` = 5.2363 WHERE `guid` = 12105133 AND `id` = 500340;
DELETE FROM `creature_addon` WHERE `guid` = 12105133;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12105133, 0, 0, 0, 1, 69, 0, '');

-- Sepulcher, the smithing corner by the copper and iron bars: the stock Forge (1745, Tradeskill_Forge_01, a working
-- smelting focus) that the realm footage shows there (j5votdz1HJo 19:08, a player smelting copper at it), at the
-- contributor's spot; scaled 1.3 to match its size beside the crates in the frame
DELETE FROM `gameobject` WHERE `guid` = 12143940;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12143940, 1745, 0, 130, 228, 1, 1, 579.592, 1575.486, 132.728, 0.4179, 0, 0, 0.207407, 0.978255, 300, 100, 1, '', 0, 'Forge, Sepulcher smithing corner');

DELETE FROM `gameobject_scale` WHERE `guid` = 12143940;
INSERT INTO `gameobject_scale` (`guid`, `scale`) VALUES
(12143940, 1.3);

-- Sepulcher, set by the contributor from realm footage (Brother Greyson's tooltip in front of the tomb): Brother
-- Greyson moved to the tomb door; he keeps his work animation
UPDATE `creature` SET `position_x` = 418.6, `position_y` = 1582.783, `position_z` = 144.604, `orientation` = 6.2338 WHERE `guid` = 12105118 AND `id` = 360118;

-- Sepulcher, from World Edit: Sage Greenhorn and Mura Runetotem turned to face each other
UPDATE `creature` SET `position_x` = 455.461, `position_y` = 1605.602, `position_z` = 140.847, `orientation` = 1.234 WHERE `guid` = 12143910 AND `id` = 45841;
UPDATE `creature` SET `orientation` = 4.2656 WHERE `guid` = 17633 AND `id` = 8385;

-- Diana Crowder (360006), Sepulcher graveyard, set by the contributor: sobs (emote 18) every 8 seconds
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 360006;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 360006 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(360006, 0, 0, 0, 1, 0, 100, 0, 2000, 2000, 8000, 8000, 0, 0, 5, 18, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Diana Crowder - Out of Combat - Play Emote Cry (every 8 s)');

-- Gina Walders (360012): the contributor's own graveyard route from World Edit (18 points, 123 yd, about a minute a
-- lap, a 10 s pause at the east end), replacing the first design
UPDATE `creature` SET `position_x` = 495.042, `position_y` = 1561.797, `position_z` = 127.944, `orientation` = 0.0237 WHERE `guid` = 12142620 AND `id` = 360012;

DELETE FROM `waypoint_data` WHERE `id` = 121051410;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(121051410, 1, 495.042, 1561.797, 127.944, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 2, 508.322, 1562.262, 128.366, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 3, 520.543, 1562.857, 128.816, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 4, 531.346, 1561.884, 129.121, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 5, 538.720, 1561.668, 129.268, 4.7322, 0, 10000, 0, 0, 0, 100, 0),
(121051410, 6, 549.294, 1562.481, 129.234, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 7, 551.487, 1563.112, 129.244, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 8, 552.122, 1565.331, 129.140, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 9, 551.901, 1567.614, 129.010, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 10, 549.066, 1567.676, 128.853, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 11, 542.069, 1567.811, 129.030, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 12, 536.029, 1568.299, 128.832, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 13, 529.539, 1567.569, 128.637, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 14, 521.370, 1567.619, 128.315, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 15, 509.596, 1567.691, 128.278, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 16, 496.139, 1567.774, 127.875, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 17, 491.899, 1566.828, 127.894, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051410, 18, 491.908, 1565.323, 127.904, NULL, 0, 0, 0, 0, 0, 100, 0);

-- Gina Walders (360012): robe and shoes set by the contributor with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 360012 AND `display_id` = 58;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(360012, 58, 5, 1, 1, 2, 3, 5, 15, 0, 0, 0, 0, 0, 15599, 0, 0, 155519, 0, 0, 0, 0);

-- Sepulcher forge (12143940), from World Edit: settled 0.11 yd lower with a 2 degree roll, at stock size
UPDATE `gameobject` SET `position_z` = 132.618, `orientation` = 0.4179, `rotation0` = 0.0170696, `rotation1` = 0.00361952, `rotation2` = -0.207401, `rotation3` = -0.9781 WHERE `guid` = 12143940 AND `id` = 1745;
DELETE FROM `gameobject_scale` WHERE `guid` = 12143940;

-- Tirisfal Caravan Carts (50473), set by the contributor: no rope reins from the skeletal horses to the driver. The cart
-- script has every draft beast cast Rope Beam (43785) at the driver; this condition stops the cast when the caster is
-- one of this cart's horses (314865, 314866), so the other caravans keep their reins
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 43785;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 43785, 0, 0, 31, 0, 3, 314865, 0, 1, 0, 0, '', 'Rope Beam - not cast by the Tirisfal cart''s Purple Skeletal Warhorse'),
(17, 0, 43785, 0, 0, 31, 0, 3, 314866, 0, 1, 0, 0, '', 'Rope Beam - not cast by the Tirisfal cart''s Green Skeletal Warhorse');

-- Silverpine caravan line A (path 900630000): the stop in front of the Ruins of Lordaeron moved from point 208, on a
-- 13 degree rise where the rigid cart's rear wheels floated, to point 202 on the flat north-east branch of the road
-- triangle (grade under 4%), facing its direction of travel. The round trip and the meeting times are unchanged.
UPDATE `waypoint_data` SET `delay` = 0, `orientation` = NULL WHERE `id` = 900630000 AND `point` = 208;
UPDATE `waypoint_data` SET `delay` = 45000, `orientation` = 5.3 WHERE `id` = 900630000 AND `point` = 202;

-- Morghast (213500), Sepulcher weapon merchant: his first vendor page, as in the contributor's live screenshot (page 1
-- of 2; every price is the item's buy price at the 20% exalted discount). Page 2 is the four items already listed,
-- kept in their order after page 1.
DELETE FROM `npc_vendor` WHERE `entry` = 213500;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(213500, 0, 851, 0, 0, 0, 0),
(213500, 1, 852, 0, 0, 0, 0),
(213500, 2, 853, 0, 0, 0, 0),
(213500, 3, 854, 0, 0, 0, 0),
(213500, 4, 1196, 0, 0, 0, 0),
(213500, 5, 1197, 0, 0, 0, 0),
(213500, 6, 1198, 0, 0, 0, 0),
(213500, 7, 2207, 0, 0, 0, 0),
(213500, 8, 4765, 0, 0, 0, 0),
(213500, 9, 4766, 0, 0, 0, 0),
(213500, 10, 467, 0, 0, 0, 0),
(213500, 11, 1061928, 0, 0, 0, 0),
(213500, 12, 2005010, 0, 0, 0, 0),
(213500, 13, 3595666, 0, 0, 0, 0);

-- Marcel Holloway (449255), Olsen's Farthing on the Silverpine road, as in y68IE5e6hPk 9:02-9:06 (his tooltip, an
-- empty shop window with repairs): his covered wagon (stock Gypsy Wagon 178666, door forward, awning on the road side)
-- beside the road with the Brown Skeletal Horse (12342, from its tooltip) in the shafts; Marcel at the contributor's spot
UPDATE `creature` SET `position_x` = 166.735, `position_y` = 1238.217, `position_z` = 69.771, `orientation` = 3.1796 WHERE `guid` = 12105141 AND `id` = 449255;
UPDATE `creature` SET `position_x` = 166.2, `position_y` = 1240.6, `position_z` = 70.105, `orientation` = 0.08 WHERE `guid` = 12105142 AND `id` = 12342;

DELETE FROM `gameobject` WHERE `guid` = 12143950;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12143950, 178666, 0, 130, 130, 1, 1, 162.5, 1240.5, 70.236, 0.08, 0, 0, 0.039989, 0.9992, 300, 100, 1, '', 0, 'Marcel Holloway''s wagon, Olsen''s Farthing road');

-- Ravenclaw Bone Necklace (6940933), from World Edit: raised 0.72 yd and shrunk to 0.45 (this spawn only)
UPDATE `gameobject` SET `position_z` = 116.012, `orientation` = 1.4637, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.668247, `rotation3` = 0.743939 WHERE `guid` = 6940933 AND `id` = 90330;
DELETE FROM `gameobject_scale` WHERE `guid` = 6940933;
INSERT INTO `gameobject_scale` (`guid`, `scale`) VALUES
(6940933, 0.45);

-- Father Killian (360017), from World Edit: moved to the obelisk by the Sepulcher's east crypt entrance with a new look;
-- his Memorial Plaque (12105109) laid over that obelisk's own plaque (TombstoneMonument01 at 570.59, 1636.96, face at
-- 0.77 yd, leaning back 4.75 degrees), as on Father Dayton's
UPDATE `creature` SET `position_x` = 567.929, `position_y` = 1636.263, `position_z` = 136.895, `orientation` = 0.2225 WHERE `guid` = 12105117 AND `id` = 360017;
UPDATE `gameobject` SET `position_x` = 569.842, `position_y` = 1636.78, `position_z` = 137.795, `orientation` = 3.3842,
    `rotation0` = 0.04116, `rotation1` = 0.00502, `rotation2` = 0.9918, `rotation3` = -0.1209 WHERE `guid` = 12105109;

DELETE FROM `creature_display_preset` WHERE `entry` = 360017 AND `display_id` = 57;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(360017, 57, 5, 0, 1, 3, 4, 7, 18, 0, 0, 0, 0, 0, 166826, 0, 21234, 52019, 0, 0, 0, 0);

-- Sepulcher, from World Edit: two Silverpine Deathguards with sheathed weapons by Father Killian's obelisk at the
-- east crypt entrance
DELETE FROM `creature` WHERE `guid` IN (12143940, 12143941);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12143940, 7489, 0, 0, 0, 1, 1, 1, 560.118, 1641.673, 137.243, 4.0395, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard, east crypt entrance (World Edit)'),
(12143941, 7489, 0, 0, 0, 1, 1, 1, 552.037, 1647.676, 137.444, 4.0568, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard, east crypt entrance (World Edit)');

DELETE FROM `creature_addon` WHERE `guid` IN (12143940, 12143941);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12143940, 0, 0, 0, 0, 0, 0, ''),
(12143941, 0, 0, 0, 0, 0, 0, '');

-- Apothecary Renferrel (1937), the Sepulcher: on the live realm he opens a talk window with his greeting and his quests
-- listed under it (contributor's recording). Stock he is a quest giver only, so the greeting (quest_greeting 1937) only
-- showed above a quest list. A gossip menu with the same text, and the gossip flag, gives the live window.
DELETE FROM `npc_text` WHERE `ID` = 361937;
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`) VALUES
(361937, 'The Dark Lady has put the challenge forth.  Now it is up to the Royal Apothecary Society to develop a new plague.  We shall bring Arthas and his wretched army to their knees.', 'The Dark Lady has put the challenge forth.  Now it is up to the Royal Apothecary Society to develop a new plague.  We shall bring Arthas and his wretched army to their knees.', 0, 0, 1);

DELETE FROM `gossip_menu` WHERE `MenuID` = 361937;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(361937, 361937);

UPDATE `creature_template` SET `gossip_menu_id` = 361937, `npcflag` = `npcflag` | 1 WHERE `entry` = 1937;

-- Frederick Lind (360016), Sepulcher graveyard: look set by the contributor with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 360016 AND `display_id` = 57;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(360016, 57, 5, 0, 1, 2, 4, 5, 9, 0, 0, 0, 0, 148457, 6994, 0, 11166, 13198, 0, 0, 0, 0);

-- Vivian Florentine (360008), from World Edit: moved to the Sepulcher's south road (out of her tent, as her own text
-- says) with a new look
UPDATE `creature` SET `position_x` = 566.896, `position_y` = 1480.013, `position_z` = 110.514, `orientation` = 3.3829 WHERE `guid` = 12105108 AND `id` = 360008;

DELETE FROM `creature_display_preset` WHERE `entry` = 360008 AND `display_id` = 58;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(360008, 58, 5, 1, 1, 0, 1, 4, 21, 0, 0, 0, 0, 0, 1118, 0, 142386, 142383, 0, 9476, 0, 0);

-- Brother Greyson (12105118), from World Edit: standing still at the tomb, no work animation
UPDATE `creature_addon` SET `emote` = 0, `bytes1` = 0 WHERE `guid` = 12105118;

-- Patrice Dwyer (3551) <Poison Supplies>, from World Edit: moved down into the Sepulcher crypts
UPDATE `creature` SET `position_x` = 589.654, `position_y` = 1653.407, `position_z` = 94.448, `orientation` = 1.5898 WHERE `guid` = 17621 AND `id` = 3551;

-- Dalton Grimframe (500335) <Enchanting Trainer & Supplies>: the nine stock enchanting supplies every enchanting-supply
-- vendor carries, ahead of his two vellums. The Exiles export lists only the realm-added vellums for him, as it listed
-- only Morghast's realm-added items while his live window also had a page of stock goods.
DELETE FROM `npc_vendor` WHERE `entry` = 500335;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(500335, 0, 4470, 0, 0, 0, 0),
(500335, 1, 6217, 0, 0, 0, 0),
(500335, 2, 10938, 0, 0, 0, 0),
(500335, 3, 10940, 0, 0, 0, 0),
(500335, 4, 11291, 0, 0, 0, 0),
(500335, 5, 20752, 0, 0, 0, 0),
(500335, 6, 20753, 0, 0, 0, 0),
(500335, 7, 20758, 0, 0, 0, 0),
(500335, 8, 22307, 0, 0, 0, 0),
(500335, 9, 52510, 0, 0, 0, 0),
(500335, 10, 52511, 0, 0, 0, 0);

-- Fodder (361229): no talk window (the gossip flag opened an empty one; there is no gossip for them), and one of the
-- three by "Cuddles" nudged with World Edit
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~1 WHERE `entry` = 361229;
UPDATE `creature` SET `position_x` = 539.944, `position_y` = 1680.743, `position_z` = 103.313, `orientation` = 1.5034 WHERE `guid` = 12105125 AND `id` = 361229;

-- Gwyn Farrow (5886) <Mushroom Merchant> removed from the Sepulcher by the contributor (World Edit): a stock vendor with
-- no quests and no sign of her on the live realm
DELETE FROM `creature_addon` WHERE `guid` = 17619;
DELETE FROM `creature` WHERE `guid` = 17619 AND `id` = 5886;

-- Andrea Boynton (3554) <Clothier>, from World Edit: moved off the road beside the hearse crates
UPDATE `creature` SET `position_x` = 576.466, `position_y` = 1559.625, `position_z` = 133.624, `orientation` = 2.8621 WHERE `guid` = 17644 AND `id` = 3554;

-- Marcel Holloway and his horse, from World Edit: Marcel moved to the wagon's side, the horse forward into the shafts
UPDATE `creature` SET `position_x` = 161.989, `position_y` = 1242.977, `position_z` = 70.344, `orientation` = 1.6981 WHERE `guid` = 12105141 AND `id` = 449255;
UPDATE `creature` SET `position_x` = 169.154, `position_y` = 1240.777, `position_z` = 70.037, `orientation` = 0.0802 WHERE `guid` = 12105142 AND `id` = 12342;
