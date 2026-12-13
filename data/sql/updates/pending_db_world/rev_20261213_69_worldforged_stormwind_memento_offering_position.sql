-- Worldforged Stormwind Memento Offering (object 90226, guid 6941165), Elwynn Forest (#14627): rev_20261014_95 kept
-- a tilt authored for another spot. Restore the realm-dump object row (first pass 6900826).
UPDATE `gameobject` SET `position_x` = -9128.76, `position_y` = -1049.58, `position_z` = 70.673,
    `orientation` = 4.88755, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.642548, `rotation3` = -0.766246
WHERE `guid` = 6941165 AND `id` = 90226 AND `map` = 0
  AND `position_x` BETWEEN -9127.11 AND -9127.01
  AND `position_y` BETWEEN -1051.24 AND -1051.14
  AND `position_z` BETWEEN 70.64 AND 70.66;

-- The realm draws display 1065032 for this object at size 0.3 (WDB gameobjectcache, companion 660226).
UPDATE `gameobject_template` SET `size` = 0.3
WHERE `entry` = 90226 AND `displayId` = 1065032 AND `size` = 1;
