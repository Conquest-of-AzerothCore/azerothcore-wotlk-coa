-- The Lone Hunter, Stranglethorn Vale. See 2I43ipyYeQg at 01:37-01:47.
-- Keep the meal, note, Panther Claw and their quest and loot bindings.
-- The sloping plank floor is the reference plane for the furnishings.
START TRANSACTION;

INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `VerifiedBuild`) VALUES
(1845340, 5, 1052341, 'Highmountain Tent', 0.473, 0, 0, 12340),
(1845341, 5, 7439, 'Timber Platform', 0.192, 0, 0, 12340),
(1845342, 5, 1014515, 'Frostwolf Tent', 0.355, 0, 0, 12340),
(1845343, 5, 1030877, 'Round Table', 1, 0, 0, 12340),
(1845344, 7, 1047037, 'Stool', 1.21, 1, 1, 12340),
(1845345, 5, 6801, 'Wooden Bowl', 1, 0, 0, 12340),
(1845346, 5, 1028860, 'Roasted Haunch', 1.05, 0, 0, 12340),
(1845347, 5, 1009908, 'Shellfish Bucket', 1, 0, 0, 12340),
(1845348, 5, 1036926, 'Camp Provisions', 0.749, 0, 0, 12340),
(1845349, 5, 1036926, 'Fruit Crates', 0.633, 0, 0, 12340),
(1845350, 5, 7965, 'Banana Bunch', 0.546, 0, 0, 12340),
(1845351, 5, 1010282, 'Water Bucket', 0.581, 0, 0, 12340),
(1845352, 5, 1016975, 'Campfire', 0.84, 0, 0, 12340),
(1845353, 5, 4094, 'Camp Torch', 0.7, 0, 0, 12340),
(1845354, 5, 1019432, 'Timber Stakes', 0.89, 0, 0, 12340),
(1845355, 5, 1019432, 'Sharpened Logs', 0.73, 0, 0, 12340) ON DUPLICATE KEY UPDATE `displayId` = `displayId`;

UPDATE `gameobject`
SET `position_x` = -11814.6723, `position_y` = 438.4565, `position_z` = 51.423,
    `orientation` = 0.342, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.170167849, `rotation3` = 0.985415092
WHERE `guid` = 6940865 AND `id` = 254347 AND `map` = 0;

UPDATE `gameobject`
SET `position_x` = -11813.9, `position_y` = 439.916, `position_z` = 50.227,
    `orientation` = 0.42, `rotation0` = 0.041827218, `rotation1` = -0.047889602, `rotation2` = 0.209721542, `rotation3` = 0.975691521
WHERE `guid` = 12823000 AND `id` = 254689 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845343, `position_x` = -11813.7688, `position_y` = 439.7566, `position_z` = 49.14469,
    `orientation` = 6.19318531, `rotation0` = -0.052551403, `rotation1` = 0.035794973, `rotation2` = 0.043084943, `rotation3` = -0.997046016,
    `Comment` = 'Lyonel''s Camp - Round Table'
WHERE `guid` = 12823001 AND `id` = 1842301 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845344, `position_x` = -11814.7364, `position_y` = 439.6601, `position_z` = 49.06876,
    `orientation` = 6.25318531, `rotation0` = -0.051450482, `rotation1` = 0.037360113, `rotation2` = 0.013062849, `rotation3` = -0.997890992,
    `Comment` = 'Lyonel''s Camp - Stool'
WHERE `guid` = 12823003 AND `id` = 254694 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845342, `position_x` = -11815.6272, `position_y` = 441.0257, `position_z` = 49.14261,
    `orientation` = 4.83318531, `rotation0` = -0.063349683, `rotation1` = -0.005454147, `rotation2` = 0.663306388, `rotation3` = -0.745641808,
    `Comment` = 'Lyonel''s Camp - Frostwolf Tent'
WHERE `guid` = 12823004 AND `id` = 254692 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845340, `position_x` = -11814.9138, `position_y` = 439.5858, `position_z` = 48.68,
    `orientation` = 4.62238898, `rotation0` = -0, `rotation1` = 0, `rotation2` = 0.738200023, `rotation3` = -0.674581889,
    `Comment` = 'Lyonel''s Camp - Highmountain Tent'
WHERE `guid` = 12823005 AND `id` = 181301 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845352, `position_x` = -11811.8392, `position_y` = 441.7341, `position_z` = 49.46155,
    `orientation` = 1.05, `rotation0` = 0.026739036, `rotation1` = -0.033187451, `rotation2` = 0.500994849, `rotation3` = 0.864400242,
    `Comment` = 'Lyonel''s Camp - Campfire'
WHERE `guid` = 12823006 AND `id` = 1842302 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845353, `position_x` = -11816.9449, `position_y` = 436.7167, `position_z` = 48.01413,
    `orientation` = 1.25, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.585097273, `rotation3` = 0.81096312,
    `Comment` = 'Lyonel''s Camp - Camp Torch'
WHERE `guid` = 12823007 AND `id` = 180043 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845354, `position_x` = -11812.0148, `position_y` = 439.6666, `position_z` = 49.05665,
    `orientation` = 6.15318531, `rotation0` = -0.07267864, `rotation1` = 0.028421545, `rotation2` = 0.062996202, `rotation3` = -0.994958044,
    `Comment` = 'Lyonel''s Camp - Timber Stakes'
WHERE `guid` = 12823008 AND `id` = 1842309 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845354, `position_x` = -11817.7244, `position_y` = 440.0392, `position_z` = 48.52732,
    `orientation` = 3.09159265, `rotation0` = -0.06887505, `rotation1` = -0.085368406, `rotation2` = 0.993784343, `rotation3` = 0.019003763,
    `Comment` = 'Lyonel''s Camp - Timber Stakes'
