-- Guard Fengus deals 10% less damage on Mythic.
DELETE FROM `coa_dungeon_creature_damage` WHERE `entry` = 14321 AND `spell_id` = 0 AND `modes` = 4;
INSERT INTO `coa_dungeon_creature_damage` (`entry`, `spell_id`, `modes`, `multiplier`, `comment`) VALUES
(14321, 0, 4, 0.9, 'Guard Fengus: Mythic damage -10%');
