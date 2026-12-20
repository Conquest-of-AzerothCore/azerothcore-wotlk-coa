-- Return the Fishing Pole. item_template 5055566 already starts 982259.
-- Keep both existing actors and all ordinary Defias loot, including Fishing Pole 6256.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 2
WHERE `entry` = 776783 AND `name` = 'Everard Handor' AND `faction` = 12 AND (`npcflag` & 2) = 0;

DELETE FROM `creature_questender` WHERE `quest` IN (982259);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(776783, 982259);

DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 35913 AND `ItemId` = 5055566;
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`) VALUES
(35913, 0, 5055566);

-- Exiles creature_loot 35913,5055566,100,1,1,0,,f,0. The first rod starts the quest.
-- LootItem::AllowedForPlayer handles the unique count, quest status and reward history.
DELETE FROM `creature_loot_template` WHERE `Entry` = 35913 AND `Item` = 5055566;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(35913, 5055566, 0, 100, 0, 1, 0, 1, 1, 'Defias Fisherman - Lost Fishing Rod starts Return the Fishing Pole');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` = 35913 AND `SourceEntry` = 5055566 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `NegativeCondition`, `Comment`) VALUES
(1, 35913, 5055566, 0, 0, 16, 0, 1101, 0, 0, 'Lost Fishing Rod - Alliance races able to return it to Everard'),
(1, 35913, 5055566, 0, 0, 27, 0, 10, 3, 0, 'Lost Fishing Rod - minimum quest level 10');
