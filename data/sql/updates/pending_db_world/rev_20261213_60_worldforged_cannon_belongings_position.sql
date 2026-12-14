-- Worldforged Cannon Loaders (#14332): Cannon Master's Belongings back on the pirate ship deck
UPDATE `gameobject` SET `position_x` = -14968.008, `position_y` = 259.898, `position_z` = 13.327
WHERE `guid` = 6940213 AND `id` = 95712 AND `map` = 0
  AND `position_x` BETWEEN -14954.6 AND -14953.6 AND `position_y` BETWEEN 241.7 AND 242.7
  AND ABS(`position_z` - -24.336) < 0.01;
