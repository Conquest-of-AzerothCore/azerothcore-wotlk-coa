-- Split Blackmarket Artisan Supplies pool 970000 by continent so PoolMgr loads Kalimdor (map 1) spawns.
DELETE FROM `pool_template` WHERE `entry` IN (970000, 970001);
INSERT INTO `pool_template` (`entry`, `max_limit`, `description`) VALUES
(970000, 2, 'Blackmarket Artisan Supplies - Eastern Kingdoms'),
(970001, 2, 'Blackmarket Artisan Supplies - Kalimdor');

UPDATE `pool_creature` SET `pool_entry` = 970001 WHERE `guid` IN (
    9700001, 9700002, 9700003, 9700010, 9700011, 9700013, 9700017, 9700018,
    9700019, 9700020, 9700023, 9700024, 9700025, 9700026, 9700027, 9700029,
    9700030, 9700031, 9700033, 9700034, 9700035, 9700036, 9700038
);

DELETE FROM `game_event_pool` WHERE `pool_entry` IN (970000, 970001);
INSERT INTO `game_event_pool` (`eventEntry`, `pool_entry`) VALUES
(196, 970000),
(196, 970001);
