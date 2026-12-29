-- #16923: Worldforged Climbing Pick (356443, holds Aurorawhirl Pick) was clipped into the Winterspring mountain at
-- (6175.95, -4091.93, 758.744). It now sticks out of the rock face, like a pick left there after use.
UPDATE `gameobject` SET `position_x` = 6175.6385, `position_y` = -4092.2351, `position_z` = 758.9491,
    `orientation` = 2.6568, `rotation0` = 0.488843, `rotation1` = -0.062167, `rotation2` = 0.851839,
    `rotation3` = 0.177588
WHERE `guid` = 6941419 AND `id` = 356443 AND `map` = 1;
