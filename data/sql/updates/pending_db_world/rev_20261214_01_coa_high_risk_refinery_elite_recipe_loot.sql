UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` IN (911882, 918547, 918550, 918555, 918562, 918588, 918590, 918591, 918647) AND `lootid` = 0;

DELETE FROM `creature_loot_template` WHERE `Entry` IN (911882, 918547, 918550, 918555, 918562, 918588, 918590, 918591, 918647) AND `Item` = 970000 AND `Reference` = 970000;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(911882, 970000, 970000, 37.133, 0, 1, 0, 1, 1, 'Hell-Touched Warlock - Blackmarket recipes'),
(918547, 970000, 970000, 34.293, 0, 1, 0, 1, 1, 'Plague Grower - Blackmarket recipes'),
(918550, 970000, 970000, 34.861, 0, 1, 0, 1, 1, 'Dark Enchantress - Blackmarket recipes'),
(918555, 970000, 970000, 31.169, 0, 1, 0, 1, 1, 'Vile Butcher - Blackmarket recipes'),
(918562, 970000, 970000, 33.796, 0, 1, 0, 1, 1, 'Twilight Delver - Blackmarket recipes'),
(918588, 970000, 970000, 34.293, 0, 1, 0, 1, 1, 'Highborne Tailor - Blackmarket recipes'),
(918590, 970000, 970000, 33.654, 0, 1, 0, 1, 1, 'Sorrowful Spirit - Blackmarket recipes'),
(918591, 970000, 970000, 34.08, 0, 1, 0, 1, 1, 'Sorrowful Spirit - Blackmarket recipes'),
(918647, 970000, 970000, 34.293, 0, 1, 0, 1, 1, 'Goblin Tanner - Blackmarket recipes');
