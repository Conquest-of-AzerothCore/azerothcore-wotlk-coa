-- #12095: Warder's Cache (gameobject 95902, guid 6941370), Altar of Zul, The Hinterlands. 2026_09_23_05 put it on the
-- rounded realm-map pin (-330.2, -3384.5) on a steep slope at the foot of the ziggurat, 33.7 yd from where the realm
-- object was seen. Move it to the realm object position on the ziggurat floor (AscensionDB catalogue, 5 sightings).
UPDATE `gameobject` SET `position_x` = -311.57, `position_y` = -3412.53, `position_z` = 165.984, `orientation` = 3.75333,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.953586, `rotation3` = -0.301122
WHERE `guid` = 6941370 AND `id` = 95902
    AND `position_x` BETWEEN -330.25 AND -330.15 AND `position_y` BETWEEN -3384.55 AND -3384.45;
