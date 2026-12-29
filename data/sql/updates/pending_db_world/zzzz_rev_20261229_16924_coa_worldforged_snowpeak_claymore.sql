-- #16924: Worldforged Icy Blade (518586, holds Snowpeak Claymore) was clipped into the Mazthoril cave floor; turn it
-- so the blade is visible.
UPDATE `gameobject` SET `position_x` = 5851.2953, `position_y` = -4086.0978, `position_z` = 595.0724,
    `orientation` = 3.3491, `rotation0` = -0.014449, `rotation1` = -0.620816, `rotation2` = -0.770737,
    `rotation3` = 0.142631
WHERE `guid` = 6942208 AND `id` = 518586 AND `map` = 1;
