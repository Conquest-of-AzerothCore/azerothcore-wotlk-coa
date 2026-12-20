-- Sepulcher, graveyard, town services and the six Silverpine quest records.

-- Stock Sepulcher spawns onto the CoA floors; quest NPCs to their client SuperTrack points.
UPDATE `creature` SET `position_x` = 577.210, `position_y` = 1739.890, `position_z` = 91.329
    WHERE `guid` = 17611 AND `id` = 1952;
UPDATE `creature` SET `position_x` = 577.042, `position_y` = 1597.670, `position_z` = 131.984, `orientation` = 3.142
    WHERE `guid` = 17612 AND `id` = 1937;
UPDATE `creature` SET `position_x` = 541.653, `position_y` = 1536.180, `position_z` = 134.761, `orientation` = 1.280
    WHERE `guid` = 17613 AND `id` = 1938;
UPDATE `creature` SET `position_x` = 531.861, `position_y` = 1419.260, `position_z` = 100.938
    WHERE `guid` = 17866 AND `id` = 2121;
UPDATE `creature` SET `position_x` = 529.000, `position_y` = 1635.000, `position_z` = 103.312, `orientation` = 4.712
    WHERE `guid` = 17622 AND `id` = 3556;
UPDATE `creature` SET `position_z` = 103.312 WHERE `guid` = 17631 AND `id` = 16288;
UPDATE `creature` SET `position_z` = 103.312 WHERE `guid` = 17646 AND `id` = 3555;
UPDATE `creature` SET `position_x` = 554.810, `position_y` = 1601.140, `position_z` = 131.450
    WHERE `guid` = 17619 AND `id` = 5886;
UPDATE `creature` SET `position_z` = 132.129, `orientation` = 1.571 WHERE `guid` = 17620 AND `id` = 9553;
UPDATE `creature` SET `position_x` = 554.580, `position_y` = 1602.990, `position_z` = 131.438
    WHERE `guid` = 17624 AND `id` = 2140;
UPDATE `creature` SET `position_x` = 572.300, `position_y` = 1541.000, `position_z` = 134.159, `orientation` = 1.520
    WHERE `guid` = 17642 AND `id` = 3552;
UPDATE `creature` SET `position_x` = 594.170, `position_y` = 1592.790, `position_z` = 134.104
    WHERE `guid` = 17641 AND `id` = 7489;
UPDATE `creature` SET `position_x` = 521.640, `position_y` = 1514.010, `position_z` = 134.895
    WHERE `guid` = 17643 AND `id` = 7489;
UPDATE `creature` SET `position_z` = 132.089 WHERE `guid` = 17644 AND `id` = 3554;
UPDATE `creature` SET `position_z` = 126.130 WHERE `guid` = 17645 AND `id` = 9979;
UPDATE `creature` SET `position_x` = 434.500, `position_y` = 1627.500, `position_z` = 141.881
    WHERE `guid` = 17865 AND `id` = 6739;
UPDATE `creature` SET `position_x` = 541.870, `position_y` = 1568.160, `position_z` = 129.010
    WHERE `guid` = 17868 AND `id` = 7489;
UPDATE `creature` SET `position_x` = 458.610, `position_y` = 1553.360, `position_z` = 131.484
    WHERE `guid` = 17869 AND `id` = 7489;
UPDATE `creature` SET `position_x` = 505.910, `position_y` = 1432.420, `position_z` = 104.263
    WHERE `guid` = 18323 AND `id` = 4075;
UPDATE `creature` SET `position_z` = 128.659 WHERE `guid` = 34036 AND `id` = 15561;
UPDATE `creature` SET `position_x` = 498.800, `position_y` = 1623.000, `position_z` = 126.399
    WHERE `guid` = 9950015 AND `id` = 642827;
UPDATE `creature` SET `position_x` = 500.800, `position_y` = 1621.600, `position_z` = 126.252
    WHERE `guid` = 9950050 AND `id` = 342828;

-- Meloche and Sorouy were buried under the crypt hall; interim spots at the empty blacksmith stall and anvil.
UPDATE `creature` SET `position_x` = 577.900, `position_y` = 1583.100, `position_z` = 132.233, `orientation` = 0.464
    WHERE `guid` = 17623 AND `id` = 3553;
UPDATE `creature` SET `position_x` = 576.200, `position_y` = 1575.410, `position_z` = 132.667, `orientation` = 4.188
    WHERE `guid` = 17625 AND `id` = 3557;

-- The inn moved to the two-story house: its holiday props and revelers go with it (map point of Candy Bucket 12371).
UPDATE `creature` SET `position_x` = 433.400, `position_y` = 1621.800, `position_z` = 141.881
    WHERE `guid` = 66815 AND `id` = 15760;
UPDATE `creature` SET `position_x` = 437.600, `position_y` = 1621.800, `position_z` = 141.881
    WHERE `guid` = 66816 AND `id` = 15760;
UPDATE `gameobject` SET `position_x` = 435.500, `position_y` = 1621.800, `position_z` = 145.905
    WHERE `guid` = 71550 AND `id` = 180844;
UPDATE `gameobject` SET `position_x` = 436.000, `position_y` = 1628.500, `position_z` = 141.881
    WHERE `guid` = 37687 AND `id` = 190074;
UPDATE `gameobject` SET `position_x` = 431.000, `position_y` = 1628.500, `position_z` = 141.881
    WHERE `guid` = 2735 AND `id` = 180523;
