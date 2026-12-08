-- Worldforged Murloc Tool (object 520066, guid 6975024), Shadewell Spring (#14483): rev_20261024_90 put it on a
-- loot pin outside the murloc hut with the height of the live object 3.1 yd away, so it hovered about 1.7 yd in
-- the open. Restore the first-pass observed spot and yaw in the hut.
UPDATE `gameobject` SET `position_x` = -8545.820, `position_y` = -514.623, `position_z` = 146.444,
    `orientation` = 5.21315, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.509857, `rotation3` = -0.860259
WHERE `guid` = 6975024 AND `id` = 520066 AND `map` = 0
  AND `position_x` BETWEEN -8547.05 AND -8546.95
  AND `position_y` BETWEEN -517.55 AND -517.45
  AND `position_z` BETWEEN 146.43 AND 146.45;
