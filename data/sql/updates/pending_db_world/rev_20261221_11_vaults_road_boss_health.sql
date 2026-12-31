-- Level 60 Normal uses the dungeon health multiplier and class-specific base health.
UPDATE `creature_template` SET `HealthModifier` = 46 WHERE `entry` IN (162700, 162703, 162711, 162988);
UPDATE `creature_template` SET `HealthModifier` = 57.5 WHERE `entry` = 162715;
UPDATE `creature_template` SET `HealthModifier` = 63.75 WHERE `entry` = 162704;
UPDATE `creature_template` SET `HealthModifier` = 51 WHERE `entry` = 162716;

-- The Deceiver's Presence and Chimeric Embryo award final encounter credit.
DELETE FROM `coa_dungeon_health` WHERE `map_id` = 936 AND `difficulty` IN (1, 2) AND `creature_entry` IN (162700, 162703, 162704);
DELETE FROM `coa_dungeon_health` WHERE `map_id` = 937 AND `difficulty` IN (1, 2) AND `creature_entry` IN (162711, 162715, 162716, 162988);
INSERT INTO `coa_dungeon_health` (`map_id`, `difficulty`, `creature_entry`, `max_health`, `evidence`, `source`) VALUES
(936, 1, 162700, 377077, 'model', 'Heroic from Mythic / 1.3 - Merciless Echo'),
(936, 2, 162700, 490200, 'model', 'Dungeon boss - Merciless Echo'),
(936, 1, 162703, 377077, 'model', 'Heroic from Mythic / 1.3 - His Majesty Darkandle'),
(936, 2, 162703, 490200, 'model', 'Dungeon boss - His Majesty Darkandle'),
(936, 1, 162704, 412231, 'model', 'Heroic from Mythic / 1.3 - The Deceiver''s Presence'),
(936, 2, 162704, 535900, 'model', 'Final boss - The Deceiver''s Presence'),
(937, 1, 162711, 377077, 'model', 'Heroic from Mythic / 1.3 - Muzah'),
(937, 2, 162711, 490200, 'model', 'Dungeon boss - Muzah'),
(937, 1, 162988, 377077, 'model', 'Heroic from Mythic / 1.3 - Vol''zeen'),
(937, 2, 162988, 490200, 'model', 'Dungeon boss - Vol''zeen'),
(937, 1, 162715, 377077, 'model', 'Heroic from Mythic / 1.3 - Drak''math'),
(937, 2, 162715, 490200, 'model', 'Dungeon boss - Drak''math'),
(937, 1, 162716, 412231, 'model', 'Heroic from Mythic / 1.3 - Chimeric Embryo'),
(937, 2, 162716, 535900, 'model', 'Final boss - Chimeric Embryo');
