-- #16737: Worldforged Tainted Blade (90484, holds Tainted Wasteblade) floated 1.2 yd above the ground of The Infectis
-- Scar. It now lies flat on the ground.
UPDATE `gameobject` SET `position_x` = 2037.4, `position_y` = -4221.8999, `position_z` = 20.4297,
    `orientation` = 1.4964, `rotation0` = 0.532248, `rotation1` = 0.481639, `rotation2` = 0.480512,
    `rotation3` = 0.503829
WHERE `guid` = 6941194 AND `id` = 90484 AND `map` = 0;
