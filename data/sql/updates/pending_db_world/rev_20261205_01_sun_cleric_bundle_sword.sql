DELETE FROM `item_loot_template` WHERE `Entry` = 2615025 AND `Item` IN (106562, 175248);
INSERT INTO `item_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`) VALUES
(2615025, 175248, 0, 100, 0, 1, 0, 1, 1);

UPDATE `item_template`
SET `description` = REPLACE(`description`, '- Astral Authority', '- Selfless Bearer''s Blade')
WHERE `entry` = 2615025;
