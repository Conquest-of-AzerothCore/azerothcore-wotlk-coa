DELETE FROM `dungeon_access_template` WHERE `map_id` = 33 AND `difficulty` = 1;

INSERT INTO `dungeon_access_template` (`map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(33, 1, 10, 0, 0, 'Shadowfang Keep - Heroic (provisional Normal access)');

DELETE FROM `dungeon_access_template` WHERE `map_id` = 34 AND `difficulty` = 1;

INSERT INTO `dungeon_access_template` (`map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(34, 1, 15, 0, 0, 'Stormwind Stockades - Heroic (provisional Normal access)');

DELETE FROM `dungeon_access_template` WHERE `map_id` = 36 AND `difficulty` = 1;

INSERT INTO `dungeon_access_template` (`map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(36, 1, 10, 0, 0, 'Deadmines (DM) - Heroic (provisional Normal access)');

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
