UPDATE `item_template`
SET `subclass` = 14,
    `BagFamily` = 8,
    `TotemCategory` = 166,
    `description` = 'Can be equipped in the Wardrobe to allow your companions to automatically skin creatures for you. Also serves as a skinning knife and grants +10 Skinning while carried.'
WHERE `entry` = 190191;

DELETE FROM `item_dbc` WHERE `ID` = 190191;
INSERT INTO `item_dbc` (`ID`, `ClassID`, `SubclassID`, `Sound_Override_Subclassid`, `Material`, `DisplayInfoID`, `InventoryType`, `SheatheType`)
VALUES (190191, 2, 14, -1, 1, 41688, 13, 3);
