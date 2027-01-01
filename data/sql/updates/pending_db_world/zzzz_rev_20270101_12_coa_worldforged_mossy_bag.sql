-- Worldforged Mossy Bag (90626) at Crown Guard Tower held the level 1 bag of the same name, which is a Shadowglen item.
-- Remove it. Moss Picker's Pouch in Shadowglen still holds the bag.
DELETE FROM `gameobject` WHERE `guid` = 6940770 AND `id` = 90626 AND `map` = 0;