UPDATE `quest_poi_points` SET `X` = 436, `Y` = 1628 WHERE `QuestID` = 12371 AND `Idx1` = 0 AND `Idx2` = 0;

-- Moonrage Whitescalp 19158 spawned inside the CoA chapel; no pool, formation, path or event uses it.
DELETE FROM `creature_addon` WHERE `guid` = 19158;
DELETE FROM `creature` WHERE `guid` = 19158 AND `id` = 1769;

-- Astor Hadren passes through the chapel graveyard gate instead of its post, both ways.
UPDATE `waypoint_data` SET `position_x` = 582.500, `position_y` = 1414.500, `position_z` = 95.194
    WHERE `id` = 649700 AND `point` IN (3, 159);

-- Furniture and event props whose host geometry (stock farmhouse, crypt, gate, fountain, tent) is gone.
DELETE FROM `game_event_gameobject` WHERE `eventEntry` = 12 AND `guid` IN (2383, 2384, 2594, 8032, 8035, 8036, 8201,
68667, 68668, 69169, 69170, 69171, 69172, 69173);
DELETE FROM `game_event_gameobject` WHERE `eventEntry` = 1 AND `guid` IN (50613, 50620, 50621, 50622, 52643, 52644,
53030, 53166, 53261, 53418, 53445, 53676, 53708, 53709, 53743, 53878, 53879, 53971, 53985, 54343, 54501, 54793, 54831,
54832, 54886);
DELETE FROM `gameobject` WHERE `id` = 3797 AND `guid` = 33854;
DELETE FROM `gameobject` WHERE `id` = 3798 AND `guid` = 33506;
DELETE FROM `gameobject` WHERE `id` = 22530 AND `guid` = 33852;
DELETE FROM `gameobject` WHERE `id` = 22531 AND `guid` = 33853;
DELETE FROM `gameobject` WHERE `id` = 22533 AND `guid` = 33508;
DELETE FROM `gameobject` WHERE `id` = 22534 AND `guid` = 33516;
DELETE FROM `gameobject` WHERE `id` = 180407 AND `guid` IN (68667, 68668);
DELETE FROM `gameobject` WHERE `id` = 180410 AND `guid` IN (2383, 2384);
DELETE FROM `gameobject` WHERE `id` = 180411 AND `guid` = 2594;
DELETE FROM `gameobject` WHERE `id` = 180415 AND `guid` IN (69169, 69170, 69171, 69172, 69173);
DELETE FROM `gameobject` WHERE `id` = 180471 AND `guid` IN (8032, 8035, 8036);
DELETE FROM `gameobject` WHERE `id` = 180472 AND `guid` = 8201;
DELETE FROM `gameobject` WHERE `id` = 181388 AND `guid` IN (52643, 52644);
DELETE FROM `gameobject` WHERE `id` = 181390 AND `guid` = 53030;
DELETE FROM `gameobject` WHERE `id` = 181391 AND `guid` IN (53166, 53261, 53418, 53445);
DELETE FROM `gameobject` WHERE `id` = 181392 AND `guid` IN (53676, 53708, 53709, 53743);
DELETE FROM `gameobject` WHERE `id` = 181393 AND `guid` IN (53878, 53879, 53971, 53985);
DELETE FROM `gameobject` WHERE `id` = 187572 AND `guid` = 54343;
DELETE FROM `gameobject` WHERE `id` = 187573 AND `guid` = 54501;
DELETE FROM `gameobject` WHERE `id` = 187576 AND `guid` IN (54793, 54831, 54832, 54886);
DELETE FROM `gameobject` WHERE `id` = 187667 AND `guid` IN (50613, 50620, 50621, 50622);

-- Props onto the surfaces under them, out of walls, trees, barrels and monuments.
UPDATE `gameobject` SET `position_x` = 539.660, `position_y` = 1444.850, `position_z` = 104.109
    WHERE `guid` = 201943 AND `id` = 1621;
UPDATE `gameobject` SET `position_x` = 650.150, `position_y` = 1383.630, `position_z` = 82.890
    WHERE `guid` = 201963 AND `id` = 1621;
UPDATE `gameobject` SET `position_x` = 513.609, `position_y` = 1595.510, `position_z` = 127.337
    WHERE `guid` = 33359 AND `id` = 24777;
UPDATE `gameobject` SET `position_z` = 125.798 WHERE `guid` = 68051 AND `id` = 180405;
UPDATE `gameobject` SET `position_z` = 116.903 WHERE `guid` = 68050 AND `id` = 180405;
UPDATE `gameobject` SET `position_z` = 127.917 WHERE `guid` = 68049 AND `id` = 180405;
UPDATE `gameobject` SET `position_x` = 498.830, `position_y` = 1631.040, `position_z` = 132.160
    WHERE `guid` = 68358 AND `id` = 180406;
UPDATE `gameobject` SET `position_z` = 127.995 WHERE `guid` = 68359 AND `id` = 180406;
UPDATE `gameobject` SET `position_z` = 112.737 WHERE `guid` = 68360 AND `id` = 180406;
UPDATE `gameobject` SET `position_x` = 564.000, `position_y` = 1576.380, `position_z` = 132.042
    WHERE `guid` = 68361 AND `id` = 180406;
UPDATE `gameobject` SET `position_z` = 126.184 WHERE `guid` = 68669 AND `id` = 180407;
UPDATE `gameobject` SET `position_x` = 516.460, `position_y` = 1631.090, `position_z` = 131.925
    WHERE `guid` = 68670 AND `id` = 180407;
