-- General Angerforge (9033): his hall in Blackrock Depths reaches beyond 55 yards from his spawn, so he reset inside it (#14536).
DELETE FROM `coa_boss_leash` WHERE `entry` = 9033;
INSERT INTO `coa_boss_leash` (`entry`, `radius`, `target`) VALUES
(9033, 85, 0);
