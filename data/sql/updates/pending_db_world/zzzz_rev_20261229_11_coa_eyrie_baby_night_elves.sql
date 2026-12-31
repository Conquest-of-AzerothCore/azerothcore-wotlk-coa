-- A Trail of Petals (1660017) needs three newborns: three Baby Night Elves (2300526) in the Great Nest, at the
-- positions issue #14599 gives for Ascension
DELETE FROM `gameobject` WHERE `guid` IN (15390041, 15390042);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
    `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`,
    `Comment`) VALUES
(15390041, 2300526, 1, 1, 1, 10820.991, 448.14206, 1386.7872, 5.541702, 0, 0, 0.362307, -0.932059, 60, 100, 1, ''),
(15390042, 2300526, 1, 1, 1, 10837.022, 445.539, 1386.2952, 2.6867914, 0, 0, 0.974256, 0.225446, 60, 100, 1, '');

UPDATE `gameobject` SET `position_x` = 10826.428, `position_y` = 440.7961, `position_z` = 1386.3367,
    `orientation` = 0.7036606, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.344617, `rotation3` = 0.938744
WHERE `guid` = 7913051 AND `id` = 2300526;
