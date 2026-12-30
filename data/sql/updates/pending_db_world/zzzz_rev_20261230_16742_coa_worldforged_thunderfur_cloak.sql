-- #16742: Worldforged Gregan Tanning Rack (515866, holds Thunderfur Cloak) also stood in Mulgore, and Worldforged
-- Everdark Shard (254402) also stood in Mulgore and in Teldrassil. Remove those three spawns. The Everdark Shard in
-- Dustwallow Marsh stays.
DELETE FROM `gameobject` WHERE `guid` = 6942321 AND `id` = 515866 AND `map` = 1;
DELETE FROM `gameobject` WHERE `guid` = 6941703 AND `id` = 254402 AND `map` = 1;
DELETE FROM `gameobject` WHERE `guid` = 6941705 AND `id` = 254402 AND `map` = 1;
-- The Gregan Tanning Rack in Feralas was full size and stood on the hillside at (-3570.8, 2313.9, 71.069). It is back
-- at its recorded position in Gregan Brewspewer's camp, 24 yd away, at 0.455 size.
UPDATE `gameobject` SET `position_x` = -3554.143, `position_y` = 2298.331, `position_z` = 62.661,
    `orientation` = 2.6622, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.97141,
    `rotation3` = 0.237407
WHERE `guid` = 6942320 AND `id` = 515866 AND `map` = 1;
UPDATE `gameobject_template` SET `size` = 0.455 WHERE `entry` = 515866;
