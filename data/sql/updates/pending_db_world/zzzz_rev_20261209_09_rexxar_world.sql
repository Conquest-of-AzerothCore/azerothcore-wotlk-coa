DELETE FROM `dungeon_access_template` WHERE `id` IN (141, 142, 143, 172, 173, 174, 175, 176, 177, 178, 179, 180);

INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(141, 349, 1, 30, 0, 0, 'Maraudon - All wings - Heroic (provisional Normal access)'),
(142, 389, 1, 8, 0, 0, 'Ragefire Chasm (RF) - Heroic (provisional Normal access)'),
(143, 429, 1, 45, 0, 0, 'Dire Maul - All wings - Heroic (provisional Normal access)'),
(172, 349, 2, 30, 0, 0, 'Maraudon - All wings - Mythic (provisional Normal access)'),
(173, 389, 2, 8, 0, 0, 'Ragefire Chasm (RF) - Mythic (provisional Normal access)'),
(174, 429, 2, 45, 0, 0, 'Dire Maul - All wings - Mythic (provisional Normal access)'),
(175, 309, 1, 60, 0, 0, 'Zul\'Gurub (Heroic)'),
(176, 309, 2, 60, 0, 0, 'Zul\'Gurub (Mythic)'),
(177, 309, 3, 60, 0, 0, 'Zul\'Gurub (Ascended)'),
(178, 933, 0, 30, 0, 0, 'Regret\'s Chasm (Wisdomball questline Act III) - 5man'),
(179, 4417, 0, 30, 0, 0, 'The Guardian\'s Library (Wisdomball questline) - 5man'),
(180, 4418, 0, 30, 0, 0, 'Dalaran Crater (Wisdomball questline Act II) - 5man');

UPDATE `dungeon_access_template` SET `map_id` = 33 WHERE `id` IN (125, 156);

UPDATE `dungeon_access_template` SET `map_id` = 34 WHERE `id` IN (126, 157);

UPDATE `dungeon_access_template` SET `map_id` = 36 WHERE `id` IN (127, 158);

UPDATE `dungeon_access_template` SET `map_id` = 43 WHERE `id` IN (128, 159);

UPDATE `dungeon_access_template` SET `map_id` = 47 WHERE `id` IN (129, 160);

UPDATE `dungeon_access_template` SET `map_id` = 48 WHERE `id` IN (130, 161);

UPDATE `dungeon_access_template` SET `map_id` = 70 WHERE `id` IN (131, 162);

UPDATE `dungeon_access_template` SET `map_id` = 90 WHERE `id` IN (132, 163);

UPDATE `dungeon_access_template` SET `map_id` = 109 WHERE `id` IN (133, 164);

UPDATE `dungeon_access_template` SET `map_id` = 129 WHERE `id` IN (134, 165);

UPDATE `dungeon_access_template` SET `map_id` = 189 WHERE `id` IN (135, 166);

UPDATE `dungeon_access_template` SET `map_id` = 209 WHERE `id` IN (136, 167);

UPDATE `dungeon_access_template` SET `map_id` = 229 WHERE `id` IN (137, 168);

UPDATE `dungeon_access_template` SET `map_id` = 230 WHERE `id` IN (138, 169);

UPDATE `dungeon_access_template` SET `map_id` = 289 WHERE `id` IN (139, 170);

UPDATE `dungeon_access_template` SET `map_id` = 329 WHERE `id` IN (140, 171);

UPDATE `dungeon_access_template` SET `min_level` = 10 WHERE `id` IN (128, 130, 159, 161);

UPDATE `dungeon_access_template` SET `min_level` = 30 WHERE `id` IN (131, 162);

UPDATE `dungeon_access_template` SET `min_level` = 15 WHERE `id` IN (132, 163);

UPDATE `dungeon_access_template` SET `min_level` = 25 WHERE `id` IN (134, 165);

UPDATE `dungeon_access_template` SET `min_level` = 20 WHERE `id` IN (135, 166);

UPDATE `dungeon_access_template` SET `min_level` = 35 WHERE `id` IN (136, 167);

UPDATE `dungeon_access_template` SET `min_level` = 40 WHERE `id` IN (138, 169);

UPDATE `dungeon_access_template` SET `min_level` = 45 WHERE `id` IN (139, 170);

UPDATE `dungeon_access_template` SET `comment` = 'Shadowfang Keep - Heroic (provisional Normal access)' WHERE `id` IN (125);

UPDATE `dungeon_access_template` SET `comment` = 'Stormwind Stockades - Heroic (provisional Normal access)' WHERE `id` IN (126);

UPDATE `dungeon_access_template` SET `comment` = 'Deadmines (DM) - Heroic (provisional Normal access)' WHERE `id` IN (127);

UPDATE `dungeon_access_template` SET `comment` = 'Wailing Caverns (WC) - Heroic (provisional Normal access)' WHERE `id` IN (128);

UPDATE `dungeon_access_template` SET `comment` = 'Razorfen Kraul - Heroic (provisional Normal access)' WHERE `id` IN (129);

UPDATE `dungeon_access_template` SET `comment` = 'Blackfathom Deeps - Heroic (provisional Normal access)' WHERE `id` IN (130);

UPDATE `dungeon_access_template` SET `comment` = 'Uldaman - Heroic (provisional Normal access)' WHERE `id` IN (131);

UPDATE `dungeon_access_template` SET `comment` = 'Gnomeregan - Heroic (provisional Normal access)' WHERE `id` IN (132);

UPDATE `dungeon_access_template` SET `comment` = 'Sunken Temple (of Atal\'Hakkar) - Heroic (provisional Normal access)' WHERE `id` IN (133);

