SET @id := (SELECT `id` FROM `dungeon_access_template` WHERE `map_id` = 33 AND `difficulty` = 1 LIMIT 1);

DELETE FROM `dungeon_access_template` WHERE `map_id` = 33 AND `difficulty` = 1;

INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(@id, 33, 1, 10, 0, 0, 'Shadowfang Keep - Heroic (provisional Normal access)');

SET @id := (SELECT `id` FROM `dungeon_access_template` WHERE `map_id` = 34 AND `difficulty` = 1 LIMIT 1);

DELETE FROM `dungeon_access_template` WHERE `map_id` = 34 AND `difficulty` = 1;

INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(@id, 34, 1, 15, 0, 0, 'Stormwind Stockades - Heroic (provisional Normal access)');

SET @id := (SELECT `id` FROM `dungeon_access_template` WHERE `map_id` = 36 AND `difficulty` = 1 LIMIT 1);

DELETE FROM `dungeon_access_template` WHERE `map_id` = 36 AND `difficulty` = 1;

INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(@id, 36, 1, 10, 0, 0, 'Deadmines (DM) - Heroic (provisional Normal access)');

DELETE FROM `game_tele` WHERE `id` IN (1997, 1998, 1999, 2000, 19646);

INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`) VALUES
(1997, -8093.0, 1663.6, 12.9, 0.0, 880, 'SetisBossMap'),
(1998, 4410.5, 269.3, 78.0, 0.0, 883, 'SoggothBossMap'),
(1999, 4741.1, -4935.0, 695.8, 0.0, 889, 'SnowgraveBossMap'),
(2000, 3353.0, -4844.6, 167.4, 0.0, 890, 'AtalzulBossMap'),
(19646, 2908.36, -447.541, 98.4266, 6.15742, 1199, 'gear');

DELETE FROM `spell_target_position` WHERE (`ID`, `EffectIndex`) IN ((966369, 0));

INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(966369, 0, 0, -11708.4, -3168.0, -5.07, 3.35103, NULL);
