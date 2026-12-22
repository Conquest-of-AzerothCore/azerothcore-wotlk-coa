-- Shade of Eranikus (5709): his room reaches 63 yards from his spawn point (navmesh corner -701.9, 9.9), so the 50-yard
-- leash of rev_20261110_11 reset him inside it near the entrance on Heroic and Mythic (#16600).
DELETE FROM `coa_boss_leash` WHERE `entry` = 5709;
INSERT INTO `coa_boss_leash` (`entry`, `radius`, `modes`, `target_modes`) VALUES
(5709, 65, 6, 0);
