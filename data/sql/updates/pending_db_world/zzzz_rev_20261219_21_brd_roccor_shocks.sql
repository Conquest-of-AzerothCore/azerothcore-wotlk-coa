UPDATE `smart_scripts` SET `action_param2` = `action_param2` | 2, `action_param3` = 7
WHERE `entryorguid` = 9025 AND `source_type` = 0 AND `id` IN (9000, 9010) AND `action_type` = 11;

DELETE FROM `coa_dungeon_creature_damage` WHERE `entry` = 9025 AND `spell_id` IN (13728, 13729, 155797, 383148);
INSERT INTO `coa_dungeon_creature_damage` (`entry`, `spell_id`, `modes`, `multiplier`, `comment`) VALUES
(9025, 13728, 1, 0.968, 'Lord Roccor: Earth Shock x1.21 -20%'),
(9025, 383148, 1, 0.8, 'Lord Roccor: Earth Shock -20%'),
(9025, 155797, 2, 2.9266, 'Lord Roccor: Earth Shock x3.66 -20%'),
(9025, 383148, 4, 2.9266, 'Lord Roccor: Earth Shock x3.66 -20%'),
(9025, 13729, 1, 0.85, 'Lord Roccor: Flame Shock -15%'),
(9025, 13729, 2, 3.266, 'Lord Roccor: Flame Shock x3.84 -15%'),
(9025, 13729, 4, 4.2458, 'Lord Roccor: Flame Shock x4.99 -15%');
