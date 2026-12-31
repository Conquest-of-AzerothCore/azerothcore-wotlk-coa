-- #16336: Worldforged Wind Pendant (686881) floated 1.3 yd above a broken cart at the Ravaged Twilight Camp in Silithus
-- at z 29.848. It now hangs on the dagger stuck in the cart.
UPDATE `gameobject` SET `position_x` = -6165.8999, `position_y` = 1778.9327, `position_z` = 28.54,
    `orientation` = 4.3695, `rotation0` = -0.102009, `rotation1` = 0.192793, `rotation2` = -0.794154,
    `rotation3` = 0.567225
WHERE `guid` = 6942423 AND `id` = 686881 AND `map` = 1;