UPDATE `dungeon_access_template` SET `comment` = 'Razorfen Downs - Heroic (provisional Normal access)' WHERE `id` IN (134);

UPDATE `dungeon_access_template` SET `comment` = 'Scarlet Monastery (SM) - All wings - Heroic (provisional Normal access)' WHERE `id` IN (135);

UPDATE `dungeon_access_template` SET `comment` = 'Zul\'Farrak (ZF) - Heroic (provisional Normal access)' WHERE `id` IN (136);

UPDATE `dungeon_access_template` SET `comment` = 'Blackrock Spire - Both Lower (LBRS) & Upper (UBRS) - 5/10man - Heroic (provisional Normal access)' WHERE `id` IN (137);

UPDATE `dungeon_access_template` SET `comment` = 'Blackrock Depths (BRD) - Heroic (provisional Normal access)' WHERE `id` IN (138);

UPDATE `dungeon_access_template` SET `comment` = 'Scholomance - Heroic (provisional Normal access)' WHERE `id` IN (139);

UPDATE `dungeon_access_template` SET `comment` = 'Stratholme - Heroic (provisional Normal access)' WHERE `id` IN (140);

UPDATE `dungeon_access_template` SET `comment` = 'Shadowfang Keep - Mythic (provisional Normal access)' WHERE `id` IN (156);

UPDATE `dungeon_access_template` SET `comment` = 'Stormwind Stockades - Mythic (provisional Normal access)' WHERE `id` IN (157);

UPDATE `dungeon_access_template` SET `comment` = 'Deadmines (DM) - Mythic (provisional Normal access)' WHERE `id` IN (158);

UPDATE `dungeon_access_template` SET `comment` = 'Wailing Caverns (WC) - Mythic (provisional Normal access)' WHERE `id` IN (159);

UPDATE `dungeon_access_template` SET `comment` = 'Razorfen Kraul - Mythic (provisional Normal access)' WHERE `id` IN (160);

UPDATE `dungeon_access_template` SET `comment` = 'Blackfathom Deeps - Mythic (provisional Normal access)' WHERE `id` IN (161);

UPDATE `dungeon_access_template` SET `comment` = 'Uldaman - Mythic (provisional Normal access)' WHERE `id` IN (162);

UPDATE `dungeon_access_template` SET `comment` = 'Gnomeregan - Mythic (provisional Normal access)' WHERE `id` IN (163);

UPDATE `dungeon_access_template` SET `comment` = 'Sunken Temple (of Atal\'Hakkar) - Mythic (provisional Normal access)' WHERE `id` IN (164);

UPDATE `dungeon_access_template` SET `comment` = 'Razorfen Downs - Mythic (provisional Normal access)' WHERE `id` IN (165);

UPDATE `dungeon_access_template` SET `comment` = 'Scarlet Monastery (SM) - All wings - Mythic (provisional Normal access)' WHERE `id` IN (166);

UPDATE `dungeon_access_template` SET `comment` = 'Zul\'Farrak (ZF) - Mythic (provisional Normal access)' WHERE `id` IN (167);

UPDATE `dungeon_access_template` SET `comment` = 'Blackrock Spire - Both Lower (LBRS) & Upper (UBRS) - 5/10man - Mythic (provisional Normal access)' WHERE `id` IN (168);

UPDATE `dungeon_access_template` SET `comment` = 'Blackrock Depths (BRD) - Mythic (provisional Normal access)' WHERE `id` IN (169);

UPDATE `dungeon_access_template` SET `comment` = 'Scholomance - Mythic (provisional Normal access)' WHERE `id` IN (170);

UPDATE `dungeon_access_template` SET `comment` = 'Stratholme - Mythic (provisional Normal access)' WHERE `id` IN (171);

DELETE FROM `game_tele` WHERE `id` IN (1997, 1998, 1999, 2000, 19646);

INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`) VALUES
(1997, -8093.0, 1663.6, 12.9, 0.0, 880, 'SetisBossMap'),
(1998, 4410.5, 269.3, 78.0, 0.0, 883, 'SoggothBossMap'),
(1999, 4741.1, -4935.0, 695.8, 0.0, 889, 'SnowgraveBossMap'),
(2000, 3353.0, -4844.6, 167.4, 0.0, 890, 'AtalzulBossMap'),
(19646, 2908.36, -447.541, 98.4266, 6.15742, 1199, 'gear');

DELETE FROM `game_event` WHERE `eventEntry` IN (18, 53, 54);

INSERT INTO `game_event` (`eventEntry`, `start_time`, `end_time`, `occurence`, `length`, `holiday`, `holidayStage`, `description`, `world_event`, `announce`) VALUES
(18, '2010-05-07 12:00:00', '2030-12-31 10:00:00', 60480, 6240, 283, 1, 'Call to Arms: Alterac Valley!', 0, 2),
(53, '2010-04-09 12:00:00', '2030-12-31 10:00:00', 60480, 6240, 400, 1, 'Call to Arms: Strand of the Ancients!', 0, 2),
(54, '2010-04-16 12:00:00', '2030-12-31 10:00:00', 60480, 6240, 420, 1, 'Call to Arms: Isle of Conquest!', 0, 2);

UPDATE `battleground_template` SET `MinLvl` = 61 WHERE `ID` IN (7);

UPDATE `battleground_template` SET `Weight` = 1 WHERE `ID` IN (2, 3, 7);

DELETE FROM `spell_target_position` WHERE (`ID`, `EffectIndex`) IN ((966369, 0));

INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(966369, 0, 0, -11708.4, -3168.0, -5.07, 3.35103, NULL);
