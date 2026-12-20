-- Meat for the Hold (254085). Keep the ordinary cooking item, both existing Courser Eyes and world loot.
-- The original local rates are 34.9757% / 35.5681%. A 60% quest roll on misses gives 73.99028% / 74.22724%.
-- These rolls share one exclusive group. The reference is the only zero-chance entry in that group.
START TRANSACTION;

SELECT (
    EXISTS (SELECT 1 FROM `quest_template` WHERE `ID` = 254085 AND `RequiredItemId1` = 5471 AND `RequiredItemCount1` = 6)
    AND EXISTS (SELECT 1 FROM `creature_questitem` WHERE `CreatureEntry` = 4018 AND `Idx` = 0 AND `ItemId` = 5585)
    AND EXISTS (SELECT 1 FROM `creature_questitem` WHERE `CreatureEntry` = 4019 AND `Idx` = 0 AND `ItemId` = 5585)
    AND EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry` = 4018 AND `Item` = 5471 AND `Chance` BETWEEN 34.9756 AND 34.9758
        AND `Reference` = 0 AND `QuestRequired` = 0 AND `LootMode` = 1 AND `GroupId` = 0 AND `MinCount` = 1 AND `MaxCount` = 1)
    AND EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry` = 4019 AND `Item` = 5471 AND `Chance` BETWEEN 35.5680 AND 35.5682
        AND `Reference` = 0 AND `QuestRequired` = 0 AND `LootMode` = 1 AND `GroupId` = 0 AND `MinCount` = 1 AND `MaxCount` = 1)
    AND NOT EXISTS (SELECT 1 FROM `creature_questitem` WHERE `CreatureEntry` IN (4018, 4019) AND (`Idx` = 1 OR `ItemId` = 5471))
    AND NOT EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry` IN (4018, 4019) AND (`GroupId` = 1 OR `Item` = 3))
    AND NOT EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Reference` = 254085)
    AND NOT EXISTS (SELECT 1 FROM `reference_loot_template` WHERE `Entry` = 254085 OR `Reference` = 254085)
    AND NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId` = 10 AND `SourceGroup` = 254085)
) INTO @hh_meat;

-- Send the second quest-item slot in the creature query response.
INSERT IGNORE INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`, `VerifiedBuild`)
SELECT `CreatureEntry`, 1, 5471, 0
FROM `creature_questitem`
WHERE @hh_meat = 1 AND `CreatureEntry` IN (4018, 4019) AND `Idx` = 0 AND `ItemId` = 5585;

-- Gate the fallback itself. The ordinary meat roll remains unconditional.
INSERT IGNORE INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 254085, 5471, 0, 60, 1, 1, 0, 1, 1, 'Meat for the Hold - Stag Meat on a missed normal roll'
WHERE @hh_meat = 1;

INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
SELECT 10, 254085, 5471, 0, 0, 9, 0, 254085, 0, 0, 0, 0, 0, '', 'Stag Meat fallback requires Meat for the Hold in progress'
WHERE @hh_meat = 1;

UPDATE `creature_loot_template`
SET `GroupId` = 1
WHERE @hh_meat = 1 AND `Entry` IN (4018, 4019) AND `Item` = 5471 AND `Reference` = 0 AND `GroupId` = 0;

-- Reference keys 1 and 2 already select the regional world loot in group 5.
INSERT IGNORE INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT `Entry`, 3, 254085, 0, 0, 1, 1, 1, 1, 'Meat for the Hold - offer quest roll only after normal meat misses'
FROM `creature_loot_template`
WHERE @hh_meat = 1 AND `Entry` IN (4018, 4019) AND `Item` = 5471 AND `Reference` = 0 AND `GroupId` = 1;

COMMIT;
