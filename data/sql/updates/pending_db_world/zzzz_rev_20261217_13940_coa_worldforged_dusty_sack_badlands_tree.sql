-- Dusty Sack (gameobject 518346, guid 6940392), Badlands (#13940): the hanging bag sits on the rounded map pin with its
-- lower half in the ground; the realm catalogue (8 sightings) and the first pass hang it in the tree 8.8 yd away.
UPDATE `gameobject` SET `position_x` = -6961.47, `position_y` = -2296.15, `position_z` = 247.669, `orientation` = 0.99652,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.477899, `rotation3` = 0.878415
WHERE `guid` = 6940392 AND `id` = 518346
    AND `position_x` BETWEEN -6966.75 AND -6966.65 AND `position_y` BETWEEN -2302.85 AND -2302.75
    AND `position_z` BETWEEN 250.047 AND 250.067;