UPDATE `gameobject` SET `position_z` = 103.312 WHERE `guid` = 68671 AND `id` = 180407;
UPDATE `gameobject` SET `position_x` = 500.980, `position_y` = 1646.780, `position_z` = 126.276
    WHERE `guid` = 2593 AND `id` = 180411;
UPDATE `gameobject` SET `position_x` = 500.770, `position_y` = 1632.080, `position_z` = 132.990
    WHERE `guid` = 8030 AND `id` = 180471;
UPDATE `gameobject` SET `position_z` = 130.800 WHERE `guid` = 8033 AND `id` = 180471;
UPDATE `gameobject` SET `position_z` = 115.590 WHERE `guid` = 8200 AND `id` = 180472;
UPDATE `gameobject` SET `position_x` = 513.450, `position_y` = 1608.770, `position_z` = 126.391
    WHERE `guid` = 51493 AND `id` = 181355;
UPDATE `gameobject` SET `position_z` = 126.370 WHERE `guid` = 51747 AND `id` = 181355;
UPDATE `gameobject` SET `position_z` = 131.702 WHERE `guid` = 51749 AND `id` = 181355;
UPDATE `gameobject` SET `position_z` = 126.489 WHERE `guid` = 51952 AND `id` = 181355;
UPDATE `gameobject` SET `position_x` = 501.150, `position_y` = 1562.000, `position_z` = 128.013
    WHERE `guid` = 51953 AND `id` = 181355;
UPDATE `gameobject` SET `position_z` = 130.831 WHERE `guid` = 51955 AND `id` = 181355;
UPDATE `gameobject` SET `position_z` = 103.312 WHERE `guid` = 52688 AND `id` = 181388;
UPDATE `gameobject` SET `position_z` = 103.312 WHERE `guid` = 52744 AND `id` = 181388;
UPDATE `gameobject` SET `position_x` = 481.350, `position_y` = 1528.900, `position_z` = 131.314
    WHERE `guid` = 76455 AND `id` = 181388;
UPDATE `gameobject` SET `position_x` = 483.600, `position_y` = 1527.400, `position_z` = 130.948
    WHERE `guid` = 76456 AND `id` = 181388;
UPDATE `gameobject` SET `position_z` = 103.312 WHERE `guid` = 53262 AND `id` = 181391;
UPDATE `gameobject` SET `position_z` = 103.312 WHERE `guid` = 53376 AND `id` = 181391;
UPDATE `gameobject` SET `position_z` = 132.264 WHERE `guid` = 53417 AND `id` = 181391;
UPDATE `gameobject` SET `position_z` = 127.450 WHERE `guid` = 53961 AND `id` = 181393;
UPDATE `gameobject` SET `position_x` = 505.240, `position_z` = 126.830 WHERE `guid` = 3222 AND `id` = 180425;
UPDATE `gameobject` SET `position_x` = 511.330, `position_z` = 126.830 WHERE `guid` = 3223 AND `id` = 180425;
UPDATE `gameobject` SET `position_x` = 505.240, `position_z` = 126.830 WHERE `guid` = 54329 AND `id` = 187572;
UPDATE `gameobject` SET `position_x` = 511.320, `position_z` = 126.830 WHERE `guid` = 54381 AND `id` = 187572;
UPDATE `gameobject` SET `position_x` = 511.350, `position_z` = 126.830 WHERE `guid` = 54502 AND `id` = 187573;
UPDATE `gameobject` SET `position_x` = 505.100, `position_z` = 126.830 WHERE `guid` = 54544 AND `id` = 187573;

-- Graveyard 97 on the CoA WorldSafeLocs.dbc point; the teleport on the ground; the CoA inn (client trigger 5850).
UPDATE `game_graveyard` SET `x` = 535.457, `y` = 1582.870, `z` = 127.776 WHERE `ID` = 97;
UPDATE `game_tele` SET `position_z` = 130.145 WHERE `id` = 1145;
DELETE FROM `areatrigger` WHERE `entry` = 5850;
INSERT INTO `areatrigger` (`entry`, `map`, `x`, `y`, `z`, `radius`, `length`, `width`, `height`, `orientation`) VALUES
(5850, 0, 425.51, 1621.24, 139.319, 25, 0, 0, 0, 0);
DELETE FROM `areatrigger_tavern` WHERE `id` = 5850;
INSERT INTO `areatrigger_tavern` (`id`, `name`, `faction`) VALUES
(5850, 'Silverpine Forest - The Sepulcher', 4);

-- Turn-in map points follow the moved quest enders.
UPDATE `quest_poi_points` SET `X` = 577, `Y` = 1598 WHERE `Idx2` = 0 AND ((`QuestID` = 429 AND `Idx1` = 4) OR
    (`QuestID` = 443 AND `Idx1` = 1) OR (`QuestID` = 445 AND `Idx1` = 0) OR (`QuestID` = 446 AND `Idx1` = 0) OR
    (`QuestID` = 450 AND `Idx1` = 1) OR (`QuestID` = 3221 AND `Idx1` = 0));
UPDATE `quest_poi_points` SET `X` = 577, `Y` = 1740 WHERE `Idx2` = 0 AND ((`QuestID` = 437 AND `Idx1` = 2) OR
    (`QuestID` = 439 AND `Idx1` = 0) OR (`QuestID` = 442 AND `Idx1` = 1) OR (`QuestID` = 448 AND `Idx1` = 0) OR
    (`QuestID` = 449 AND `Idx1` = 0));
