-- #16624: Worldforged Giant Gnomish Staff (254557, holds Relicseeker Staff) was stuck in a rock in Darkshore at
-- (6891.9, 386.9, 15.758) and could not be collected. It now leans against the outside of the rock.
UPDATE `gameobject` SET `position_x` = 6878.6883, `position_y` = 387.349, `position_z` = 16.5912,
    `orientation` = 0.5737, `rotation0` = -0.640307, `rotation1` = -0.378835, `rotation2` = -0.550898,
    `rotation3` = 0.378156
WHERE `guid` = 6942073 AND `id` = 254557 AND `map` = 1;