WHERE `guid` = 12823009 AND `id` = 1842309 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845345, `position_x` = -11813.9414, `position_y` = 439.8464, `position_z` = 50.1037,
    `orientation` = 1.69, `rotation0` = 0.00550457, `rotation1` = -0.063345322, `rotation2` = 0.745113589, `rotation3` = 0.663899699,
    `Comment` = 'Lyonel''s Camp - Wooden Bowl'
WHERE `guid` = 12823020 AND `id` = 1842307 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845346, `position_x` = -11813.7969, `position_y` = 439.4338, `position_z` = 50.18344,
    `orientation` = 3.01, `rotation0` = -0.034690064, `rotation1` = -0.053287237, `rotation2` = 0.995929236, `rotation3` = 0.063890747,
    `Comment` = 'Lyonel''s Camp - Roasted Haunch'
WHERE `guid` = 12823021 AND `id` = 181145 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845347, `position_x` = -11813.8584, `position_y` = 438.7526, `position_z` = 49.01889,
    `orientation` = 0.5, `rotation0` = 0.03988819, `rotation1` = -0.049516284, `rotation2` = 0.248385558, `rotation3` = 0.966572131,
    `Comment` = 'Lyonel''s Camp - Shellfish Bucket'
WHERE `guid` = 12823022 AND `id` = 1842308 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845348, `position_x` = -11816.3461, `position_y` = 439.3797, `position_z` = 48.89682,
    `orientation` = 0.09, `rotation0` = 0.049113263, `rotation1` = -0.040383382, `rotation2` = 0.04690618, `rotation3` = 0.996873553,
    `Comment` = 'Lyonel''s Camp - Camp Provisions'
WHERE `guid` = 12823023 AND `id` = 180403 AND `map` = 0;

UPDATE `gameobject`
SET `position_x` = -11816.4906, `position_y` = 438.468, `position_z` = 48.78827,
    `orientation` = 0.38, `rotation0` = 0.042772827, `rotation1` = -0.047046949, `rotation2` = 0.190245245, `rotation3` = 0.979675363,
    `Comment` = 'Lyonel''s Camp - Barrel'
WHERE `guid` = 12823024 AND `id` = 179967 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845355, `position_x` = -11812.4672, `position_y` = 437.146, `position_z` = 48.66753,
    `orientation` = 5.75318531, `rotation0` = -0.094246552, `rotation1` = 0.029146069, `rotation2` = 0.260302342, `rotation3` = -0.96047425,
    `Comment` = 'Lyonel''s Camp - Sharpened Logs'
WHERE `guid` = 12823025 AND `id` = 1842309 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845349, `position_x` = -11813.6665, `position_y` = 441.3578, `position_z` = 49.30071,
    `orientation` = 6.07318531, `rotation0` = -0.054612011, `rotation1` = 0.032564679, `rotation2` = 0.103061315, `rotation3` = -0.992640637,
    `Comment` = 'Lyonel''s Camp - Fruit Crates'
WHERE `guid` = 12823026 AND `id` = 1842309 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845351, `position_x` = -11813.0788, `position_y` = 440.0929, `position_z` = 49.21598,
    `orientation` = 1.83, `rotation0` = 0.001057447, `rotation1` = -0.063575246, `rotation2` = 0.789753501, `rotation3` = 0.610120052,
    `Comment` = 'Lyonel''s Camp - Water Bucket'
WHERE `guid` = 12823027 AND `id` = 1842309 AND `map` = 0;

DELETE FROM `gameobject`
WHERE `guid` BETWEEN 12845140 AND 12845143 AND `map` = 0
  AND `id` IN (1845341, 1845350, 1845353, 1845355) AND `Comment` LIKE 'Lyonel''s Camp - %';
INSERT INTO `gameobject`
    (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
     `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`)
VALUES
(12845140, 1845341, 0, 33, 0, 1, 1, -11814.9062, 439.6694, 48.57172, 6.19318531, -0.052551403, 0.035794973, 0.043084943, -0.997046016, 0, 255, 1, 'Lyonel''s Camp - Timber Platform'),
(12845141, 1845350, 0, 33, 0, 1, 1, -11813.3319, 441.4271, 49.72541, 0.52, 0.039393749, -0.049910546, 0.257986389, 0.964053989, 0, 255, 1, 'Lyonel''s Camp - Banana Bunch'),
(12845142, 1845353, 0, 33, 0, 1, 1, -11813.3826, 436.5258, 48.4301, 2.01, 0, -0, 0.844161967, 0.536088215, 0, 255, 1, 'Lyonel''s Camp - Camp Torch'),
(12845143, 1845355, 0, 33, 0, 1, 1, -11817.8439, 437.2798, 47.9879, 3.47159265, -0.087818427, -0.071347932, 0.979158717, -0.168658247, 0, 255, 1, 'Lyonel''s Camp - Sharpened Logs');

UPDATE `creature`
SET `position_x` = -11810.584, `position_y` = 434.9378, `position_z` = 48.5998,
    `orientation` = 3.46
WHERE `guid` = 12823002 AND `id` = 254623 AND `map` = 0;

UPDATE `creature`
SET `position_x` = -11814.6366, `position_y` = 432.5323, `position_z` = 47.73834,
    `orientation` = 0.97
WHERE `guid` = 12823003 AND `id` = 254623 AND `map` = 0;

UPDATE `creature`
SET `position_x` = -11818.761, `position_y` = 434.5612, `position_z` = 47.52688,
    `orientation` = 5.93318531
WHERE `guid` = 12823004 AND `id` = 254623 AND `map` = 0;

COMMIT;
