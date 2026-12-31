-- #16973: Worldforged Owlbeast Corpse (518572, holds Horror Horns) floated 1.1 yd above the floor of Moon Horror Den
-- at z 640.851. It now lies on the floor.
UPDATE `gameobject` SET `position_x` = 7117.6299, `position_y` = -4666.4902, `position_z` = 639.7187,
    `orientation` = 4.9739, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.608892,
    `rotation3` = 0.793253
WHERE `guid` = 6941842 AND `id` = 518572 AND `map` = 1;
