-- Worldforged Apothecary's Lantern (1345003, guid 6940062), Tirisfal Glades (#15158): rev_20261014_95 put it on the
-- ground under the Alchemist Table. Move it to the realm's Flickering Lantern (same display 100513), which the
-- AscensionDB catalogue saw 4 times at this spot.
UPDATE `gameobject` SET `position_x` = 2651.857, `position_y` = 1048.006, `position_z` = 106.333
WHERE `guid` = 6940062 AND `id` = 1345003 AND `map` = 0
  AND `position_x` BETWEEN 2648.45 AND 2649.45 AND `position_y` BETWEEN 1054.52 AND 1055.52
  AND ABS(`position_z` - 104.613) < 0.01;
