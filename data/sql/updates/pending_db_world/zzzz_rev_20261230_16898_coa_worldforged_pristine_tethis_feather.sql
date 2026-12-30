-- #16898: Worldforged Pristine Feather (95725, holds Pristine Tethis Feather) was 1.9 yd under the ground of the Cape
-- of Stranglethorn at z 15.491. It now lies on the ground.
UPDATE `gameobject` SET `position_x` = -13081, `position_y` = 373, `position_z` = 17.3978,
    `orientation` = 6.0658, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.108461,
    `rotation3` = 0.994101
WHERE `guid` = 6940910 AND `id` = 95725 AND `map` = 0;
