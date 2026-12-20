-- The first Sunken Treasure already exists. Leave its offer, objectives and access alone.
-- Its missing hidden rewards are recorded in Quest.dbc. The waterlogged trunk must give
-- the idol, which already has item_template.startquest = 17010. No duplicate starter.
UPDATE `quest_template` SET `RewardItem1` = 157017, `RewardAmount1` = 1, `RewardItem2` = 375250, `RewardAmount2` = 100
WHERE `ID` = 17009 AND `LogTitle` = 'Sunken Treasure' AND `QuestSortID` = 40 AND `Flags` = 544
AND `RewardItem1` = 0 AND `RewardAmount1` = 0 AND `RewardItem2` = 0 AND `RewardAmount2` = 0
AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 157017 AND `startquest` = 17010)
AND EXISTS (SELECT 1 FROM `gameobject_questender` WHERE `id` = 96005 AND `quest` = 17009);

-- Preserve access for characters who already opened the trunk on an older world,
-- or lost the idol. This can replace one missing quest item and never pays extra runes.
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI'
WHERE `entry` = 96005 AND `type` = 2 AND `name` = 'Waterlogged Trunk' AND `AIName` = '' AND `ScriptName` = '';

DELETE FROM `creature_questender` WHERE `quest` IN (17010);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(2916, 17010);

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (96005) AND `source_type` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `comment`) VALUES
(96005, 1, 0, 0, 64, 0, 100, 0, 1, 0, 0, 0, 0, 56, 157017, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 'Waterlogged Trunk - Recover a missing Carved Murloc Idol');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 96005 AND `SourceId` = 1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(22, 1, 96005, 1, 0, 6, 0, 469, 0, 0, 0, 'Historian Karnik accepts Alliance visitors'),
(22, 1, 96005, 1, 0, 8, 0, 17009, 0, 0, 0, 'Must have returned the map'),
(22, 1, 96005, 1, 0, 8, 0, 17010, 0, 0, 1, 'Cannot recover after delivering the idol'),
(22, 1, 96005, 1, 0, 2, 0, 157017, 1, 1, 1, 'No idol in bags or bank');
