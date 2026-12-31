-- #16439: Worldforged Darkshire Grave (90272, holds Dusty Priest Cloak) stood twice in Tranquil Gardens Cemetery in
-- Duskwood. Remove spawn 6940393. Spawn 6940312 stays and moves 0.4 yd.
DELETE FROM `gameobject` WHERE `guid` = 6940393 AND `id` = 90272 AND `map` = 0;
UPDATE `gameobject` SET `position_x` = -10988.9723, `position_y` = -1280.4664, `position_z` = 52.73,
    `orientation` = 4.0047, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.908325,
    `rotation3` = 0.418265
WHERE `guid` = 6940312 AND `id` = 90272 AND `map` = 0;
