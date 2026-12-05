-- Bloodforged items: restore stat lines for 85 low-level items (84 in coa_bloodforged_catalogue plus
-- Bloodforged Dragon's Call via Bloody Jar) that carried stats scaled from their level-60 @Heroic Dungeon@
-- (155xxxx/156xxxx) twins instead of Ascension's ~85% conversion from their Classic base items, preserving
-- Bloodforged resilience ratings and restoring Bloodforged Mordresh's Lifeless Skull's off-hand equip spell.
-- All statements assign fixed column values so reapplying leaves item_template unchanged.

-- Bloodforged Lavishly Jeweled Ring
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 5, `stat_type2` = 31, `stat_value2` = 2, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6001156;

-- Bloodforged Avenger's Armor
UPDATE `item_template` SET `stat_type1` = 4, `stat_value1` = 13, `stat_type2` = 7, `stat_value2` = 5, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6001488;

-- Bloodforged Ring of Precision
UPDATE `item_template` SET `stat_type1` = 3, `stat_value1` = 5, `stat_type2` = 6, `stat_value2` = 3, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6001491;

-- Bloodforged Buzzer Blade
UPDATE `item_template` SET `stat_type1` = 32, `stat_value1` = 4, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6002169;

-- Bloodforged Mantle of Thieves
UPDATE `item_template` SET `stat_type1` = 3, `stat_value1` = 9, `stat_type2` = 31, `stat_value2` = 3, `stat_type3` = 7, `stat_value3` = 3, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6002264;

-- Bloodforged Staff of the Blessed Seer
UPDATE `item_template` SET `stat_type1` = 6, `stat_value1` = 3, `stat_type2` = 7, `stat_value2` = 2, `stat_type3` = 45, `stat_value3` = 11, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6002271;

-- Bloodforged Kam's Walking Stick
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 9, `stat_type2` = 45, `stat_value2` = 10, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6002280;

-- Bloodforged Curve-bladed Ripper
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 4, `stat_type2` = 4, `stat_value2` = 7, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6002815;

-- Bloodforged Jimmied Handcuffs
UPDATE `item_template` SET `stat_type1` = 4, `stat_value1` = 3, `stat_type2` = 7, `stat_value2` = 6, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6003228;

-- Bloodforged Crested Scepter
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 4, `stat_type2` = 5, `stat_value2` = 2, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6003414;

-- Bloodforged Martyr's Chain
UPDATE `item_template` SET `stat_type1` = 14, `stat_value1` = 4, `stat_type2` = 7, `stat_value2` = 7, `stat_type3` = 4, `stat_value3` = 7, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6003416;

-- Bloodforged Cruel Barb
UPDATE `item_template` SET `stat_type1` = 38, `stat_value1` = 10, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6005191;

-- Bloodforged Taskmaster Axe
UPDATE `item_template` SET `stat_type1` = 6, `stat_value1` = 7, `stat_type2` = 7, `stat_value2` = 7, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6005194;

-- Bloodforged Cookie's Stirring Rod
UPDATE `item_template` SET `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6005198;

-- Bloodforged Smelting Pants
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 7, `stat_type2` = 32, `stat_value2` = 6, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6005199;

-- Bloodforged Emberstone Staff
UPDATE `item_template` SET `stat_type1` = 6, `stat_value1` = 5, `stat_type2` = 7, `stat_value2` = 5, `stat_type3` = 5, `stat_value3` = 4, `stat_type4` = 45, `stat_value4` = 7, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6005201;

-- Bloodforged Corsair's Overshirt
UPDATE `item_template` SET `stat_type1` = 6, `stat_value1` = 9, `stat_type2` = 7, `stat_value2` = 4, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6005202;

-- Bloodforged Firebelcher
UPDATE `item_template` SET `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6005243;

-- Bloodforged Serpent's Shoulders
UPDATE `item_template` SET `stat_type1` = 3, `stat_value1` = 8, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6005404;

-- Bloodforged Gold-plated Buckler
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 4, `stat_type2` = 3, `stat_value2` = 2, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6005443;

-- Bloodforged Miner's Cape
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 5, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6005444;

-- Bloodforged Serpent Gloves
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 5, `stat_type2` = 45, `stat_value2` = 6, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6005970;

-- Bloodforged Commander's Crest
UPDATE `item_template` SET `stat_type1` = 13, `stat_value1` = 3, `stat_type2` = 7, `stat_value2` = 3, `stat_type3` = 4, `stat_value3` = 5, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006320;

-- Bloodforged Silverlaine's Family Seal
UPDATE `item_template` SET `stat_type1` = 4, `stat_value1` = 6, `stat_type2` = 7, `stat_value2` = 3, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006321;

-- Bloodforged Fenrus' Hide
UPDATE `item_template` SET `stat_type1` = 3, `stat_value1` = 5, `stat_type2` = 7, `stat_value2` = 4, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006340;

-- Bloodforged Belt of Arugal
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 9, `stat_type2` = 6, `stat_value2` = 3, `stat_type3` = 45, `stat_value3` = 2, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006392;

-- Bloodforged Slime-encrusted Pads
UPDATE `item_template` SET `stat_type1` = 43, `stat_value1` = 4, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006461;

-- Bloodforged Deep Fathom Ring
UPDATE `item_template` SET `stat_type1` = 6, `stat_value1` = 5, `stat_type2` = 7, `stat_value2` = 3, `stat_type3` = 5, `stat_value3` = 3, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006463;

-- Bloodforged Living Root
UPDATE `item_template` SET `stat_type1` = 6, `stat_value1` = 10, `stat_type2` = 7, `stat_value2` = 2, `stat_type3` = 45, `stat_value3` = 5, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006631;

-- Bloodforged Feyscale Cloak
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 3, `stat_type2` = 45, `stat_value2` = 4, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006632;

-- Bloodforged Tusken Helm
UPDATE `item_template` SET `stat_type1` = 4, `stat_value1` = 10, `stat_type2` = 3, `stat_value2` = 10, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006686;

-- Bloodforged Corpsemaker
UPDATE `item_template` SET `stat_type1` = 4, `stat_value1` = 13, `stat_type2` = 7, `stat_value2` = 7, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006687;

-- Bloodforged Whisperwind Headdress
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 3, `stat_type2` = 5, `stat_value2` = 6, `stat_type3` = 6, `stat_value3` = 6, `stat_type4` = 45, `stat_value4` = 12, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006688;

-- Bloodforged Nightstalker Bow
UPDATE `item_template` SET `stat_type1` = 3, `stat_value1` = 3, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006696;

-- Bloodforged Batwing Mantle
UPDATE `item_template` SET `stat_type1` = 6, `stat_value1` = 4, `stat_type2` = 5, `stat_value2` = 9, `stat_type3` = 45, `stat_value3` = 3, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006697;

-- Bloodforged Gaze Dreamer Pants
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 6, `stat_type2` = 6, `stat_value2` = 5, `stat_type3` = 45, `stat_value3` = 10, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006903;

-- Bloodforged Reef Axe
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 9, `stat_type2` = 38, `stat_value2` = 17, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006905;

-- Bloodforged Tortoise Armor
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 5, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006907;

-- Bloodforged Ghamoo-ra's Bind
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 3, `stat_type2` = 5, `stat_value2` = 3, `stat_type3` = 45, `stat_value3` = 7, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006908;

-- Bloodforged Leech Pants
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 4, `stat_type2` = 6, `stat_value2` = 13, `stat_type3` = 7, `stat_value3` = 1, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006910;

-- Bloodforged Moss Cinch
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 9, `stat_type2` = 7, `stat_value2` = 4, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6006911;

-- Bloodforged Bloodmage Mantle
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 7, `stat_type2` = 6, `stat_value2` = 3, `stat_type3` = 32, `stat_value3` = 9, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6007684;

-- Bloodforged Ironspine's Fist
UPDATE `item_template` SET `stat_type1` = 4, `stat_value1` = 6, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6007687;

-- Bloodforged Embalmed Shroud
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 9, `stat_type2` = 7, `stat_value2` = 6, `stat_type3` = 45, `stat_value3` = 12, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6007691;

-- Bloodforged Blighted Leggings
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 6, `stat_type2` = 45, `stat_value2` = 17, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6007709;

-- Bloodforged Loksey's Training Stick
UPDATE `item_template` SET `stat_type1` = 38, `stat_value1` = 34, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6007710;

-- Bloodforged Robe of Doan
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 3, `stat_type2` = 6, `stat_value2` = 11, `stat_type3` = 45, `stat_value3` = 12, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6007711;

-- Bloodforged Mantle of Doan
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 8, `stat_type2` = 6, `stat_value2` = 6, `stat_type3` = 31, `stat_value3` = 8, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6007712;

-- Bloodforged Whitemane's Chapeau
UPDATE `item_template` SET `stat_type1` = 6, `stat_value1` = 12, `stat_type2` = 5, `stat_value2` = 10, `stat_type3` = 7, `stat_value3` = 8, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6007720;

-- Bloodforged Gauntlets of Divinity
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 6, `stat_type2` = 38, `stat_value2` = 27, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6007724;

-- Bloodforged Dog Training Gloves
UPDATE `item_template` SET `stat_type1` = 4, `stat_value1` = 7, `stat_type2` = 3, `stat_value2` = 7, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6007756;

-- Bloodforged Baelog's Shortbow
UPDATE `item_template` SET `stat_type1` = 31, `stat_value1` = 6, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6009400;

-- Bloodforged Grimlok's Tribal Vestments
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 9, `stat_type2` = 6, `stat_value2` = 12, `stat_type3` = 5, `stat_value3` = 4, `stat_type4` = 45, `stat_value4` = 13, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6009415;

-- Bloodforged Ginn-su Sword
UPDATE `item_template` SET `stat_type1` = 3, `stat_value1` = 7, `stat_type2` = 4, `stat_value2` = 3, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6009424;

-- Bloodforged Grubbis Paws
UPDATE `item_template` SET `stat_type1` = 3, `stat_value1` = 4, `stat_type2` = 4, `stat_value2` = 5, `stat_type3` = 7, `stat_value3` = 8, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6009445;

-- Bloodforged Acidic Walkers
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 7, `stat_type2` = 6, `stat_value2` = 3, `stat_type3` = 45, `stat_value3` = 4, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6009454;

-- Bloodforged Glass Shooter
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 4, `stat_type2` = 6, `stat_value2` = 3, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6009456;

-- Bloodforged Gahz'rilla Scale Armor
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 9, `stat_type2` = 43, `stat_value2` = 9, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6009469;

-- Bloodforged The Minotaur
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 20, `stat_type2` = 6, `stat_value2` = 4, `stat_type3` = 4, `stat_value3` = 7, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6009481;

-- Bloodforged Flaming Incinerator
UPDATE `item_template` SET `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6009483;

-- Bloodforged Blackmetal Cape
UPDATE `item_template` SET `stat_type1` = 3, `stat_value1` = 10, `stat_type2` = 7, `stat_value2` = 4, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6009512;

-- Bloodforged Mordresh's Lifeless Skull
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 4, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0, `spellid_3` = 460613, `spelltrigger_3` = 1, `spellcharges_3` = 0, `spellcooldown_3` = 0, `spellcategory_3` = 0, `spellcategorycooldown_3` = 0 WHERE `entry` = 6010770;

-- Bloodforged Carapace of Tuten'kash
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 13, `stat_type2` = 4, `stat_value2` = 9, `stat_type3` = 3, `stat_value3` = 7, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6010775;

-- Bloodforged Drakeclaw Band
UPDATE `item_template` SET `stat_type1` = 12, `stat_value1` = 5, `stat_type2` = 35, `stat_value2` = 6, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6010795;

-- Bloodforged Atal'alarion's Tusk Ring
UPDATE `item_template` SET `stat_type1` = 4, `stat_value1` = 15, `stat_type2` = 7, `stat_value2` = 7, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6010798;

-- Bloodforged Vestments of the Atal'ai Prophet
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 9, `stat_type2` = 6, `stat_value2` = 15, `stat_type3` = 32, `stat_value3` = 15, `stat_type4` = 35, `stat_value4` = 18, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6010806;

-- Bloodforged Kilt of the Atal'ai Prophet
UPDATE `item_template` SET `stat_type1` = 6, `stat_value1` = 15, `stat_type2` = 5, `stat_value2` = 3, `stat_type3` = 7, `stat_value3` = 8, `stat_type4` = 45, `stat_value4` = 18, `stat_type5` = 35, `stat_value5` = 17, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6010807;

-- Bloodforged The Dragon's Eye
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 5, `stat_type2` = 6, `stat_value2` = 9, `stat_type3` = 45, `stat_value3` = 10, `stat_type4` = 35, `stat_value4` = 6, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6010829;

-- Bloodforged Horns of Eranikus
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 15, `stat_type2` = 5, `stat_value2` = 10, `stat_type3` = 43, `stat_value3` = 8, `stat_type4` = 35, `stat_value4` = 14, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6010833;

-- Bloodforged Rod of Corrosion
UPDATE `item_template` SET `stat_type1` = 32, `stat_value1` = 9, `stat_type2` = 35, `stat_value2` = 8, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6010836;

-- Bloodforged Dragon's Call
UPDATE `item_template` SET `stat_type1` = 35, `stat_value1` = 8, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6010847;

-- Bloodforged Heaven's Light
UPDATE `item_template` SET `stat_type1` = 4, `stat_value1` = 3, `stat_type2` = 3, `stat_value2` = 3, `stat_type3` = 6, `stat_value3` = 4, `stat_type4` = 5, `stat_value4` = 3, `stat_type5` = 7, `stat_value5` = 3, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6013026;

-- Bloodforged Plated Fist of Hakoo
UPDATE `item_template` SET `stat_type1` = 4, `stat_value1` = 9, `stat_type2` = 3, `stat_value2` = 9, `stat_type3` = 7, `stat_value3` = 9, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6013071;

-- Bloodforged Skibi's Pendant
UPDATE `item_template` SET `stat_type1` = 4, `stat_value1` = 4, `stat_type2` = 3, `stat_value2` = 11, `stat_type3` = 6, `stat_value3` = 3, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6013089;

-- Bloodforged Blackflame Cape
UPDATE `item_template` SET `stat_type1` = 3, `stat_value1` = 10, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6013109;

-- Bloodforged Belt of the Gladiator
UPDATE `item_template` SET `stat_type1` = 4, `stat_value1` = 15, `stat_type2` = 7, `stat_value2` = 6, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6013134;

-- Bloodforged Cavedweller Bracers
UPDATE `item_template` SET `stat_type1` = 4, `stat_value1` = 3, `stat_type2` = 7, `stat_value2` = 3, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6014147;

-- Bloodforged Subterranean Cape
UPDATE `item_template` SET `stat_type1` = 3, `stat_value1` = 3, `stat_type2` = 4, `stat_value2` = 3, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6014149;

-- Bloodforged Robe of Evocation
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 4, `stat_type2` = 7, `stat_value2` = 3, `stat_type3` = 32, `stat_value3` = 4, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6014150;

-- Bloodforged Edgemaster's Handguards
UPDATE `item_template` SET `stat_type1` = 31, `stat_value1` = 16, `stat_type2` = 37, `stat_value2` = 14, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6014551;

-- Bloodforged Noxious Shooter
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 6, `stat_type2` = 32, `stat_value2` = 4, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6017745;

-- Bloodforged Noxxion's Shackles
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 4, `stat_type2` = 4, `stat_value2` = 13, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6017746;

-- Bloodforged Satyrmane Sash
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 14, `stat_type2` = 7, `stat_value2` = 9, `stat_type3` = 45, `stat_value3` = 10, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6017755;

-- Bloodforged Zum'rah's Vexing Cane
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 9, `stat_type2` = 7, `stat_value2` = 9, `stat_type3` = 45, `stat_value3` = 18, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6018082;

-- Bloodforged Branded Leather Bracers
UPDATE `item_template` SET `stat_type1` = 7, `stat_value1` = 5, `stat_type2` = 38, `stat_value2` = 17, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `stat_type8` = 0, `stat_value8` = 0, `stat_type9` = 0, `stat_value9` = 0, `stat_type10` = 0, `stat_value10` = 0 WHERE `entry` = 6019508;
