-- Cleanin' da Faire (90079, #16792): criterion 60154 counts 500 Non-Recyclable Waste 558524, which nothing gave. Every
-- Trash pile 2300135 now holds one, next to the Recyclable Scrap 558504 of the two trash quests.
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 2300135 AND `Item` = 558524;
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(2300135, 558524, 0, 100, 0, 1, 0, 1, 1, 'Trash - Non-Recyclable Waste');
