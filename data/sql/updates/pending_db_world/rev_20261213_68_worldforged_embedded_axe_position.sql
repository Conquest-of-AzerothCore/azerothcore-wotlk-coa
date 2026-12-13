-- Worldforged Embedded Axe (object 95695, guid 6940611), Elwynn Forest (#14624): rev_20261014_95 dropped it onto
-- the terrain beside the fallen log with an identity rotation. Restore the realm-dump object row (first pass 6901125).
UPDATE `gameobject` SET `position_x` = -9412.893, `position_y` = -1295.27, `position_z` = 49.69,
    `orientation` = 5.23211, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.501678, `rotation3` = -0.865055
WHERE `guid` = 6940611 AND `id` = 95695 AND `map` = 0
  AND `position_x` BETWEEN -9412.66 AND -9412.56
  AND `position_y` BETWEEN -1294.31 AND -1294.21
  AND `position_z` BETWEEN 48.64 AND 48.65;
