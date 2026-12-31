-- #16874, #16562: Worldforged Golden Circlet (90623, holds Havenfire Crown) looked like it floated over a tree stump
-- west of Stratholme at z 146.791. It is now raised 0.4 yd and tilted beside the stump.
UPDATE `gameobject` SET `position_x` = 3355.022, `position_y` = -3173.8, `position_z` = 147.1978,
    `orientation` = 2.9796, `rotation0` = 0.580567, `rotation1` = -0.047139, `rotation2` = 0.81018,
    `rotation3` = 0.065782
WHERE `guid` = 6940602 AND `id` = 90623 AND `map` = 0;
