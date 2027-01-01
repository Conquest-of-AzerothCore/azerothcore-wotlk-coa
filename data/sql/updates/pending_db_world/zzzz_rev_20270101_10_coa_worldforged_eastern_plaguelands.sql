-- Worldforged pickups in the Eastern Plaguelands, placed by hand in game.

-- Assistant's Remains (96238, holds Assisting Hand) lay on the terrain 3.3 yd under the slaughterhouse floor in
-- Plaguewood. It now lies inside the building next to the Sedated Assistant.
UPDATE `gameobject` SET `position_x` = 3300.5366, `position_y` = -3619.2918, `position_z` = 149.3111,
    `orientation` = 3.8046, `rotation0` = -0.252026, `rotation1` = 0.892176, `rotation2` = -0.28439,
    `rotation3` = 0.244189
WHERE `guid` = 6940089 AND `id` = 96238 AND `map` = 0;
