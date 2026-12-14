-- Loop of the Sly Rogue (#14609): the authored spot that #8603 restored (spawn 6940714) is inside the Mirror Lake
-- house's footlocker. Restore the first-pass realm-dump row 6900834 on the small table, where the AscensionDB
-- catalogue saw the chest (4 sightings) and its visual 660238 (3 sightings).
UPDATE `gameobject`
SET `position_x` = -9440.318, `position_y` = 472.275, `position_z` = 54.447,
    `orientation` = 2.9169, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.993696, `rotation3` = 0.112112
WHERE `guid` = 6940714 AND `id` = 90238 AND `map` = 0
  AND `position_x` BETWEEN -9435.4 AND -9435.3
  AND `position_y` BETWEEN 464.45 AND 464.55
  AND `position_z` BETWEEN 53.2 AND 53.25;

-- Live draws this ring model (display 1015946) on the companion visual 660238 at size 0.1, not 1.
UPDATE `gameobject_template` SET `size` = 0.1
WHERE `entry` = 90238 AND `displayId` = 1015946 AND `size` = 1;
