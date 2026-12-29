-- #16958: Worldforged Maddening Satchel (357440, holds Maddening Signet) stood on the terrain 60 yd higher up in the
-- Western Plaguelands, at (2305.6, -2077.4, 229.016). It now stands on the ground 5 yd from where it was reported
-- missing.
UPDATE `gameobject` SET `position_x` = 2328.7568, `position_y` = -2074.861, `position_z` = 168.618,
    `orientation` = 2.4866, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.946844,
    `rotation3` = 0.321692
WHERE `guid` = 6940729 AND `id` = 357440 AND `map` = 0;
