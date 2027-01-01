-- Worldforged pickups in the Eastern Plaguelands, placed by hand in game.

-- Assistant's Remains (96238, holds Assisting Hand) lay on the terrain 3.3 yd under the slaughterhouse floor in
-- Plaguewood. It now lies inside the building next to the Sedated Assistant.
UPDATE `gameobject` SET `position_x` = 3300.5366, `position_y` = -3619.2918, `position_z` = 149.3111,
    `orientation` = 3.8046, `rotation0` = -0.252026, `rotation1` = 0.892176, `rotation2` = -0.28439,
    `rotation3` = 0.244189
WHERE `guid` = 6940089 AND `id` = 96238 AND `map` = 0;

-- Cryptfiend Fang (1345027) is raised 0.06 yd and tilted by 71 degrees on the floor of the Plaguewood tunnel.
UPDATE `gameobject` SET `position_x` = 2846.8, `position_y` = -2586.1001, `position_z` = 86.8582,
    `orientation` = 4.7386, `rotation0` = -0.425846, `rotation1` = 0.397506, `rotation2` = -0.573498,
    `rotation3` = 0.575972
WHERE `guid` = 6940279 AND `id` = 1345027 AND `map` = 0;

-- Plagued Pitchfork (90615) was 1 yd under the ground of Terrordale. It now leans against the cart there.
UPDATE `gameobject` SET `position_x` = 2921, `position_y` = -2855.7299, `position_z` = 98.9147,
    `orientation` = 4.759, `rotation0` = 0.04732, `rotation1` = -0.706027, `rotation2` = 0.031903,
    `rotation3` = 0.705882
WHERE `guid` = 6940894 AND `id` = 90615 AND `map` = 0;
