-- Magistrate Barthilas, Heroic (110435): his own loot list (rev_20261016_30) left out the Key to the City (12382)
-- that his Normal list (10435) drops at 100 %, so a Heroic group could not get the Service Entrance key (#15257).
DELETE FROM `creature_loot_template` WHERE `Entry` = 110435 AND `Item` = 12382 AND `Reference` = 0 AND `GroupId` = 0;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(110435, 12382, 0, 100, 0, 1, 0, 1, 1, 'Magistrate Barthilas (Heroic) - Key to the City');