UPDATE `quest_poi_points` SET `X` = 532, `Y` = 1419 WHERE `Idx2` = 0 AND ((`QuestID` = 478 AND `Idx1` = 0) OR
    (`QuestID` = 479 AND `Idx1` = 2) OR (`QuestID` = 480 AND `Idx1` = 1) OR (`QuestID` = 482 AND `Idx1` = 0) OR
    (`QuestID` = 516 AND `Idx1` = 2));
UPDATE `quest_poi_points` SET `X` = 542, `Y` = 1536 WHERE `Idx2` = 0 AND ((`QuestID` = 99 AND `Idx1` = 1) OR
    (`QuestID` = 421 AND `Idx1` = 3) OR (`QuestID` = 422 AND `Idx1` = 1) OR (`QuestID` = 423 AND `Idx1` = 6) OR
    (`QuestID` = 424 AND `Idx1` = 1) OR (`QuestID` = 481 AND `Idx1` = 0) OR (`QuestID` = 1014 AND `Idx1` = 1));
UPDATE `quest_poi_points` SET `X` = 493, `Y` = 1548 WHERE `Idx2` = 0 AND ((`QuestID` = 6324 AND `Idx1` = 0));
UPDATE `quest_poi_points` SET `X` = 459, `Y` = 1615 WHERE `Idx2` = 0 AND ((`QuestID` = 3301 AND `Idx1` = 0));

-- Greetings from the realm npccache (live npc_text ids).
DELETE FROM `npc_text` WHERE `ID` IN (360117,360005,360006,19401);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`) VALUES
(360117, 'This was my home… long ago.$B$BI remember building it with my acolytes, so many years back. I always hoped it would be a place of light and love… and now, look at it.$B$BThough my body is gone, my spirit remains here, watching over those who needed me.$B$BNo matter how my heart may tremble otherwise, they are, and shall forever be my people.', 'This was my home… long ago.$B$BI remember building it with my acolytes, so many years back. I always hoped it would be a place of light and love… and now, look at it.$B$BThough my body is gone, my spirit remains here, watching over those who needed me.$B$BNo matter how my heart may tremble otherwise, they are, and shall forever be my people.', 0, 0, 1),
(360005, 'William was always a brave boy.$B$BHe wanted to fight for what was right, never afraid of anything.$B$BWatching him grow, knowing one day he would become a man and leave us… my heart was never ready for it.$B$BThen the sickness came, and I still wasn’t ready.$B$BAnd now, even in death, we remain apart.$B$BSuch cruelty.', 'William was always a brave boy.$B$BHe wanted to fight for what was right, never afraid of anything.$B$BWatching him grow, knowing one day he would become a man and leave us… my heart was never ready for it.$B$BThen the sickness came, and I still wasn’t ready.$B$BAnd now, even in death, we remain apart.$B$BSuch cruelty.', 0, 0, 1),
(360006, 'That''s my boy...! My- my boy down there...$B$BMy little man...$B$BHe was always so brave. I hope he is alright without me...', 'That''s my boy...! My- my boy down there...$B$BMy little man...$B$BHe was always so brave. I hope he is alright without me...', 0, 0, 1),
(19401, 'The light is a curse to our kind, $n. To see it is to know how we have fallen. To wield it is to burn our rotted flesh. Yet we choose to embrace it, to burn away our enemies and mend with its tormenting rejuvination. Thus the light reveals its truth:$B$BPain is power, $n. Take your anguish, your suffering, and wield it to destroy your foes.', 'The light is a curse to our kind, $n. To see it is to know how we have fallen. To wield it is to burn our rotted flesh. Yet we choose to embrace it, to burn away our enemies and mend with its tormenting rejuvination. Thus the light reveals its truth:$B$BPain is power, $n. Take your anguish, your suffering, and wield it to destroy your foes.', 0, 0, 1);
DELETE FROM `gossip_menu` WHERE `MenuID` IN (360117,360005,360006,35914);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(360117, 360117),
(360005, 360005),
(360006, 360006),
(35914, 19401);

-- CoA NPCs. Names, subnames, types, ranks and health from the realm creaturecache and the client Creature.dbc;
-- levels from live tooltips and screenshots; Sepulcher factions = Undercity as in every tooltip read there.
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `BaseAttackTime`,
  `RangeAttackTime`, `unit_class`, `unit_flags2`, `type`, `type_flags`, `rank`, `HealthModifier`, `ManaModifier`,
  `VerifiedBuild`) VALUES
(255284, 'Jannik Auron', NULL, 0, 21, 21, 68, 2, 2000, 2000, 1, 2048, 7, 0, 0, 1.02, 1, 0),
(360117, 'Father Dayton', NULL, 360117, 45, 45, 68, 3, 2000, 2000, 1, 2048, 7, 0, 0, 1.2, 1, 0),
(360005, 'Wilson Crowder', NULL, 360005, 11, 11, 68, 1, 2000, 2000, 1, 2048, 7, 0, 0, 1.2, 1, 0),
(360006, 'Diana Crowder', NULL, 360006, 13, 13, 68, 1, 2000, 2000, 1, 2048, 7, 0, 0, 1.2, 1, 0),
(35914, 'Father Graveshire', NULL, 35914, 40, 40, 68, 1, 2000, 2000, 1, 2048, 7, 134217728, 0, 1.2, 1, 0),
(213500, 'Morghast', 'Apprentice Weaponsmith', 0, 14, 14, 68, 128, 2000, 2000, 1, 2048, 7, 0, 0, 1.25, 1, 0),
(500341, 'Silverpine Deathguard', NULL, 0, 15, 15, 68, 0, 2000, 2000, 1, 2048, 7, 0, 0, 1.02, 1, 0),
(360121, 'Jenna Bates', NULL, 0, 1, 1, 68, 2, 2000, 2000, 1, 2048, 7, 0, 0, 1.2, 1, 0),
(255540, 'Alkuin Denholm', NULL, 0, 1, 1, 0, 0, 2000, 2000, 1, 2048, 7, 134217728, 0, 1.912, 1, 0),
(255541, 'Marlis Denholm', NULL, 0, 1, 1, 0, 0, 2000, 2000, 1, 2048, 7, 134217728, 0, 1.912, 1, 0),
(254961, 'Lilly Device Dummy', NULL, 0, 1, 1, 0, 0, 2000, 2000, 1, 2048, 0, 0, 0, 1, 1, 0)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `subname` = VALUES(`subname`),
  `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`),
  `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `BaseAttackTime` = VALUES(`BaseAttackTime`),
  `RangeAttackTime` = VALUES(`RangeAttackTime`), `unit_class` = VALUES(`unit_class`),
  `unit_flags2` = VALUES(`unit_flags2`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`),
  `rank` = VALUES(`rank`), `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`),
  `VerifiedBuild` = VALUES(`VerifiedBuild`);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (255284,360117,360005,360006,35914,213500,500341,254961);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(255284, 0, 57, 1, 1, 0),
(360117, 0, 49, 1, 1, 0),
(360005, 0, 57, 1, 1, 0),
(360006, 0, 58, 1, 1, 0),
(35914, 0, 2626, 1, 1, 0),
(213500, 0, 1631, 1, 1, 0),
(500341, 0, 57, 1, 1, 0),
(254961, 0, 200, 1, 1, 0);

-- Sepulcher appearances reconstructed from footage using available displays.
DELETE FROM `creature_display_preset` WHERE `entry` IN (255284,360117,360005,360006,500341);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`,
  `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`,
  `item_hands`, `item_back`, `item_tabard`) VALUES
