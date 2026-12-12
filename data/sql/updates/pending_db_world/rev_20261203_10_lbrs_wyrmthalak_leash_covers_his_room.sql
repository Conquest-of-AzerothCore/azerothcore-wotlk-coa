-- Overlord Wyrmthalak (9568): his room in Lower Blackrock Spire reaches beyond 50 yards from his spawn, so he reset inside it (#14588).
DELETE FROM `coa_boss_leash` WHERE `entry` = 9568;
INSERT INTO `coa_boss_leash` (`entry`, `radius`, `target`) VALUES
(9568, 125, 0);
