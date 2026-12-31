-- #16618: Worldforged Drowned Chest (517224, holds Lost Shipment Wristguards) stood on a steep hillside in Felwood at
-- (4344.1, -931.7, 294.524). It now stands on the bottom of the pool below.
UPDATE `gameobject` SET `position_x` = 4355.0518, `position_y` = -917.8034, `position_z` = 277.4442,
    `orientation` = 3.0671, `rotation0` = -0.0218, `rotation1` = 0.000812, `rotation2` = 0.999069,
    `rotation3` = 0.037207
WHERE `guid` = 6941932 AND `id` = 517224 AND `map` = 1;
