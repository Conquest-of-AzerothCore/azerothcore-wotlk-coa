-- Worldforged Gnoll Subdue Wand (90312) and Cursed Fang Remains (90314), #15144: rev_20261014_95 placed Swamp of
-- Sorrows copies from pins that carry the Silverpine finds' map coordinates. The catalogue has both only in
-- Silverpine, where 6942549 and 6942551 stay.
DELETE FROM `gameobject`
WHERE `guid` = 6940556 AND `id` = 90312 AND `map` = 0
  AND `position_x` BETWEEN -9982.650 AND -9981.650
  AND `position_y` BETWEEN -3729.660 AND -3728.660;
DELETE FROM `gameobject`
WHERE `guid` = 6940934 AND `id` = 90314 AND `map` = 0
  AND `position_x` BETWEEN -9975.310 AND -9974.310
  AND `position_y` BETWEEN -3706.490 AND -3705.490;
