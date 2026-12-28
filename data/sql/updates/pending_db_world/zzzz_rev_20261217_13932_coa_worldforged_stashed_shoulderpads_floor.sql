-- Stashed Shoulderpads (gameobject 254645, guid 6940237), Dreadmaul Rock cave, Burning Steppes (#13932): the recorded
-- sighting height 169.524 floats about 0.6 yd over the cave floor; 168.953 is the reporter's server position 0.85 yd away.
UPDATE `gameobject` SET `position_z` = 168.953
WHERE `guid` = 6940237 AND `id` = 254645
    AND `position_x` BETWEEN -7966.3 AND -7965.7
    AND `position_y` BETWEEN -2663.4 AND -2662.8
    AND `position_z` BETWEEN 169.514 AND 169.534;
