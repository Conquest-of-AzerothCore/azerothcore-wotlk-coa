-- Boatripper (255449) drops the Sigil of Boatripper (355194) at 1%, as the other rares' Sigils drop
UPDATE `creature_template` SET `lootid` = 255449 WHERE `entry` = 255449;
DELETE FROM `creature_loot_template` WHERE `Entry` = 255449 AND `Item` = 355194;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(255449, 355194, 0, 1, 0, 1, 0, 1, 1, 'Boatripper - Sigil of Boatripper');
