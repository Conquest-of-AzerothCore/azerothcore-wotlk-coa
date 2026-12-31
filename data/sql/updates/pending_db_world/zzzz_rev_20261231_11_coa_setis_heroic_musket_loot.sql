DELETE FROM `creature_loot_template` WHERE `Entry` = 64600 AND `Item` = 317303;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
  `MinCount`, `MaxCount`, `Comment`) VALUES
(64600, 317303, 0, 0, 0, 2, 2, 1, 1, 'Setis (heroic) - Musket of the Gate Warden');
