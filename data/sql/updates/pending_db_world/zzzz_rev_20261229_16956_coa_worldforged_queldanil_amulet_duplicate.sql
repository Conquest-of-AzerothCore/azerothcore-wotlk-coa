-- #16956: remove the floating Worldforged Elven Necklace 6940422 (254571, holds Quel'Danil Amulet) in The Hinterlands.
-- Spawn 6940918, 96 yd away on the ground, holds the same item and stays.
DELETE FROM `gameobject` WHERE `guid` = 6940422 AND `id` = 254571 AND `map` = 0;
