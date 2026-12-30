-- #16212: Worldforged Stylish Racing Hat (515839) was clipped into the ground in Tanaris at z 10.5. It is now raised
-- onto the ground.
UPDATE `gameobject` SET `position_x` = -7027.8799, `position_y` = -3532.76, `position_z` = 10.6434,
    `orientation` = 2.092, `rotation0` = -0.069782, `rotation1` = 0.040401, `rotation2` = 0.862606,
    `rotation3` = 0.499409
WHERE `guid` = 6942267 AND `id` = 515839 AND `map` = 1;
