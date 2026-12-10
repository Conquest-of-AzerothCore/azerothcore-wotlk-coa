-- 64601 keeps its own loot table: the instanced fight does not drop the open-world Sinew and Scale.
-- Health follows the real head count (1.6M a player, 24 players = the Ascension kill).
UPDATE `coa_world_boss` SET `min_players` = 1 WHERE `entry` = 64601;
UPDATE `creature_template` SET `lootid` = 64601 WHERE `entry` = 64601;
DELETE FROM `creature_loot_template` WHERE `Entry` = 64601;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`) VALUES
(64601, 17070, 0, 0, 0, 1, 1, 1, 1, 'Azuregos - Fang of the Mystics'),
(64601, 18202, 0, 0, 0, 1, 1, 1, 1, 'Azuregos - Eskhandar''s Left Claw'),
(64601, 18208, 0, 0, 0, 1, 1, 1, 1, 'Azuregos - Drape of Benediction'),
(64601, 18541, 0, 0, 0, 1, 1, 1, 1, 'Azuregos - Puissant Cape'),
(64601, 18542, 0, 0, 0, 1, 1, 1, 1, 'Azuregos - Typhoon'),
(64601, 18545, 0, 0, 0, 1, 1, 1, 1, 'Azuregos - Leggings of Arcane Supremacy'),
(64601, 18547, 0, 0, 0, 1, 1, 1, 1, 'Azuregos - Unmelting Ice Girdle'),
(64601, 19130, 0, 0, 0, 1, 1, 1, 1, 'Azuregos - Cold Snap'),
(64601, 19131, 0, 0, 0, 1, 1, 1, 1, 'Azuregos - Snowblind Shoes'),
(64601, 19132, 0, 0, 0, 1, 1, 1, 1, 'Azuregos - Crystal Adorned Crown'),
(64601, 1180234, 0, 1, 0, 1, 0, 1, 1, 'Azuregos - Draconic Warhorn: Azuregos'),
(64601, 11938, 0, 100, 0, 1, 0, 1, 1, 'Azuregos - Sack of Gems');