(255284, 57, 5, 0, 1, 0, 0, 3, 19, 0, 0, 0, 0, 0, 11265, 0, 0, 0, 0, 0, 0, 0),
(360117, 49, 1, 0, 1, 1, 8, 7, 14, 4, 0, 0, 0, 0, 19224, 0, 0, 0, 0, 0, 0, 0),
(360005, 57, 5, 0, 1, 3, 0, 2, 1, 0, 0, 0, 0, 10038, 13227, 0, 13185, 2006, 0, 0, 0, 0),
(360006, 58, 5, 1, 1, 0, 0, 6, 3, 0, 0, 0, 0, 0, 3321, 0, 166767, 0, 0, 0, 0, 0),
(500341, 57, 5, 0, 1, 0, 0, 0, 0, 10, 0, 11992, 0, 0, 3522, 3523, 3524, 3616, 3526, 3527, 0, 0);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 500341;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(500341, 1, 2183, 1984, 2551, 0);

-- Morghast sells the export npc_vendor list (Exiles DB, 2026-09-13).
DELETE FROM `npc_vendor` WHERE `entry` = 213500;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(213500, 0, 467, 0, 0, 0, 0),
(213500, 0, 1061928, 0, 0, 0, 0),
(213500, 0, 2005010, 0, 0, 0, 0),
(213500, 0, 3595666, 0, 0, 0, 0);

-- Spawns on their live spots (guids 12105000-12105099 are free locally and on main).
DELETE FROM `creature` WHERE `guid` IN (12105000,12105001,12105003,12105004,12105005,12105007);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`,
  `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`,
  `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12105000, 255284, 0, 0, 0, 1, 1, 0, 579.064, 1590.6, 97.41, 1.599, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Jannik Auron (SuperTrack 21217, ritual circle)'),
