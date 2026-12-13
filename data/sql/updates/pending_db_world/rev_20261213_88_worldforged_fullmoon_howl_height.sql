-- Worldforged Fullmoon Howl (1345057, guid 6975011), Duskwood (#15686): rev_20261024_90 took the height of a creature
-- 7.1 yd away (33.75); the terrain under the spawn is 34.10, so 0.35 yd of the necklace was in the ground.
UPDATE `gameobject` SET `position_z` = 34.10
WHERE `guid` = 6975011 AND `id` = 1345057 AND `map` = 0
  AND `position_x` BETWEEN -10204.35 AND -10204.25
  AND `position_y` BETWEEN -69.35 AND -69.25
  AND ABS(`position_z` - 33.75) < 0.01;
