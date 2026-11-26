-- Theren-Dion Sentinels: every spawn is a night elf woman in the same gear, with her own skin, face, hair and
-- markings (player night elf ranges; face 5 skipped for its blindfold).
DELETE FROM `creature_display_preset_variety` WHERE `entry` IN (162856, 162870, 162871, 162872, 162873, 162970);
INSERT INTO `creature_display_preset_variety` (`entry`, `gender`, `skins`, `faces`, `hair_styles`, `hair_colors`, `facial_hairs`) VALUES
(162856, 1, '0-8', '0-4 6-8', '0-6', '0-7', '0-9'),
(162870, 1, '0-8', '0-4 6-8', '0-6', '0-7', '0-9'),
(162871, 1, '0-8', '0-4 6-8', '0-6', '0-7', '0-9'),
(162872, 1, '0-8', '0-4 6-8', '0-6', '0-7', '0-9'),
(162873, 1, '0-8', '0-4 6-8', '0-6', '0-7', '0-9'),
(162970, 1, '0-8', '0-4 6-8', '0-6', '0-7', '0-9');