(12105001, 360117, 0, 0, 0, 1, 1, 0, 554.661, 1643.14, 137.42, 2.986, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Father Dayton (SS 190021/190615 minimap fit)'),
(12105003, 360005, 0, 0, 0, 1, 1, 0, 503.9, 1598, 126.992, 2.4, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Wilson Crowder (SS 192220/192223 obelisk)'),
(12105004, 360006, 0, 0, 0, 1, 1, 0, 505, 1599, 126.993, 2.4, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Diana Crowder (SS 192220/192223 obelisk)'),
(12105005, 35914, 0, 0, 0, 1, 1, 0, 524.03, 1584.99, 127.604, 1.26, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Father Graveshire (y68IE5e6hPk 7:16-7:25 fountain)'),
(12105007, 213500, 0, 0, 0, 1, 1, 0, 555.6, 1533.9, 134.87, 2.11, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Morghast (export pin, weapon stall)');

DELETE FROM `page_text` WHERE `ID` = 20030;
INSERT INTO `page_text` (`ID`, `Text`, `NextPageID`, `VerifiedBuild`) VALUES
(20030, 'Here lies Father Dayton,\n\nMay he continue to bring light everywhere he goes, even in death.', 0, 0);

INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`,
  `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`,
  `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`,
  `VerifiedBuild`) VALUES
(255078, 9, 66377, 'Memorial Plaque', '', '', '', 1, 20030, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, '', '', 0)
ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`),
  `IconName` = VALUES(`IconName`), `castBarCaption` = VALUES(`castBarCaption`), `unk1` = VALUES(`unk1`),
  `size` = VALUES(`size`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`), `Data2` = VALUES(`Data2`),
  `Data3` = VALUES(`Data3`), `Data4` = VALUES(`Data4`), `Data5` = VALUES(`Data5`), `Data6` = VALUES(`Data6`),
  `Data7` = VALUES(`Data7`), `Data8` = VALUES(`Data8`), `Data9` = VALUES(`Data9`), `Data10` = VALUES(`Data10`),
  `Data11` = VALUES(`Data11`), `Data12` = VALUES(`Data12`), `Data13` = VALUES(`Data13`), `Data14` = VALUES(`Data14`),
  `Data15` = VALUES(`Data15`), `Data16` = VALUES(`Data16`), `Data17` = VALUES(`Data17`), `Data18` = VALUES(`Data18`),
  `Data19` = VALUES(`Data19`), `Data20` = VALUES(`Data20`), `Data21` = VALUES(`Data21`), `Data22` = VALUES(`Data22`),
  `Data23` = VALUES(`Data23`), `AIName` = VALUES(`AIName`), `ScriptName` = VALUES(`ScriptName`),
  `VerifiedBuild` = VALUES(`VerifiedBuild`);

-- Quest data from the September 2026 realm cache and AscensionES.
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardNextQuest`,
  `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `RewardDisplaySpell`, `RewardSpell`, `StartItem`,
  `Flags`, `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardFactionID1`, `RewardFactionValue1`,
  `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`,
  `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`,
  `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemId2`, `RequiredItemId3`,
  `RequiredItemCount1`, `RequiredItemCount2`, `RequiredItemCount3`, `ObjectiveText1`, `ObjectiveText2`,
  `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(255147, 2, 11, 9, 130, 0, 0, 0, 5, 350, 382, 0, 1460, 0, 8, 1397885, 1, 375250, 75, 68, 5, 'Worth a Farthing', 'Destroy 6 Ravenclaw Raiders and 6 Ravenclaw Slaves at Olsen''s Farthing.', 'Uncle Olsen bought his farm for nothing but a single copper coin. ''Course, he got what he paid for. The land was more dead than I am now, the barn was one rotted beam away from crushing everyone inside, the house had so many holes you may as well have just been sleeping outside.\n\nI liked visiting as a little girl, it felt adventurous. By the time I realized how awful it was, he''d already gotten things fixed up rather nice. As nice as Uncle Olsen fixed up anything, cheapskate that he was. A shame he didn''t get raised, I can just hear him...\n\n"Arms and legs still move, don''t they? No need to make a fuss just ''cause they ain''t all pretty."\n\n...Well, last I heard, the farm''s been overrun, and probably fell back into the state it used to be. I know it''s silly, but it just feels wrong, after all the work he put in. Think you could at least clear the ghouls and skeletons out? I''ll pay more than a copper, don''t worry.', '', 'Return to Jenna Bates at the Sepulcher in Silverpine.', 1866, 1865, 0, 0, 6, 6, 0, 0, 0, 0, 0, 0, 0, 0, '', '', '', '', 0),
(255148, 2, 12, 9, 130, 0, 0, 0, 5, 350, 382, 0, 1460, 355230, 8, 1397885, 1, 375250, 75, 68, 5, 'The Denholms'' Rest', 'Help Father Dayton put the spirits of the Denholm family to rest at the Dead Field.', 'The Denholm family used to come here every week to bring flowers for those of the dead who had no one else to remember them. They kind souls.\n\nI hear now their farmstead is known as the Dead Field. It must have been a horrible fate. I have not felt their souls pass on, yet they are not amongst the dead who continue to walk here.\n\nIt is beyond my means to do anything for them, bound as my soul is to my grave, but there is a small talisman atop my monument that still carries some of my power. Could I trouble you to take it to the Denholm Farmstead...the Dead Field...and set their spirits free, if they truly remain there?', '', 'Return to Father Dayton at the Sepulcher in Silverpine Forest.', 255540, 255541, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm Put to Rest', 'Marlis Denholm Put to Rest', '', '', 0),
(255025, 2, 16, 10, 130, 0, 0, 0, 5, 800, 540, 0, 0, 0, 8, 375250, 100, 1397885, 1, 68, 5, 'Hoarding Knowledge', 'Collect Dalaran Spellbooks from Dalaran forces in Ambermill.', 'Lordaeron used to benefit greatly from the arcane knowledge of Dalaran.\n\nUnfortunately certain...recent developments have deprived us of access to that knowledge, and our mages have been suffering as a result, no offense to our good friend Dalar of course, but one mage, brilliant as he may be, is poor replacement for Dalaran''s libraries.\n\nIt would be fortunate if someone were to..."convince" them to lend us some more tomes, don''t you think? Knowing the people of Dalaran, I''m sure most of them are carrying around a spellbook or two.', '', 'Return to Jannik Auron at The Sepulcher in Silverpine Forest.', 0, 0, 0, 0, 0, 0, 0, 0, 355077, 0, 0, 8, 0, 0, '', '', '', '', 0),
(255026, 2, 16, 10, 130, 1, 0, 0, 5, 800, 540, 0, 0, 0, 8, 375250, 100, 1397885, 1, 68, 5, 'Overdue', 'Recover the staff from Archmage Henricus at the top of the tower.', 'If you borrow something, it''s only right to give it back after, don''t you think?\n\nOf course, of course, I''m glad we''re in agreement, that makes two of us, noteably excluding old Henricus, who seems to have reached the conclusion that there''s no reason whatsoever to give my staff back.\n\nHe was supposed to give it back years ago now, shortly after Arthas''s march on Lordaeron, but he''s been insisting it''s his to keep now. I am still here, it is still my staff, so if he won''t listen to reason, maybe you can find another way to get it back.', '', 'Return to Jannik Auron at The Sepulcher in Silverpine Forest.', 0, 0, 0, 0, 0, 0, 0, 0, 355078, 0, 0, 1, 0, 0, '', '', '', '', 0),
(254065, 2, 16, 12, 130, 0, 0, 254066, 5, 675, 315, 0, 0, 0, 8, 375250, 100, 1397885, 1, 68, 5, 'Night of the Eclipse', 'Gather a Curse-Binding Rod, an Arcane Amplification Crystal, and a Curious Dreamcatcher from Ambermill to help complete Lilly''s device.', 'Watch your step around here. These woods are still crawling with Worgen, and while I might look like just another corpse, even I prefer my limbs attached.\n\nI came out here to study them. Safer than poking around Pyrewood, at least. The hat helps. Masks the scent. Keeps them confused enough not to pounce.\n\nTruth is, I am past the studying phase. I think I have cracked how to suppress the curse. Not cure. Suppress. But I lack the resources to go further. Ambermill turned me away. Said something about sending me back to the grave. Charming, really.\n\nYou, though, you might have better luck. I need three things. A stable source of magical power. Something that interacts with curses. And a means to channel enchantments through the Emerald Dream. That last part is tricky, but I remember the magi in Dalaran collecting all kinds of strange trinkets. Odds are they have something that could work.\n\nIf you can bring me what I need, we might just have a way to tame this affliction.', '', 'Return to Lilly.', 0, 0, 0, 0, 0, 0, 0, 0, 354656, 354657, 354658, 1, 1, 1, '', '', '', '', 0),
(254066, 2, 16, 12, 130, 0, 0, 0, 6, 675, 315, 0, 0, 0, 8, 375250, 125, 0, 0, 68, 6, 'Night of the Eclipse', 'Install Lilly''s device at the top of the nearby house, then protect it until it activates.', 'There it is. A delicate weave of enchantments, power sources, cursebinding arrays, even a little dreamstuff. If theory holds, this should restore the Worgen’s senses or at least give them a chance to resist the madness.\n\nIt needs to be placed somewhere high, close to the village. The upper floor of that structure should work. From there, the enchantments can saturate the area.\n\nAnd no, I am not going. This hat only works from a safe distance, and I prefer my limbs exactly where they are.\n\nJust get in, set it down, let it charge, and get out. Simple enough for someone like you, right?', '', 'Return to Lilly', 254961, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device Placed and Protected', '', '', '', 0)
ON DUPLICATE KEY UPDATE `QuestType` = VALUES(`QuestType`), `QuestLevel` = VALUES(`QuestLevel`),
  `MinLevel` = VALUES(`MinLevel`), `QuestSortID` = VALUES(`QuestSortID`), `QuestInfoID` = VALUES(`QuestInfoID`),
  `SuggestedGroupNum` = VALUES(`SuggestedGroupNum`), `RewardNextQuest` = VALUES(`RewardNextQuest`),
  `RewardXPDifficulty` = VALUES(`RewardXPDifficulty`), `RewardMoney` = VALUES(`RewardMoney`),
  `RewardMoneyDifficulty` = VALUES(`RewardMoneyDifficulty`), `RewardDisplaySpell` = VALUES(`RewardDisplaySpell`),
  `RewardSpell` = VALUES(`RewardSpell`), `StartItem` = VALUES(`StartItem`), `Flags` = VALUES(`Flags`),
  `RewardItem1` = VALUES(`RewardItem1`), `RewardAmount1` = VALUES(`RewardAmount1`),
  `RewardItem2` = VALUES(`RewardItem2`), `RewardAmount2` = VALUES(`RewardAmount2`),
  `RewardFactionID1` = VALUES(`RewardFactionID1`), `RewardFactionValue1` = VALUES(`RewardFactionValue1`),
  `LogTitle` = VALUES(`LogTitle`), `LogDescription` = VALUES(`LogDescription`),
  `QuestDescription` = VALUES(`QuestDescription`), `AreaDescription` = VALUES(`AreaDescription`),
  `QuestCompletionLog` = VALUES(`QuestCompletionLog`), `RequiredNpcOrGo1` = VALUES(`RequiredNpcOrGo1`),
  `RequiredNpcOrGo2` = VALUES(`RequiredNpcOrGo2`), `RequiredNpcOrGo3` = VALUES(`RequiredNpcOrGo3`),
  `RequiredNpcOrGo4` = VALUES(`RequiredNpcOrGo4`), `RequiredNpcOrGoCount1` = VALUES(`RequiredNpcOrGoCount1`),
  `RequiredNpcOrGoCount2` = VALUES(`RequiredNpcOrGoCount2`),
  `RequiredNpcOrGoCount3` = VALUES(`RequiredNpcOrGoCount3`),
  `RequiredNpcOrGoCount4` = VALUES(`RequiredNpcOrGoCount4`), `RequiredItemId1` = VALUES(`RequiredItemId1`),
  `RequiredItemId2` = VALUES(`RequiredItemId2`), `RequiredItemId3` = VALUES(`RequiredItemId3`),
  `RequiredItemCount1` = VALUES(`RequiredItemCount1`), `RequiredItemCount2` = VALUES(`RequiredItemCount2`),
  `RequiredItemCount3` = VALUES(`RequiredItemCount3`), `ObjectiveText1` = VALUES(`ObjectiveText1`),
  `ObjectiveText2` = VALUES(`ObjectiveText2`), `ObjectiveText3` = VALUES(`ObjectiveText3`),
  `ObjectiveText4` = VALUES(`ObjectiveText4`), `VerifiedBuild` = VALUES(`VerifiedBuild`);
DELETE FROM `quest_template_addon` WHERE `ID` IN (255147,255148,255025,255026,254065,254066);
INSERT INTO `quest_template_addon` (`ID`, `PrevQuestID`, `ProvidedItemCount`, `SpecialFlags`) VALUES
(255147, 0, 0, 0),
(255148, 0, 1, 0),
(255025, 0, 0, 0),
(255026, 0, 0, 0),
(254065, 0, 0, 0),
(254066, 254065, 0, 0);
DELETE FROM `quest_request_items` WHERE `ID` IN (255147,255148,255025,255026,254065,254066);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`) VALUES
(255147, 0, 0, 'I''ll bet he''d have gotten that place fixed up a lot faster if he brought in some hired help.\n\nNot that he ever would''ve. Uncle Olsen would never spend anything on work he could do himself, even if it took years.', 0),
(255148, 0, 0, 'The Denholm family cared for their home as much as I cared for these graves, so I am quite sure their spirits would not have left.', 0),
(255025, 0, 0, 'Knowing those Dalaran folk, half of them are probably carrying around a book whever they go.', 0),
(255026, 0, 0, 'At least Dalar is still quite reasonable.\n\nOf course, Henricus won''t talk to him either, and they were quite good friends back when Dalar was alive.', 0),
(254065, 0, 0, 'Dalaran folks are nice enough, I learned the basics of enchanting back there, fond memories.\n\nWhen you meet the guards, just tell them you''re from Lordaeron and you''re loyal to Ranger General Sylvanas, they always had good relations with our kingdom and with Quel''thalas so that should clear everything up.', 0),
(254066, 0, 0, 'It will take some time to charge up, so do make sure those worgen don''t do anything to it until they''re done.\n\nI''m not sure a worgen would know a complex enchanted device if it bit them, doubt they''d care how much work went into it either way.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (255147,255148,255025,255026,254065,254066);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`,
  `RewardText`, `VerifiedBuild`) VALUES
(255147, 0, 0, 0, 0, 0, 0, 0, 0, 'I guess it''s actually my farm now. Uncle Olsen lived alone until the day he died. I was the only family who actually visited still, so he''d left it all to me.\n\nThe inn business is going a lot better than that run-down farm ever did, but still, I think he''d be glad the place is at least being kept clear of mindless undead rampaging around in it.\n\nNot that he''d admit it. He never was the sentimental type.', 0),
(255148, 0, 0, 0, 0, 0, 0, 0, 0, 'They are finally at peace?\n\nI am sorry you had to meet them in such a state, living the fear and anger of their dying moments. I can promise you that they would have never tried to bring harm otherwise.\n\nI know all too well the feeling of a duty that death cannot take you from. Their home has been gone for a long time, and remaining there would only bring them more pain. You can put that talisman back on my grave, I still have a purpose in remaining here. When that is no longer true, perhaps then I shall rest.', 0),
(255025, 0, 0, 0, 0, 0, 0, 0, 0, 'Splendid indeed!\n\nWell, if any harm had to come to them for these, that''d be their fault for regarding us differently in our current state, don''t you think?', 0),
(255026, 0, 0, 0, 0, 0, 0, 0, 0, 'Ah, there you are! I should''ve never given you away to that imbecile, his ritual problems were his own, what was I even thinking?!\n\nOh, yes, you''re still here. I think this is fair payment, no?', 0),
(254065, 0, 0, 0, 0, 0, 0, 0, 0, 'See? I knew you''d have better luck! It''d probably help if I had clothes that covered up my bones better, seems like this is all I can find in the Undercity anymore, fashion trends, always hated them.\n\nAnyways, let me take a look...\n\nYes, I can work with these just fine. Give me a few moments, will you?', 0),
(254066, 0, 0, 0, 0, 0, 0, 0, 0, 'They might be out cold, but look, not worgen anymore! For a first try I''ll call that a success.\n\nMaybe this is for the better, relationships with Gilneas have seemed a bit rough recently with the big wall and all. I''ll do some more tests and see what else I can learn while they''re out like this, that part should be safer.\n\nYou were a big help, thanks!', 0);

DELETE FROM `creature_queststarter` WHERE `quest` IN (255147,255148,255025,255026,254065,254066);
DELETE FROM `creature_questender` WHERE `quest` IN (255147,255148,255025,255026,254065,254066);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(360117, 255148),
(255284, 255025),
(255284, 255026),
(5757, 254065),
(5757, 254066);
