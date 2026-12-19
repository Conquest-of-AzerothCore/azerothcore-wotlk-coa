DELETE FROM `coa_dungeon_creature_damage` WHERE `entry` = 11467 AND `spell_id` = 2100169 AND `modes` = 4;
INSERT INTO `coa_dungeon_creature_damage` (`entry`, `spell_id`, `modes`, `multiplier`, `comment`) VALUES
(11467, 2100169, 4, 0.62, 'Tsu''zee (Mythic): Sinister Strike about 2180 instead of about 3500');

DELETE FROM `coa_dungeon_spell_damage` WHERE `spell_id` = 387251;
INSERT INTO `coa_dungeon_spell_damage` (`spell_id`, `multiplier`, `comment`) VALUES
(387251, 0.235, 'Call of the Grave (Mythic Eldreth spirits): about 1300-1900 instead of 5-8k');
