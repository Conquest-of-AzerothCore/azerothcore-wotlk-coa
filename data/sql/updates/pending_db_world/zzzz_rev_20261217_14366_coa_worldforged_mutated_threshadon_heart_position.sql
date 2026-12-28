-- #14366: Restore Mutated Threshadon Heart (96184) onto the Fresh Threshadon Carcass in Un'Goro (realm dump position).
UPDATE `gameobject` SET `position_x` = -7371.22, `position_y` = -2006.36, `position_z` = -266.137
WHERE `guid` = 6942168 AND `id` = 96184 AND `map` = 1
  AND `position_x` BETWEEN -7373.5 AND -7373.3 AND `position_y` BETWEEN -2009.8 AND -2009.6
  AND `position_z` BETWEEN -270.1 AND -270.08;
