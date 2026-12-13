-- Ashenshade Yeti (164473, #15678) and Blackrock Slave (164477, #15680), Pale Reach humanoids, had no loot and no gold:
-- the Pale Reach loot port skipped them. No record of their live drops exists, so they drop like Shadowburn Recruit
-- (164476), the level 27-28 humanoid of the same area (#12354), each with its own level references.
UPDATE `creature_template` SET `lootid` = `entry`, `mingold` = 37, `maxgold` = 129
WHERE `entry` IN (164473, 164477)
  AND `lootid` = 0 AND `mingold` = 0 AND `maxgold` = 0;

DELETE FROM `creature_loot_template` WHERE `Entry` IN (164473, 164477);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`,
    `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(164473, 1, 1000127, 0, 0, 1, 5, 1, 1, 'Ashenshade Yeti - World Loot Level 27'),
(164473, 2, 1000128, 0, 0, 1, 5, 1, 1, 'Ashenshade Yeti - World Loot Level 28'),
(164473, 1205, 0, 2.42, 0, 1, 0, 1, 1, 'Ashenshade Yeti - Melon Juice'),
(164473, 2589, 0, 12.54, 0, 1, 0, 1, 3, 'Ashenshade Yeti - Linen Cloth'),
(164473, 2592, 0, 10.16, 0, 1, 0, 1, 2, 'Ashenshade Yeti - Wool Cloth'),
(164473, 4306, 0, 22.98, 0, 1, 0, 1, 2, 'Ashenshade Yeti - Silk Cloth'),
(164477, 1, 1000126, 0, 0, 1, 5, 1, 1, 'Blackrock Slave - World Loot Level 26'),
(164477, 2, 1000127, 0, 0, 1, 5, 1, 1, 'Blackrock Slave - World Loot Level 27'),
(164477, 1205, 0, 2.42, 0, 1, 0, 1, 1, 'Blackrock Slave - Melon Juice'),
(164477, 2589, 0, 12.54, 0, 1, 0, 1, 3, 'Blackrock Slave - Linen Cloth'),
(164477, 2592, 0, 10.16, 0, 1, 0, 1, 2, 'Blackrock Slave - Wool Cloth'),
(164477, 4306, 0, 22.98, 0, 1, 0, 1, 2, 'Blackrock Slave - Silk Cloth');
