-- Worldforged Venture Co. Ring (object 90345), The Venture Co. Mine, Mulgore (#15324): 2026_09_23_05 moved the mine
-- spawn 6942382 2.8 yd off the realm's object and kept its height, so it hung beside a crate; restore the first-pass
-- observed spot (6900922). The surface copy 6942383 is the same object projected from the rounded Mulgore map pin.
UPDATE `gameobject` SET `position_x` = -1862.881, `position_y` = -1115.779, `position_z` = 97.813
WHERE `guid` = 6942382 AND `id` = 90345 AND `map` = 1
  AND `position_x` BETWEEN -1865.45 AND -1865.35
  AND `position_y` BETWEEN -1117.45 AND -1117.35
  AND `position_z` BETWEEN 97.81 AND 97.82;
DELETE FROM `gameobject`
WHERE `guid` = 6942383 AND `id` = 90345 AND `map` = 1
  AND `position_x` BETWEEN -1865.35 AND -1865.25
  AND `position_y` BETWEEN -1087.05 AND -1086.95;
