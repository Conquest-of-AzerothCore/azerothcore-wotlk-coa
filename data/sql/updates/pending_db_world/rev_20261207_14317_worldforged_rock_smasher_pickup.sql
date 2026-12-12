-- Worldforged Rock Smasher pickup (object 9900008, spawn 6970004), Ashenvale (#14317): the LootCollector placeholder
-- was copied from 'Apprentice Staff' (name and staff display 1010931) but loots Rock Smasher (515442). Give it the
-- reward's name and the maul model 515123 that the realm object 515442 uses for this item.
UPDATE `gameobject_template` SET `name` = 'Rock Smasher', `displayId` = 515123
WHERE `entry` = 9900008 AND `name` = 'Apprentice Staff' AND `displayId` = 1010931;
