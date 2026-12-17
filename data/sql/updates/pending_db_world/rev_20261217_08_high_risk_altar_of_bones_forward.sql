START TRANSACTION;

UPDATE `gameobject` SET `position_x` = 2857.564, `position_y` = -5416.169, `position_z` = 168.620,
    `orientation` = 0.041055, `rotation2` = 0.020526, `rotation3` = 0.999789 WHERE `guid` = 12101001;

UPDATE `creature` SET `position_x` = 2863.060, `position_y` = -5416.000, `position_z` = 166.140,
    `orientation` = 3.172333 WHERE `guid` = 12101001;

COMMIT;
