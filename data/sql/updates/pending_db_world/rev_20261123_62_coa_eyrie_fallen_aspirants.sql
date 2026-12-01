-- Fallen Aspirant objects (2300512) at the Eyrie thinned and set down, and one Vulture Effigy (520071) removed, in game
-- with World Edit
DELETE FROM `gameobject_addon` WHERE `guid` IN (6942392, 7913010, 7913011, 7913012, 7913013, 7913014, 7913015, 7913016,
    7913017, 7913018, 7913020, 7913021, 7913024, 7913025);
DELETE FROM `gameobject` WHERE (`guid` = 6942392 AND `id` = 520071) OR (`id` = 2300512 AND `guid` IN (7913010, 7913011,
    7913012, 7913013, 7913014, 7913015, 7913016, 7913017, 7913018, 7913020, 7913021, 7913024, 7913025));

UPDATE `gameobject` SET `position_x` = 10594.825, `position_y` = 467.007, `position_z` = 1389.702, `orientation` = 5.1146,
    `rotation0` = 0.296388, `rotation1` = 0.448176, `rotation2` = -0.465217, `rotation3` = 0.703467
WHERE `guid` = 7913019 AND `id` = 2300512;
UPDATE `gameobject` SET `position_x` = 10588.541, `position_y` = 417.113, `position_z` = 1389.486, `orientation` = 3.8963,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.929643, `rotation3` = -0.368462
WHERE `guid` = 7913022 AND `id` = 2300512;
UPDATE `gameobject` SET `position_x` = 10582.645, `position_y` = 430.788, `position_z` = 1389.705, `orientation` = 0.1892,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.0944589, `rotation3` = 0.995529
WHERE `guid` = 7913023 AND `id` = 2300512;
UPDATE `gameobject` SET `position_x` = 10619.339, `position_y` = 419.503, `position_z` = 1380.469, `orientation` = 3.2428,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.99872, `rotation3` = -0.0505821
WHERE `guid` = 7913026 AND `id` = 2300512;
UPDATE `gameobject` SET `position_x` = 10606.473, `position_y` = 383.941, `position_z` = 1385.645, `orientation` = 6.2454,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.0188911, `rotation3` = 0.999822
WHERE `guid` = 7913027 AND `id` = 2300512;
