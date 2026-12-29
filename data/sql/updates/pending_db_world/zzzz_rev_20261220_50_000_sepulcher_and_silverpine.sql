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

-- Silverpine quest objectives, spawns, encounters and local NPCs.

-- Creatures. Names, subnames, types, ranks and health from the realm creaturecache or the client Creature.dbc.
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `family`, `type`, `type_flags`, `lootid`, `mingold`, `maxgold`, `AIName`, `HealthModifier`, `ManaModifier`, `RegenHealth`, `flags_extra`, `VerifiedBuild`) VALUES
(360121, 'Jenna Bates', NULL, 0, 15, 15, 68, 2, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(255540, 'Alkuin Denholm', NULL, 0, 11, 11, 35, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 134217728, 0, 0, 0, 'SmartAI', 1.912, 1, 1, 0, 0),
(255541, 'Marlis Denholm', NULL, 0, 11, 11, 35, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 134217728, 0, 0, 0, 'SmartAI', 1.912, 1, 1, 0, 0),
(255285, 'Archmage Henricus', NULL, 0, 15, 15, 76, 0, 1, 1, 2000, 2000, 8, 0, 2048, 0, 7, 0, 255285, 22, 48, 'SmartAI', 6, 5, 1, 0, 0),
(254029, 'Arkorius', NULL, 0, 16, 16, 76, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 254029, 0, 0, '', 1.31, 1, 1, 0, 0),
(254962, 'Lilly''s Device', 'Worgen Suppression Enchantment', 0, 16, 16, 98, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 0, 0, 0, 0, 0, 'SmartAI', 3, 1, 0, 64, 0),
(254964, 'Amarion', 'Moonrage Packleader', 0, 16, 16, 24, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, 'SmartAI', 2.4, 1, 1, 64, 0),
(254965, 'Moonrage Worgen', NULL, 0, 14, 15, 24, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 0.4, 1, 1, 64, 0),
(254967, 'Gilnean Villager', NULL, 254967, 15, 15, 35, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, 'SmartAI', 1.3, 1, 1, 0, 0),
(500336, 'Apothecary Janice', NULL, 500336, 15, 15, 68, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.02, 1, 1, 0, 0),
(360008, 'Vivian Florentine', 'First Aid Trainer', 360008, 15, 15, 68, 81, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.136, 1, 1, 0, 0),
(500337, 'Marcie', 'Scrolls Vendor', 0, 15, 15, 68, 128, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.02, 1, 1, 0, 0),
(360002, 'Marcus Finch', NULL, 0, 17, 17, 68, 0, 0, 1, 2000, 2000, 8, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.328, 1, 1, 0, 0),
(500335, 'Dalton Grimframe', 'Enchanting Trainer & Supplies', 0, 15, 15, 68, 128, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.02, 1, 1, 0, 0),
(360001, 'Domina Shadebinder', NULL, 360001, 21, 21, 68, 1, 0, 1, 2000, 2000, 8, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.448, 1, 1, 0, 0),
(360004, 'Gordon Drest', NULL, 360004, 14, 14, 68, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360007, 'Thalia Darkrend', NULL, 360007, 14, 14, 68, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360018, 'Sierra Mogart', 'Food & Drink', 360018, 14, 14, 68, 129, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.336, 1, 1, 0, 0),
(360003, 'Chemist Glinda Vought', 'Alchemy Trainer', 0, 30, 30, 68, 80, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.328, 1, 1, 0, 0),
(360017, 'Father Killian', NULL, 360017, 45, 45, 68, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360118, 'Brother Greyson', NULL, 360118, 15, 15, 68, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360119, 'Sister Florence', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360120, 'Exhausted Adventurer', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360122, 'Ghoulish Altar Boy', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360123, 'Suspicious Remains', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(361226, '"Cuddles"', NULL, 0, 45, 45, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1, 1, 1, 0, 0),
(361229, 'Fodder', NULL, 0, 15, 15, 68, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1, 1, 1, 0, 0),
(500340, 'Silverpine Scientist', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.02, 1, 1, 0, 0),
(500338, 'Verminister Nibblewhisker', 'Rat Vendor', 0, 15, 15, 68, 128, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.02, 1, 1, 0, 0),
(360009, 'Groundskeeper Moriarty', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360011, 'William Bentley', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360013, 'Aliana Treese', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360016, 'Frederick Lind', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(764544, 'Troubled Fisherman', NULL, 0, 30, 30, 35, 0, 3, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 3, 1, 1, 0, 0),
(449255, 'Marcel Holloway', NULL, 0, 14, 14, 68, 4224, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1, 1, 1, 0, 0) ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `subname` = VALUES(`subname`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `rank` = VALUES(`rank`), `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `family` = VALUES(`family`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`), `AIName` = VALUES(`AIName`), `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`), `RegenHealth` = VALUES(`RegenHealth`), `flags_extra` = VALUES(`flags_extra`), `VerifiedBuild` = VALUES(`VerifiedBuild`);
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 500341 AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 500341 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(500341, 0, 0, 0, 1, 0, 100, 0, 1500, 4000, 2500, 4500, 0, 0, 5, 36, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Silverpine Deathguard - Out of Combat - Play Emote Attack (training dummy)');
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (360121,255540,255541,255285,254029,254962,254964,254965,254967,500336,360008,500337,360002,500335,360001,360004,360007,360018,360003,360017,360118,360119,360120,360122,360123,361226,361229,500340,500338,360009,360011,360013,360016,764544,449255);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(360121, 0, 58, 1, 1, 0),
(255540, 0, 49, 1, 1, 0),
(255541, 0, 50, 1, 1, 0),
(255285, 0, 49, 1, 1, 0),
(254029, 0, 16838, 1, 1, 0),
(254962, 0, 407284, 0.3, 1, 0),
(254964, 0, 524, 1, 1, 0),
(254965, 0, 11180, 1, 1, 0),
(254967, 0, 254963, 1, 1, 0),
(500336, 0, 58, 1, 1, 0),
(360008, 0, 58, 1, 1, 0),
(500337, 0, 519, 1, 1, 0),
(360002, 0, 57, 1, 1, 0),
(500335, 0, 57, 1, 1, 0),
(360001, 0, 58, 1, 1, 0),
(360004, 0, 57, 1, 1, 0),
(360007, 0, 58, 1, 1, 0),
(360018, 0, 58, 1, 1, 0),
(360003, 0, 58, 1, 1, 0),
(360017, 0, 57, 1, 1, 0),
(360118, 0, 57, 1, 1, 0),
(360119, 0, 58, 1, 1, 0),
(360120, 0, 57, 1, 1, 0),
(360122, 0, 519, 1, 1, 0),
(360122, 1, 570, 1, 1, 0),
(360122, 2, 569, 1, 1, 0),
(360123, 0, 569, 1, 1, 0),
(361226, 0, 15961, 3, 1, 0),
(361229, 0, 137, 1, 1, 0),
(361229, 1, 987, 1, 1, 0),
(361229, 2, 570, 1, 1, 0),
(500340, 0, 57, 1, 1, 0),
(500338, 0, 57, 1, 1, 0),
(360009, 0, 57, 1, 1, 0),
(360011, 0, 57, 1, 1, 0),
(360013, 0, 58, 1, 1, 0),
(360016, 0, 57, 1, 1, 0),
(764544, 0, 49, 1, 1, 0),
(449255, 0, 1631, 1, 1, 0);

-- Looks rebuilt from footage or new designs (the live displays are not in the client).
DELETE FROM `creature_display_preset` WHERE `entry` IN (360121,255540,255541,255285,500336,360008,360002,500335,360001,360004,360007,360018,360003,360017,360118,360119,360120,500340,500338,360009,360011,360013,360016,764544);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`,
  `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`,
  `item_hands`, `item_back`, `item_tabard`) VALUES
(360121, 58, 5, 1, 1, 0, 2, 0, 9, 0, 0, 0, 0, 147271, 8792, 0, 10097, 6663, 0, 0, 0, 0),
(255540, 49, 1, 0, 1, 2, 3, 1, 4, 7, 0, 0, 0, 46125, 0, 0, 7025, 13153, 0, 0, 0, 0),
(255541, 50, 1, 1, 1, 1, 2, 4, 22, 0, 0, 0, 0, 0, 10025, 0, 0, 66193, 0, 0, 0, 0),
(255285, 49, 1, 0, 1, 3, 4, 3, 9, 2, 0, 12491, 13873, 0, 19487, 3306, 0, 16492, 0, 0, 0, 0),
(500336, 58, 5, 1, 1, 0, 0, 8, 11, 0, 0, 0, 0, 0, 16459, 0, 0, 0, 0, 0, 0, 0),
(360008, 58, 5, 1, 1, 6, 1, 2, 12, 0, 0, 0, 0, 0, 142384, 0, 142386, 142383, 0, 142385, 0, 0),
(360002, 57, 5, 0, 8, 0, 2, 1, 9, 0, 0, 34866, 14945, 0, 9679, 0, 0, 0, 0, 20496, 0, 0),
(500335, 57, 5, 0, 1, 0, 0, 3, 14, 0, 0, 0, 0, 0, 9670, 0, 0, 0, 0, 0, 0, 0),
(360001, 58, 5, 1, 1, 2, 3, 1, 11, 0, 0, 0, 0, 0, 167351, 0, 0, 0, 0, 167349, 0, 0),
(360004, 57, 5, 0, 1, 1, 3, 7, 4, 0, 0, 0, 0, 7889, 13227, 0, 7012, 0, 0, 0, 0, 0),
(360007, 58, 5, 1, 1, 4, 3, 2, 6, 0, 0, 23166, 0, 7947, 14483, 0, 13297, 11071, 0, 13390, 0, 0),
(360018, 58, 5, 1, 1, 22, 4, 9, 20, 0, 0, 0, 0, 147369, 78248, 0, 11064, 6663, 0, 0, 0, 0),
(360003, 58, 5, 1, 1, 2, 3, 8, 12, 0, 0, 0, 0, 5260, 88389, 2201, 1174, 13153, 0, 15993, 0, 0),
(360017, 57, 5, 0, 1, 3, 4, 0, 14, 0, 0, 0, 21185, 0, 21227, 0, 21234, 21230, 0, 21229, 0, 52440),
(360118, 57, 5, 0, 1, 2, 6, 0, 14, 0, 0, 0, 0, 0, 9673, 1238, 0, 13165, 0, 0, 0, 0),
(360119, 58, 5, 1, 1, 6, 5, 1, 7, 0, 0, 0, 0, 0, 16459, 0, 0, 0, 0, 0, 0, 0),
(360120, 57, 5, 0, 1, 3, 4, 4, 2, 0, 0, 0, 2176, 0, 10910, 11062, 11064, 11071, 0, 11063, 17880, 0),
(500340, 57, 5, 0, 1, 1, 4, 6, 13, 0, 0, 9300, 0, 0, 13054, 0, 0, 4211, 0, 15993, 0, 0),
(500338, 57, 5, 0, 1, 1, 2, 3, 9, 0, 0, 0, 0, 0, 66195, 0, 66200, 66190, 0, 0, 0, 0),
(360009, 57, 5, 0, 1, 8, 5, 4, 2, 0, 0, 0, 0, 9805, 10910, 0, 9399, 4211, 0, 0, 0, 0),
(360011, 57, 5, 0, 1, 3, 0, 3, 6, 0, 0, 0, 0, 9805, 6633, 0, 7025, 11071, 0, 0, 0, 0),
(360013, 58, 5, 1, 1, 2, 3, 4, 4, 0, 0, 0, 0, 0, 10025, 0, 0, 13198, 0, 0, 0, 0),
(360016, 57, 5, 0, 1, 2, 4, 5, 9, 0, 0, 0, 0, 7900, 6633, 0, 11166, 13198, 0, 0, 0, 0),
(764544, 49, 1, 0, 1, 3, 0, 2, 1, 0, 0, 7614, 0, 4617, 5010, 3408, 2897, 1098, 2161, 0, 0, 0);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (255540,255285,360002,360007,360017,360119,360009);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(255540, 1, 3335, 0, 0, 0),
(255285, 1, 2089482, 0, 0, 0),
(360002, 1, 2075719, 0, 0, 0),
(360007, 1, 3334, 0, 0, 0),
(360017, 1, 936, 0, 0, 0),
(360119, 1, 0, 13353, 0, 0),
(360009, 1, 3334, 0, 0, 0);

-- Say lines of the Denholm spirits (hqHRzjdCkS8 0:30-0:31 bubbles; SS 073126-190615).
DELETE FROM `creature_text` WHERE `CreatureID` IN (255540,255541);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(255540, 0, 0, 'More invaders?! You''ll never take my home!', 12, 0, 100, 0, 0, 0, 0, 0, 'Alkuin Denholm - Release Spirit'),
(255540, 1, 0, 'I lost it a long time ago...thank you...', 12, 0, 100, 0, 0, 0, 0, 0, 'Alkuin Denholm - put to rest'),
(255541, 0, 0, 'Are you the one who broke everything?! Get out!', 12, 0, 100, 0, 0, 0, 0, 0, 'Marlis Denholm - Release Spirit'),
(255541, 1, 0, 'So tired...I''ll rebuild after I rest a bit...', 12, 0, 100, 0, 0, 0, 0, 0, 'Marlis Denholm - put to rest');

-- Greetings from the realm npccache (live npc_text ids).
DELETE FROM `npc_text` WHERE `ID` IN (360001,360004,360007,360008,360017,360018,360118,500336,254256);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`) VALUES
(360001, 'Go away, I''m trying to concentrate...', 'Go away, I''m trying to concentrate...', 0, 0, 1),
(360004, 'My coffin was one of the unlucky ones that was robbed before I was brought back. I never had much to my name, just a decent pair of boots.$B$BBut truly, a man’s nothing without his boots.$B$BI never swung a sword in life, and but you can bet your hide I''m going to learn... I’ll be damned twice over if I don’t get my shoes back.', 'My coffin was one of the unlucky ones that was robbed before I was brought back. I never had much to my name, just a decent pair of boots.$B$BBut truly, a man’s nothing without his boots.$B$BI never swung a sword in life, and but you can bet your hide I''m going to learn... I’ll be damned twice over if I don’t get my shoes back.', 0, 0, 1),
(360007, 'Hey now, I’m not looking for trouble. My coin might be a little dirty, but it spends the same as any other gold here.$B$BNo need to ask where it came from. I just… dig where others don’t bother. You’d be surprised what turns up, odd gems, forgotten things.$B$BTake these boots, for example. Never seen a pair this fine.$B$B…Just hope no one comes looking for them.', 'Hey now, I’m not looking for trouble. My coin might be a little dirty, but it spends the same as any other gold here.$B$BNo need to ask where it came from. I just… dig where others don’t bother. You’d be surprised what turns up, odd gems, forgotten things.$B$BTake these boots, for example. Never seen a pair this fine.$B$B…Just hope no one comes looking for them.', 0, 0, 1),
(360008, 'Those hooligans from the Royal Apothecary Society think they can walk in here and do as they please.$B$BTwo of those buffoons stormed into my tent with an injured man between them and promptly kicked me out! Out of my OWN tent, with my OWN supplies.$B$BThe nerve.$B$BI assume they’re now rummaging through my most expensive items trying to fix whatever “experiment gone wrong” they pulled out of that crypt… though of course, no one bothers to tell me anything.$B$BI just hope that man is alright.', 'Those hooligans from the Royal Apothecary Society think they can walk in here and do as they please.$B$BTwo of those buffoons stormed into my tent with an injured man between them and promptly kicked me out! Out of my OWN tent, with my OWN supplies.$B$BThe nerve.$B$BI assume they’re now rummaging through my most expensive items trying to fix whatever “experiment gone wrong” they pulled out of that crypt… though of course, no one bothers to tell me anything.$B$BI just hope that man is alright.', 0, 0, 1),
(360017, 'This… is my grave.$B$BTo think I once earned a place upon this respected hill is nothing short of astonishing.$B$BYet this plaque feels like a mockery of my undeath.$B$BMy battles are never over and I shall know no eternal rest.', 'This… is my grave.$B$BTo think I once earned a place upon this respected hill is nothing short of astonishing.$B$BYet this plaque feels like a mockery of my undeath.$B$BMy battles are never over and I shall know no eternal rest.', 0, 0, 1),
(360018, 'I swear on the Dark Lady''s blackened heart, that none of this is rotted, moldy, or plagued.', 'I swear on the Dark Lady''s blackened heart, that none of this is rotted, moldy, or plagued.', 0, 0, 1),
(360118, 'Clear off, $R.', 'Clear off, $R.', 0, 0, 1),
(500336, 'Not now, I''m busy and you''re in my way.', 'Not now, I''m busy and you''re in my way.', 0, 0, 1),
(254256, 'The forsaken, t-they''re everywhere.', 'The forsaken, t-they''re everywhere.', 0, 0, 1);
DELETE FROM `gossip_menu` WHERE `MenuID` IN (360001,360004,360007,360008,360017,360018,360118,500336,254967);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(360001, 360001),
(360004, 360004),
(360007, 360007),
(360008, 360008),
(360017, 360017),
(360018, 360018),
(360118, 360118),
(500336, 500336),
(254967, 254256);
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (360008,360018);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(360008, 0, 3, 'Train me.', 3266, 5, 16, 0, 0, 0, 0, '', 0, 0),
(360018, 0, 1, 'I want to browse your goods', 3370, 3, 128, 0, 0, 0, 0, '', 0, 0);

-- Trainers: the stock Undercity first aid (83) and alchemy (67) lists.
DELETE FROM `creature_default_trainer` WHERE `CreatureId` IN (360008,360003);
INSERT INTO `creature_default_trainer` (`CreatureId`, `TrainerId`) VALUES
(360008, 83),
(360003, 67);
-- Vendors: Sierra and Marcie from live merchant windows, Dalton and Nibblewhisker from the Exiles export.
DELETE FROM `npc_vendor` WHERE `entry` IN (360018,500337,500335,500338);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(360018, 0, 1179, 0, 0, 0, 0),
(360018, 1, 1205, 0, 0, 0, 0),
(360018, 2, 4605, 0, 0, 0, 0),
(360018, 3, 4606, 0, 0, 0, 0),
(360018, 4, 772065, 0, 0, 0, 0),
(360018, 5, 772066, 0, 0, 0, 0),
(360018, 6, 772067, 0, 0, 0, 0),
(500337, 0, 1711, 0, 0, 0, 0),
(500337, 1, 3013, 0, 0, 0, 0),
(500337, 2, 3012, 0, 0, 0, 0),
(500337, 3, 1712, 0, 0, 0, 0),
(500337, 4, 955, 0, 0, 0, 0),
(500335, 0, 52510, 0, 0, 0, 0),
(500335, 1, 52511, 0, 0, 0, 0),
(500338, 0, 23015, 0, 0, 0, 0);

-- Objects from the realm gameobjectcache.
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(254680, 3, 10, 'Collector''s Chest', '', 'Looting', '', 1, 43, 254680, 0, 0, 0, 0, 0, 0, 254065, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(254681, 3, 188487, 'Curse-Binding Rod', '', 'Looting', '', 1, 43, 254681, 0, 0, 0, 0, 0, 0, 254065, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(254682, 10, 980926, 'Device Installation Point', '', 'Setting Up', '', 1, 1689, 254066, 0, 45000, 0, 1, 45, 0, 0, 0, 355196, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, '', '', 0),
(255079, 9, 66377, 'Memorial Plaque', '', '', '', 1, 20031, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, '', '', 0),
(99021, 5, 1009682, 'Cart undead RPG PROP', '', 'Inspecting', '', 1, 43, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(99022, 5, 1074449, 'Pouch RPG PROP', '', 'Inspecting', '', 0.99, 43, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(326569, 5, 518, 'Sepulcher Target Dummy', '', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(326568, 5, 220009, 'Sepulcher Warlock Circle', '', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(326553, 5, 220003, 'Sepulcher Tesla Coil', '', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(326543, 5, 112185, 'Sepulcher Green Vat', '', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(326547, 5, 220001, 'Sepulcher Orange Vat', '', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(326545, 5, 11359, 'Sepulcher Green BodyJar', '', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(326552, 5, 220002, 'Sepulcher Hanging Cage', '', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0) ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `IconName` = VALUES(`IconName`), `castBarCaption` = VALUES(`castBarCaption`), `unk1` = VALUES(`unk1`), `size` = VALUES(`size`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`), `Data2` = VALUES(`Data2`), `Data3` = VALUES(`Data3`), `Data4` = VALUES(`Data4`), `Data5` = VALUES(`Data5`), `Data6` = VALUES(`Data6`), `Data7` = VALUES(`Data7`), `Data8` = VALUES(`Data8`), `Data9` = VALUES(`Data9`), `Data10` = VALUES(`Data10`), `Data11` = VALUES(`Data11`), `Data12` = VALUES(`Data12`), `Data13` = VALUES(`Data13`), `Data14` = VALUES(`Data14`), `Data15` = VALUES(`Data15`), `Data16` = VALUES(`Data16`), `Data17` = VALUES(`Data17`), `Data18` = VALUES(`Data18`), `Data19` = VALUES(`Data19`), `Data20` = VALUES(`Data20`), `Data21` = VALUES(`Data21`), `Data22` = VALUES(`Data22`), `Data23` = VALUES(`Data23`), `AIName` = VALUES(`AIName`), `ScriptName` = VALUES(`ScriptName`), `VerifiedBuild` = VALUES(`VerifiedBuild`);
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (254680,254681,254682);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`) VALUES
(254680, 0, 4, 0, 0, 0, 0, 0, 0),
(254681, 0, 4, 0, 0, 0, 0, 0, 0),
(254682, 0, 4, 0, 0, 0, 0, 0, 0);
DELETE FROM `page_text` WHERE `ID` = 20031;
INSERT INTO `page_text` (`ID`, `Text`, `NextPageID`, `VerifiedBuild`) VALUES
(20031, 'Here lies Father Killian,\n\nMay his battles to safeguard Lordaeron finally be at an end.', 0, 0);

-- Loot. Spellbook and staff drop chances estimated from comparable drops and footage.
DELETE FROM `creature_loot_template` WHERE (`Entry` = 1867 AND `Item` IN (355077)) OR
  (`Entry` = 1888 AND `Item` IN (355077)) OR
  (`Entry` = 1889 AND `Item` IN (355077)) OR
  (`Entry` = 1912 AND `Item` IN (355077)) OR
  (`Entry` = 1913 AND `Item` IN (355077)) OR
  (`Entry` = 1914 AND `Item` IN (355077)) OR
  (`Entry` = 1915 AND `Item` IN (355077)) OR
  (`Entry` = 1920 AND `Item` IN (355077)) OR
  (`Entry` = 2120 AND `Item` IN (355077)) OR
  (`Entry` = 254029 AND `Item` IN (354657)) OR
  (`Entry` = 255285 AND `Item` IN (1,414,1179,2589,2592,5110,355078));
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(1867, 355077, 0, 40, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(1888, 355077, 0, 40, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(1889, 355077, 0, 40, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(1912, 355077, 0, 40, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(1913, 355077, 0, 40, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(1914, 355077, 0, 40, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(1915, 355077, 0, 40, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(1920, 355077, 0, 100, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(2120, 355077, 0, 100, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(255285, 355078, 0, 100, 1, 1, 0, 1, 1, 'Archmage Henricus - Jannik''s Staff - quest 255026'),
(255285, 1, 1000115, 0, 0, 1, 5, 1, 1, 'Archmage Henricus - World Loot Level 15'),
(255285, 414, 0, 4.355, 0, 1, 0, 1, 1, 'Archmage Henricus - Dalaran Sharp'),
(255285, 1179, 0, 2.194, 0, 1, 0, 1, 1, 'Archmage Henricus - Ice Cold Milk'),
(255285, 2589, 0, 17.985, 0, 1, 0, 1, 3, 'Archmage Henricus - Linen Cloth'),
(255285, 2592, 0, 21.277, 0, 1, 0, 1, 2, 'Archmage Henricus - Wool Cloth'),
(255285, 5110, 0, 4, 0, 1, 0, 1, 1, 'Archmage Henricus - Dalaran Wizard''s Robe'),
(254029, 354657, 0, 100, 1, 1, 0, 1, 1, 'Arkorius - Arcane Amplification Crystal - quest 254065');
DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (254680,254681);
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(254680, 354658, 0, 100, 1, 1, 0, 1, 1, 'Collector''s Chest - Curious Dreamcatcher - quest 254065'),
(254681, 354656, 0, 100, 1, 1, 0, 1, 1, 'Curse-Binding Rod - Curse-Binding Rod - quest 254065');

DELETE FROM `creature` WHERE `guid` BETWEEN 12105100 AND 12105104 OR `guid` BETWEEN 12105107 AND 12105134 OR `guid` BETWEEN 12105136 AND 12105142;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`,
  `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`,
  `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12105100, 360121, 0, 0, 0, 1, 1, 0, 429.986, 1624.29, 141.882, 0.62, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Jenna Bates (inn)'),
(12105101, 255540, 0, 0, 0, 1, 1, 1, 1057.92, 1601.58, 29.064, 3.1, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Alkuin Denholm (Dead Field barn)'),
(12105102, 255541, 0, 0, 0, 1, 1, 0, 1008.06, 1562.41, 34.03, 0.6, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Marlis Denholm (Dead Field hay loft)'),
(12105103, 255285, 0, 0, 0, 1, 1, 1, -226.2, 1123.2, 97.52, 2.8, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Archmage Henricus (Ambermill tower top)'),
(12105104, 254029, 0, 0, 0, 1, 1, 0, -47.41, 874.45, 65.784, 1.6, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Arkorius (lumbermill)'),
(12105107, 500336, 0, 0, 0, 1, 1, 0, 463.5, 1546.5, 131.26, 2.2, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Apothecary Janice (first-aid tent)'),
(12105108, 360008, 0, 0, 0, 1, 1, 0, 467.5, 1543, 130.5, 2.6, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Vivian Florentine (outside her tent)'),
(12105109, 500337, 0, 0, 0, 1, 1, 0, 582, 1628, 94.45, 0.3, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Marcie (crypt library)'),
(12105110, 360002, 0, 0, 0, 1, 1, 1, 588, 1632, 94.45, 3.6, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Marcus Finch (crypt library)'),
(12105111, 500335, 0, 0, 0, 1, 1, 0, 586, 1604, 94.45, 1.6, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Dalton Grimframe (library stairs)'),
(12105112, 360001, 0, 0, 0, 1, 1, 0, 533.7, 1535.3, 134.7, 0.1, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Domina Shadebinder (rune circle)'),
(12105113, 360004, 0, 0, 0, 1, 1, 0, 553.8, 1537.8, 134.78, 5.2, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Gordon Drest (Morghast''s counter)'),
(12105114, 360007, 0, 0, 0, 1, 1, 1, 456, 1533, 131.89, 5, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Thalia Darkrend (book stall)'),
(12105115, 360018, 0, 0, 0, 1, 1, 0, 563.2, 1602, 131.65, 3.1, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Sierra Mogart (food stall)'),
(12105116, 360003, 0, 0, 0, 1, 1, 0, 579.5, 1599.4, 132.02, 4.7, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Chemist Glinda Vought (alchemy tent)'),
(12105117, 360017, 0, 0, 0, 1, 1, 1, 545.3, 1653.6, 137.34, 0.882, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Father Killian (by his obelisk)'),
(12105118, 360118, 0, 0, 0, 1, 1, 0, 535.5, 1421.5, 100.94, 1.5, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Brother Greyson (chapel)'),
(12105119, 360119, 0, 0, 0, 1, 1, 1, 486, 1543, 127.95, 3.8, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Sister Florence (road)'),
(12105120, 360120, 0, 0, 0, 1, 1, 0, 426, 1619.5, 146.88, 1.96, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Exhausted Adventurer (inn upper floor)'),
(12105121, 360122, 0, 0, 0, 1, 1, 0, 533.5, 1424.5, 100.94, 0.8, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Ghoulish Altar Boy (chapel)'),
(12105122, 360123, 0, 0, 0, 1, 1, 0, 540, 1427, 100.94, 2, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Suspicious Remains (chapel)'),
(12105123, 361226, 0, 0, 0, 1, 1, 0, 533.5, 1713, 103.48, 4.7, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, '"Cuddles" (crypt operation hall)'),
(12105124, 361229, 0, 0, 0, 1, 1, 0, 540, 1693, 103.31, 2.1, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Fodder (crypt operation hall)'),
(12105125, 361229, 0, 0, 0, 1, 1, 0, 541.8, 1694.5, 103.31, 2.9, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Fodder (crypt operation hall)'),
(12105126, 361229, 0, 0, 0, 1, 1, 0, 538.6, 1695.2, 103.36, 4.2, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Fodder (crypt operation hall)'),
(12105127, 500341, 0, 0, 0, 1, 1, 0, 576.8, 1677, 94.35, 2.85, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard (training hall)'),
(12105128, 500341, 0, 0, 0, 1, 1, 0, 576.8, 1689.5, 94.35, 2.805, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard (training hall)'),
(12105129, 500341, 0, 0, 0, 1, 1, 0, 576.3, 1711, 94.35, 2.743, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard (training hall)'),
(12105130, 500341, 0, 0, 0, 1, 1, 0, 588.8, 1673.5, 94.42, 6.038, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard (training hall)'),
(12105131, 500341, 0, 0, 0, 1, 1, 0, 589, 1696, 94.35, 0.291, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard (training hall)'),
(12105132, 500341, 0, 0, 0, 1, 1, 0, 588.6, 1708, 94.35, 0.245, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard (training hall)'),
(12105133, 500340, 0, 0, 0, 1, 1, 0, 636, 1670, 94.16, 1.4, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Scientist (crypt north wing)'),
(12105134, 500338, 0, 0, 0, 1, 1, 0, 582.8, 1681.8, 94.35, 4.7, 300, 0, 0, 0, 0, 2, 0, 0, 0, '', 0, 0, 'Verminister Nibblewhisker (walks the crypt)'),
(12105136, 360009, 0, 0, 0, 1, 1, 1, 510, 1607.5, 126.63, 4.1, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Groundskeeper Moriarty (lower graveyard)'),
(12105137, 360011, 0, 0, 0, 1, 1, 0, 499, 1610.5, 126.61, 5.6, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'William Bentley (lower graveyard)'),
(12105138, 360013, 0, 0, 0, 1, 1, 0, 516.5, 1596, 127.33, 2.6, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Aliana Treese (lower graveyard)'),
(12105139, 360016, 0, 0, 0, 1, 1, 0, 508, 1589.5, 127.34, 1.2, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Frederick Lind (lower graveyard)'),
(12105140, 764544, 0, 0, 0, 1, 1, 0, 1185, 1048.2, 34.39, 1.9, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Troubled Fisherman (The Shining Strand)'),
(12105141, 449255, 0, 0, 0, 1, 1, 0, 131, 1286, 69.56, 3, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Marcel Holloway (road by Olsen''s Farthing)'),
(12105142, 12342, 0, 0, 0, 1, 1, 0, 127.5, 1289, 69.43, 3, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Brown Skeletal Horse (Marcel Holloway''s wagon)');
DELETE FROM `creature_addon` WHERE `guid` IN (12105120,12105122,12105134);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12105120, 0, 0, 1, 1, 0, 0, ''),
(12105122, 0, 0, 7, 1, 0, 0, ''),
(12105134, 121051340, 0, 0, 1, 0, 0, '');
DELETE FROM `waypoint_data` WHERE `id` = 121051340;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(121051340, 1, 582.8, 1681.8, 94.35, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 2, 582.8, 1673.4, 94.38, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 3, 582.8, 1669.2, 94.51, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 4, 585.6, 1665, 94.53, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 5, 585.6, 1660.8, 94.52, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 6, 591.2, 1660.8, 94.46, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 7, 596.8, 1660.8, 94.4, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 8, 602.4, 1660.8, 94.31, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 9, 608, 1660.8, 94.2, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 10, 613.6, 1660.8, 94.16, NULL, 0, 6000, 0, 0, 0, 100, 0),
(121051340, 11, 599.6, 1660.8, 94.36, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 12, 588.4, 1660.8, 94.49, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 13, 580, 1656.6, 94.53, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 14, 568.8, 1656.6, 94.4, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 15, 577.2, 1660.8, 94.51, NULL, 0, 6000, 0, 0, 0, 100, 0),
(121051340, 16, 582.8, 1660.8, 94.53, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 17, 582.8, 1665, 94.53, NULL, 0, 0, 0, 0, 0, 100, 0);
DELETE FROM `gameobject` WHERE `guid` BETWEEN 12105101 AND 12105114;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
  `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12105101, 326569, 0, 0, 0, 1, 1, 574.8, 1677.6, 94.35, 5.992, 0, 0, 0.145, -0.989, 300, 0, 1, '', 0, 'Sepulcher Target Dummy (training hall)'),
(12105102, 326569, 0, 0, 0, 1, 1, 574.8, 1690.2, 94.35, 5.947, 0, 0, 0.167, -0.986, 300, 0, 1, '', 0, 'Sepulcher Target Dummy (training hall)'),
(12105103, 326569, 0, 0, 0, 1, 1, 574.4, 1711.8, 94.35, 5.885, 0, 0, 0.198, -0.98, 300, 0, 1, '', 0, 'Sepulcher Target Dummy (training hall)'),
(12105104, 326569, 0, 0, 0, 1, 1, 590.8, 1673, 94.43, 2.897, 0, 0, 0.993, 0.122, 300, 0, 1, '', 0, 'Sepulcher Target Dummy (training hall)'),
(12105105, 326569, 0, 0, 0, 1, 1, 591, 1696.6, 94.35, 3.433, 0, 0, 0.989, -0.145, 300, 0, 1, '', 0, 'Sepulcher Target Dummy (training hall)'),
(12105106, 326569, 0, 0, 0, 1, 1, 590.6, 1708.5, 94.35, 3.387, 0, 0, 0.992, -0.122, 300, 0, 1, '', 0, 'Sepulcher Target Dummy (training hall)'),
(12105107, 184724, 0, 0, 0, 1, 1, 582.5, 1692, 94.35, 0, 0, 0, 0, 1, 300, 0, 1, '', 0, 'Campfire (training hall)'),
(12105108, 255078, 0, 0, 0, 1, 1, 556.26, 1645.05, 138.6, 4.017, 0, 0, 0.906, -0.424, 300, 0, 1, '', 0, 'Memorial Plaque (Father Dayton''s obelisk)'),
(12105109, 255079, 0, 0, 0, 1, 1, 546.74, 1655.35, 138.6, 4.024, 0, 0, 0.904, -0.427, 300, 0, 1, '', 0, 'Memorial Plaque (Father Killian''s obelisk)'),
(12105110, 99021, 0, 0, 0, 1, 1, 771.107, 1349.32, 70.293, 0, 0, 0, 0, 1, 300, 0, 1, '', 0, 'Cart undead RPG PROP'),
(12105111, 99022, 0, 0, 0, 1, 1, 772.893, 1350.05, 71.135, 0, 0, 0, 0, 1, 300, 0, 1, '', 0, 'Pouch RPG PROP'),
(12105112, 254680, 0, 0, 0, 1, 1, -215.648, 813.574, 75.426, 0, 0, 0, 0, 1, 60, 100, 1, '', 0, 'Collector''s Chest (254065)'),
(12105113, 254681, 0, 0, 0, 1, 1, 61.301, 778.367, 70.082, 0, 0, 0, 0, 1, 60, 100, 1, '', 0, 'Curse-Binding Rod (254065)'),
(12105114, 254682, 0, 0, 0, 1, 1, 217.088, 1625.49, 152.215, 0, 0, 0, 0, 1, 60, 0, 1, '', 0, 'Device Installation Point (254066)');

-- Release Spirit (355837) reaches only the Denholm spirits; Lilly's Device appears on the install point.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 355837;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 355837, 0, 0, 31, 0, 3, 255540, 0, 0, 0, 0, '', 'Release Spirit - Alkuin Denholm'),
(13, 1, 355837, 0, 1, 31, 0, 3, 255541, 0, 0, 0, 0, '', 'Release Spirit - Marlis Denholm');
DELETE FROM `spell_target_position` WHERE `ID` = 355197 AND `EffectIndex` = 0;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(355197, 0, 0, 217.088, 1625.49, 151.827, 0, 0);

DELETE FROM `smart_scripts` WHERE (`entryorguid` = 255540 AND `source_type` = 0) OR
  (`entryorguid` = 255541 AND `source_type` = 0) OR
  (`entryorguid` = 255285 AND `source_type` = 0) OR
  (`entryorguid` = 254962 AND `source_type` = 0) OR
  (`entryorguid` = 25496200 AND `source_type` = 9) OR
  (`entryorguid` = 254964 AND `source_type` = 0) OR
  (`entryorguid` = 254967 AND `source_type` = 0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(255540, 0, 0, 1, 8, 0, 100, 0, 355837, 0, 0, 0, 0, 0, 2, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - On Spellhit Release Spirit - Set Faction Hostile'),
(255540, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - Linked - Say Line 0'),
(255540, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - Linked - Store Invoker'),
(255540, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 42, 0, 50, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - Linked - Set Invincibility 50%'),
(255540, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - Linked - Attack Invoker'),
(255540, 0, 5, 6, 2, 0, 100, 0, 0, 50, 5000, 5000, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - Between 0-50% Health - Restore Faction'),
(255540, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - Linked - Say Line 1'),
(255540, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 255540, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - Linked - Quest Credit to Stored Player'),
(255540, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - Linked - Evade'),
(255541, 0, 0, 1, 8, 0, 100, 0, 355837, 0, 0, 0, 0, 0, 2, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - On Spellhit Release Spirit - Set Faction Hostile'),
(255541, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - Linked - Say Line 0'),
(255541, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - Linked - Store Invoker'),
(255541, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 42, 0, 50, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - Linked - Set Invincibility 50%'),
(255541, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - Linked - Attack Invoker'),
(255541, 0, 5, 6, 2, 0, 100, 0, 0, 50, 5000, 5000, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - Between 0-50% Health - Restore Faction'),
(255541, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - Linked - Say Line 1'),
(255541, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 255541, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - Linked - Quest Credit to Stored Player'),
(255541, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - Linked - Evade'),
(255285, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3400, 4800, 0, 0, 11, 13748, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Henricus - In Combat - Cast Arcane Bolt'),
(254962, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 25496200, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device - Just Summoned - Run Event'),
(254962, 0, 1, 2, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 254965, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device - On Death - Despawn Moonrage Worgen'),
(254962, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 254964, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device - Linked - Despawn Amarion'),
(25496200, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device - Actionlist - Set Passive'),
(25496200, 9, 1, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 0, 12, 254965, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 187.7, 1614.3, 138.75, 0, 'Lilly''s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254965, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 189.2, 1612, 138.6, 0, 'Lilly''s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254965, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 186, 1616.8, 139.6, 0, 'Lilly''s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 4, 0, 0, 0, 100, 0, 15000, 15000, 0, 0, 0, 0, 12, 254965, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 195.8, 1606.2, 137.55, 0, 'Lilly''s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254965, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 197.9, 1604.5, 137.4, 0, 'Lilly''s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254965, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 193.6, 1607.4, 138.1, 0, 'Lilly''s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 7, 0, 0, 0, 100, 0, 15000, 15000, 0, 0, 0, 0, 12, 254965, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 188.5, 1630, 139.01, 0, 'Lilly''s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 8, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254965, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 190, 1632.4, 138.9, 0, 'Lilly''s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 9, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254964, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 190.5, 1624.5, 138.11, 0, 'Lilly''s Device - Actionlist - Summon Amarion'),
(25496200, 9, 10, 0, 0, 0, 100, 0, 15000, 15000, 0, 0, 0, 0, 33, 254961, 0, 0, 0, 0, 0, 18, 40, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device - Actionlist - Quest Credit to Players in 40 yd'),
(25496200, 9, 11, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 254965, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device - Actionlist - Despawn Worgen'),
(25496200, 9, 12, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 254964, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device - Actionlist - Despawn Amarion'),
(25496200, 9, 13, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254967, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 214.1, 1625.5, 149.27, 0.2, 'Lilly''s Device - Actionlist - Summon Gilnean Villager'),
(25496200, 9, 14, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254967, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 221.1, 1623.5, 148.89, 3.6, 'Lilly''s Device - Actionlist - Summon Gilnean Villager'),
(25496200, 9, 15, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254967, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 204, 1619.5, 140.11, 1.2, 'Lilly''s Device - Actionlist - Summon Gilnean Villager'),
(25496200, 9, 16, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254967, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 199.5, 1625.5, 138.14, 0.2, 'Lilly''s Device - Actionlist - Summon Gilnean Villager'),
(25496200, 9, 17, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device - Actionlist - Despawn'),
(254964, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 42, 0, 20, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Just Summoned - Set Invincibility 20%'),
(254964, 0, 1, 0, 32, 0, 100, 0, 1, 100000, 15000, 16000, 0, 0, 11, 355199, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - On Damaged - Cast Dazed'),
(254967, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 90, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gilnean Villager - Just Summoned - Lie Down');

-- Quest givers and turn-ins.
DELETE FROM `creature_queststarter` WHERE `quest` IN (255147,255148,255025,255026,254065,254066);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(360121, 255147),
(360117, 255148),
(255284, 255025),
(255284, 255026),
(5757, 254065),
(5757, 254066);
DELETE FROM `creature_questender` WHERE `quest` IN (255147);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(360121, 255147);

-- Map markers: turn-ins (-1) and objectives (0-3 creatures, 4-6 items).
DELETE FROM `quest_poi` WHERE `QuestID` IN (254065,254066,255025,255026,255147,255148);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`) VALUES
(255147, 0, -1, 0, 21, 0, 0, 1),
(255147, 1, 0, 0, 21, 0, 0, 1),
(255147, 2, 1, 0, 21, 0, 0, 1),
(255148, 0, -1, 0, 21, 0, 0, 1),
(255148, 1, 0, 0, 21, 0, 0, 1),
(255148, 2, 1, 0, 21, 0, 0, 1),
(255025, 0, -1, 0, 21, 0, 0, 1),
(255025, 1, 4, 0, 21, 0, 0, 1),
(255026, 0, -1, 0, 21, 0, 0, 1),
(255026, 1, 4, 0, 21, 0, 0, 1),
(254065, 0, -1, 0, 21, 0, 0, 1),
(254065, 1, 4, 0, 21, 0, 0, 1),
(254065, 2, 5, 0, 21, 0, 0, 1),
(254065, 3, 6, 0, 21, 0, 0, 1),
(254066, 0, -1, 0, 21, 0, 0, 1),
(254066, 1, 0, 0, 21, 0, 0, 1);
DELETE FROM `quest_poi_points` WHERE `QuestID` IN (254065,254066,255025,255026,255147,255148);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`) VALUES
(255147, 0, 0, 430, 1624),
(255147, 1, 0, 133, 1512),
(255147, 1, 1, 144, 1454),
(255147, 1, 2, 196, 1428),
(255147, 1, 3, 267, 1421),
(255147, 1, 4, 139, 1537),
(255147, 2, 0, 83, 1539),
(255147, 2, 1, 100, 1451),
(255147, 2, 2, 189, 1430),
(255147, 2, 3, 182, 1495),
(255147, 2, 4, 154, 1522),
(255147, 2, 5, 124, 1531),
(255148, 0, 0, 555, 1643),
(255148, 1, 0, 1058, 1602),
(255148, 2, 0, 1008, 1562),
(255025, 0, 0, 579, 1591),
(255025, 1, 0, -290, 810),
(255025, 1, 1, 16, 658),
(255025, 1, 2, 92, 699),
(255025, 1, 3, 96, 708),
(255025, 1, 4, 95, 740),
(255025, 1, 5, -44, 1129),
(255025, 1, 6, -94, 1140),
(255025, 1, 7, -225, 1162),
(255025, 1, 8, -252, 1123),
(255026, 0, 0, 579, 1591),
(255026, 1, 0, -226, 1123),
(254065, 0, 0, 244, 1643),
(254065, 1, 0, 61, 778),
(254065, 2, 0, -47, 874),
(254065, 3, 0, -216, 814),
(254066, 0, 0, 244, 1643),
(254066, 1, 0, 217, 1625);
