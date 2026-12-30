-- #16898: Worldforged Pristine Feather (95725, holds Pristine Tethis Feather) was 1.9 yd under the ground of the Cape
-- of Stranglethorn at (-13081, 373, 15.491). It is back at its recorded position on the ground, 20 yd away.
UPDATE `gameobject` SET `position_x` = -13071.507, `position_y` = 390.22, `position_z` = 15.491,
    `orientation` = 6.0658, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.108461,
    `rotation3` = 0.994101
WHERE `guid` = 6940910 AND `id` = 95725 AND `map` = 0;
