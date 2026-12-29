-- #16956: Worldforged Elven Necklace (254571, holds Quel'Danil Amulet) was far too large in The Hinterlands. Halve
-- its size.
UPDATE `gameobject_template` SET `size` = 0.5 WHERE `entry` = 254571;
