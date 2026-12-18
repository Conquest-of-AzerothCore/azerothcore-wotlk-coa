-- Rescale 21 legacy Heroic (ilvl 61, 151xxxx/152xxxx) and Mythic (ilvl 64, 161xxxx/162xxxx) dungeon item
-- pairs (42 rows) whose armor, block, weapon damage, and item level scaled while stat_value1..4 remained at
-- their Classic base (ilvl 20-51) values. Target budgets are calibrated to the WotLK L^(3/2) slot medians of
-- the 826 matched Heroic 61 / Mythic 64 pairs in coa_dungeon_loot_variant, preserving original stat_type1..4
-- and ratios; pure-SP wands match Lethtendris's Wand and Skul's Ghastly Touch at +16/+19 SP.
-- All statements assign fixed column values so reapplying leaves item_template unchanged.

-- Scarlet Leggings (Legs: Str/Sta)
UPDATE `item_template` SET `stat_value1` = 30, `stat_value2` = 15 WHERE `entry` = 1510330;
UPDATE `item_template` SET `stat_value1` = 37, `stat_value2` = 18 WHERE `entry` = 1610330;

-- Leggings of the Fang (Legs: Str/Sta/Agi)
UPDATE `item_template` SET `stat_value1` = 14, `stat_value2` = 12, `stat_value3` = 26 WHERE `entry` = 1510410;
UPDATE `item_template` SET `stat_value1` = 18, `stat_value2` = 14, `stat_value3` = 32 WHERE `entry` = 1610410;

-- Footpads of the Fang (Feet: Sta/Agi)
UPDATE `item_template` SET `stat_value1` = 19, `stat_value2` = 19 WHERE `entry` = 1510411;
UPDATE `item_template` SET `stat_value1` = 23, `stat_value2` = 23 WHERE `entry` = 1610411;

-- Belt of the Fang (Waist: Sta/Agi)
UPDATE `item_template` SET `stat_value1` = 22, `stat_value2` = 18 WHERE `entry` = 1510412;
UPDATE `item_template` SET `stat_value1` = 25, `stat_value2` = 21 WHERE `entry` = 1610412;

-- Swine Fists (Hands: Str/Agi)
UPDATE `item_template` SET `stat_value1` = 20, `stat_value2` = 18 WHERE `entry` = 1510760;
UPDATE `item_template` SET `stat_value1` = 23, `stat_value2` = 21 WHERE `entry` = 1610760;

-- Plaguerot Sprig (Wand: SP)
UPDATE `item_template` SET `stat_value1` = 16 WHERE `entry` = 1510766;
UPDATE `item_template` SET `stat_value1` = 19 WHERE `entry` = 1610766;

-- Flameseer Mantle (Shoulders: Spi/SP)
UPDATE `item_template` SET `stat_value1` = 18, `stat_value2` = 21 WHERE `entry` = 1511310;
UPDATE `item_template` SET `stat_value1` = 20, `stat_value2` = 24 WHERE `entry` = 1611310;

-- Emberscale Cape (Back: Spi/Sta)
UPDATE `item_template` SET `stat_value1` = 11, `stat_value2` = 17 WHERE `entry` = 1511311;
UPDATE `item_template` SET `stat_value1` = 13, `stat_value2` = 20 WHERE `entry` = 1611311;

-- Sandstalker Ankleguards (Feet: Agi/Hit/AP)
UPDATE `item_template` SET `stat_value1` = 25, `stat_value2` = 4, `stat_value3` = 18 WHERE `entry` = 1512470;
UPDATE `item_template` SET `stat_value1` = 31, `stat_value2` = 5, `stat_value3` = 22 WHERE `entry` = 1612470;

-- Desertwalker Cane (Off-hand: Spi/Int/Sta/SP)
UPDATE `item_template` SET `stat_value1` = 16, `stat_value2` = 5, `stat_value3` = 6, `stat_value4` = 12
WHERE `entry` = 1512471;
UPDATE `item_template` SET `stat_value1` = 19, `stat_value2` = 6, `stat_value3` = 7, `stat_value4` = 15
WHERE `entry` = 1612471;

-- Kresh's Back (Shield: Defense Rating)
UPDATE `item_template` SET `stat_value1` = 23 WHERE `entry` = 1513245;
UPDATE `item_template` SET `stat_value1` = 28 WHERE `entry` = 1613245;

-- Nature's Embrace (Chest/Robe: MP5/SP)
UPDATE `item_template` SET `stat_value1` = 16, `stat_value2` = 37 WHERE `entry` = 1517741;
UPDATE `item_template` SET `stat_value1` = 19, `stat_value2` = 44 WHERE `entry` = 1617741;

-- Fungus Shroud Armor (Chest: Agi/Sta)
UPDATE `item_template` SET `stat_value1` = 34, `stat_value2` = 13 WHERE `entry` = 1517742;
UPDATE `item_template` SET `stat_value1` = 40, `stat_value2` = 16 WHERE `entry` = 1617742;

-- Bloomsprout Headpiece (Head: Sta/Agi/AP)
UPDATE `item_template` SET `stat_value1` = 21, `stat_value2` = 12, `stat_value3` = 43 WHERE `entry` = 1517767;
UPDATE `item_template` SET `stat_value1` = 25, `stat_value2` = 14, `stat_value3` = 51 WHERE `entry` = 1617767;

-- Scorn's Focal Dagger (Main Hand: SP)
UPDATE `item_template` SET `stat_value1` = 54 WHERE `entry` = 1523168;
UPDATE `item_template` SET `stat_value1` = 65 WHERE `entry` = 1623168;

-- Scorn's Icy Choker (Neck: Int/Sta/SP)
UPDATE `item_template` SET `stat_value1` = 12, `stat_value2` = 10, `stat_value3` = 14 WHERE `entry` = 1523169;
UPDATE `item_template` SET `stat_value1` = 13, `stat_value2` = 11, `stat_value3` = 15 WHERE `entry` = 1623169;

-- The Frozen Clutch (Hands: Sta/AP)
UPDATE `item_template` SET `stat_value1` = 19, `stat_value2` = 38 WHERE `entry` = 1523170;
UPDATE `item_template` SET `stat_value1` = 22, `stat_value2` = 43 WHERE `entry` = 1623170;

-- The Axe of Severing (Two-Hand: Str)
UPDATE `item_template` SET `stat_value1` = 37 WHERE `entry` = 1523171;
UPDATE `item_template` SET `stat_value1` = 46 WHERE `entry` = 1623171;

-- Abomination Skin Leggings (Legs: Int/Sta/SP)
UPDATE `item_template` SET `stat_value1` = 19, `stat_value2` = 17, `stat_value3` = 21 WHERE `entry` = 1523173;
UPDATE `item_template` SET `stat_value1` = 23, `stat_value2` = 20, `stat_value3` = 26 WHERE `entry` = 1623173;

-- Lady Falther'ess' Finger (Wand: SP)
UPDATE `item_template` SET `stat_value1` = 16 WHERE `entry` = 1523177;
UPDATE `item_template` SET `stat_value1` = 19 WHERE `entry` = 1623177;

-- Mantle of Lady Falther'ess (Back: Int/SP)
UPDATE `item_template` SET `stat_value1` = 15, `stat_value2` = 15 WHERE `entry` = 1523178;
UPDATE `item_template` SET `stat_value1` = 18, `stat_value2` = 18 WHERE `entry` = 1623178;
