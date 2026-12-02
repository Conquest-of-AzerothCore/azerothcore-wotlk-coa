-- General Drakkisath (10363): the hall in front of his dais reaches up to 85 yards from his spawn, so 60 yards reset him inside it (#14323).
DELETE FROM `coa_boss_leash` WHERE `entry` = 10363;
INSERT INTO `coa_boss_leash` (`entry`, `radius`, `target`) VALUES
(10363, 90, 0);
