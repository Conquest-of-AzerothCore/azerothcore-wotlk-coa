-- Two missing map doodads (1112431 and 1112432) under Amzust's tent in Azeroth_35_39.
-- Enclose their origins with closed decoration crates tilted to the hillside.
START TRANSACTION;

DELETE FROM `gameobject`
WHERE `map` = 0 AND `Comment` = 'Burndural - Commander Amzust supplies'
  AND (`guid`, `id`) IN ((12829026, 193694), (12829027, 193682));
INSERT INTO `gameobject`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `position_x`, `position_y`, `position_z`, `orientation`,
 `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(12829026, 193694, 0, 11, 0, -3873.980000000, -2107.960000000, 167.955269668, 0.163721628, -0.062385241, 0.048664346, 0.084631530, 0.993266010, 300, 255, 1, 'Burndural - Commander Amzust supplies'),
(12829027, 193682, 0, 11, 0, -3876.170000000, -2107.700000000, 167.875237733, 6.055486414, -0.074339229, -0.007267973, -0.114426147, 0.990619762, 300, 255, 1, 'Burndural - Commander Amzust supplies');

COMMIT;
