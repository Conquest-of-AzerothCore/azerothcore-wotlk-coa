-- #16814: Worldforged Felhound Corpse (517232, holds Felhound Tendril) was 3.1 yd under the cave floor of the Shrine of
-- the Deceiver in Felwood at z 276.742. It now lies on the floor.
UPDATE `gameobject` SET `position_x` = 4767.2998, `position_y` = -577, `position_z` = 279.8567,
    `orientation` = 0.9464, `rotation0` = 0.618785, `rotation1` = 0.332514, `rotation2` = 0.312017,
    `rotation3` = 0.639676
WHERE `guid` = 6941731 AND `id` = 517232 AND `map` = 1;
