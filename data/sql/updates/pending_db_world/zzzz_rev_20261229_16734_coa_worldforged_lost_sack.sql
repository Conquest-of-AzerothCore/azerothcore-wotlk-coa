-- #16734: Worldforged Forgotten Sack (90636, holds Adventurer's Lost Sack) could not be seen in Coldridge Pass at
-- (-6043.8, 39.2, 408.375). It now stands on the tunnel floor in the open.
UPDATE `gameobject` SET `position_x` = -6045.0236, `position_y` = 40.4211, `position_z` = 408.3763,
    `orientation` = 0.9314, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.449039,
    `rotation3` = 0.893512
WHERE `guid` = 6940016 AND `id` = 90636 AND `map` = 0;
