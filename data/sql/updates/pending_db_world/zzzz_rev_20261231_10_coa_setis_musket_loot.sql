DELETE FROM `creature_loot_template` WHERE `Entry` = 64600 AND `Item` = 17303;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
  `MinCount`, `MaxCount`, `Comment`) VALUES
(64600, 17303, 0, 0, 0, 1, 1, 1, 1, 'Setis - Musket of the Gate Warden');
