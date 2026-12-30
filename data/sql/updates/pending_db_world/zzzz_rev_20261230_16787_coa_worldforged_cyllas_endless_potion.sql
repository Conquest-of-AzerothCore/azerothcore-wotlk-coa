-- #16787: Worldforged Cylla's Endless Potion (254405) floated 1.6 yd above the ground at Direhorn Post in Dustwallow
-- Marsh at (-3668.6, -3452.5, 38.815). It is now in the tent beside the bowls.
UPDATE `gameobject` SET `position_x` = -3669.4043, `position_y` = -3454.4814, `position_z` = 37.5303,
    `orientation` = 3.9047, `rotation0` = -0.475802, `rotation1` = -0.494305, `rotation2` = -0.534399,
    `rotation3` = 0.493652
WHERE `guid` = 6941604 AND `id` = 254405 AND `map` = 1;
