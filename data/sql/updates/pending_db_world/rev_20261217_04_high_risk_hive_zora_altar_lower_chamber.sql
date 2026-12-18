START TRANSACTION;

UPDATE `gameobject` SET `position_x` = -7418.486, `position_y` = 1824.961, `position_z` = -101.240,
    `orientation` = 4.701779, `rotation2` = 0.710848, `rotation3` = -0.703346 WHERE `guid` = 12101011;

UPDATE `creature` SET `position_x` = -7420.076, `position_y` = 1820.551, `position_z` = -100.840,
    `orientation` = 4.701779 WHERE `guid` = 12101009;
UPDATE `creature` SET `position_x` = -7417.753, `position_y` = 1820.551, `position_z` = -100.720,
    `orientation` = 4.701779 WHERE `guid` = 12101012;
UPDATE `creature` SET `position_x` = -7420.076, `position_y` = 1817.069, `position_z` = -99.710,
    `orientation` = 4.701779 WHERE `guid` = 12101013;

COMMIT;
