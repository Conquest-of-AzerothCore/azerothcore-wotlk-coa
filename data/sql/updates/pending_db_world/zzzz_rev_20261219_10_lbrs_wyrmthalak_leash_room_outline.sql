-- Overlord Wyrmthalak (9568): his leash follows the outline of his room in Lower Blackrock Spire instead of a 125-yard
-- circle.
DELETE FROM `coa_boss_leash` WHERE `entry` = 9568;
INSERT INTO `coa_boss_leash` (`entry`, `radius`, `modes`, `target_modes`) VALUES
(9568, 0, 6, 0);
DELETE FROM `coa_boss_leash_point` WHERE `entry` = 9568;
INSERT INTO `coa_boss_leash_point` (`entry`, `point`, `x`, `y`, `z`) VALUES
(9568, 0, -44.6898, -432.0395, 77.7681),
(9568, 1, -61.2214, -432.2076, 77.747),
(9568, 2, -87.2901, -470.0767, 78.9086),
(9568, 3, -87.3619, -506.1427, 80.2918),
(9568, 4, -87.6068, -517.0452, 82.2107),
(9568, 5, -87.6051, -533.4724, 83.2531),
(9568, 6, -18.5097, -533.4734, 85.9887),
(9568, 7, -9.9276, -504.8336, 90.1728),
(9568, 8, -3.9845, -487.0174, 98.9788),
(9568, 9, -9.9257, -468.6301, 100.483),
(9568, 10, -37.3879, -464.1954, 96.975),
(9568, 11, -43.6401, -443.1086, 77.8955);
