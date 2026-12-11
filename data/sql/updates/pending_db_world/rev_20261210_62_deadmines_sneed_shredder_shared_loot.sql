-- Sneed's Shredder (642) and Sneed (643) are one encounter, but the Shredder dropped Buzz Saw or Buzzer Blade and Sneed
-- Taskmaster Axe or Gold-flecked Gloves, so the fight always gave two items. The Shredder is no longer lootable; Sneed
-- drops one of the four, plus the Shredder's quest item and Sneeds Sawed-Off.
UPDATE `creature_template` SET `lootid` = 0, `mingold` = 0, `maxgold` = 0 WHERE `entry` IN (642, 100642, 200642);
DELETE FROM `creature_loot_template` WHERE `Entry` IN (642, 100642, 200642);

DELETE FROM `creature_loot_template` WHERE `Entry` = 643 AND `Item` IN (1937, 2169, 5194, 5195, 7365, 406010);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(643, 1937, 0, 5, 0, 1, 1, 1, 1, 'Sneed - Buzz Saw'),
(643, 2169, 0, 45, 0, 1, 1, 1, 1, 'Sneed - Buzzer Blade'),
(643, 5194, 0, 17.5, 0, 1, 1, 1, 1, 'Sneed - Taskmaster Axe'),
(643, 5195, 0, 32.5, 0, 1, 1, 1, 1, 'Sneed - Gold-flecked Gloves'),
(643, 7365, 0, 100, 1, 1, 0, 1, 1, 'Sneed - Gnoam Sprecklesprocket'),
(643, 406010, 0, 35, 0, 1, 0, 1, 1, 'Sneed - Sneeds Sawed-Off');

DELETE FROM `creature_loot_template` WHERE (`Entry` = 100643 AND `Item` IN (1551937, 1552169)) OR (`Entry` = 200643 AND `Item` IN (1651937, 1652169));
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(100643, 1551937, 0, 0, 0, 1, 1, 1, 1, 'Sneed (Heroic) - Buzz Saw'),
(100643, 1552169, 0, 0, 0, 1, 1, 1, 1, 'Sneed (Heroic) - Buzzer Blade'),
(200643, 1651937, 0, 0, 0, 1, 1, 1, 1, 'Sneed (Mythic) - Buzz Saw'),
(200643, 1652169, 0, 0, 0, 1, 1, 1, 1, 'Sneed (Mythic) - Buzzer Blade');
