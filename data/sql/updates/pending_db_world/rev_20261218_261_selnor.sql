-- Sentinel Hill library. The camera at 3OMpHQ0gXfc 7:36.5 and 7:44 shows Selnor
-- in the aisle between two green rugs. Retain her spawn, role and violet dress.
UPDATE `creature`
SET `position_x` = -10684.559, `position_y` = 958.452, `position_z` = 38.467, `orientation` = 1.335,
    `Comment` = 'Archivist Selnor (Sentinel Hill library, in the aisle between the two green rugs)'
WHERE `guid` = 9950106 AND `id` = 776790 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 10679.300) < 0.01 AND ABS(`position_y` - 957.900) < 0.01
  AND ABS(`position_z` - 38.470) < 0.01 AND ABS(`orientation` - 2.64) < 0.01;

-- Keep the skin, face, jewelry and every clothing display of 1840. Only the
-- long side part and dark hair are changed to match the recorded portrait.
UPDATE `creature_template_model`
SET `CreatureDisplayID` = 50
WHERE `CreatureID` = 776790 AND `Idx` = 0 AND `CreatureDisplayID` = 1840
  AND NOT EXISTS (SELECT 1 FROM `creature_display_preset` WHERE `entry` = 776790);

DELETE FROM `creature_display_preset`
WHERE `entry` = 776790 AND `display_id` = 50 AND `race` = 1 AND `gender` = 1
  AND `item_chest` = 148544 AND `item_waist` = 150123 AND `item_legs` = 5027 AND `item_feet` = 154250
  AND `hair` = 3 AND `haircolor` = 0
  AND EXISTS (SELECT 1 FROM `creature_template_model` WHERE `CreatureID` = 776790 AND `Idx` = 0 AND `CreatureDisplayID` = 50);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`)
SELECT 776790, 50, 1, 1, 1, 2, 3, 3, 0, 2, 0, 0, 0, 0, 148544, 150123, 5027, 154250, 0, 0, 0, 0
FROM `creature_template_model` AS `m`
LEFT JOIN `creature_display_preset` AS `p` ON `p`.`entry` = `m`.`CreatureID`
WHERE `m`.`CreatureID` = 776790 AND `m`.`Idx` = 0 AND `m`.`CreatureDisplayID` = 50 AND `p`.`entry` IS NULL;

-- Only the two installed reports' existing turn-ins change. Leave their
-- corpse markers in place. The new report markers are supplied separately.
UPDATE `quest_poi_points`
SET `X` = -10685, `Y` = 958
WHERE `QuestID` IN (999914, 999933) AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = -10679 AND `Y` = 958
  AND EXISTS (SELECT 1 FROM `quest_poi` AS `q` WHERE `q`.`QuestID` = `quest_poi_points`.`QuestID`
    AND `q`.`id` = `quest_poi_points`.`Idx1` AND `q`.`ObjectiveIndex` = -1 AND `q`.`MapID` = 0)
  AND EXISTS (SELECT 1 FROM `creature` WHERE `guid` = 9950106 AND `id` = 776790 AND `map` = 0
    AND ABS(`position_x` + 10684.559) < 0.01 AND ABS(`position_y` - 958.452) < 0.01 AND ABS(`position_z` - 38.467) < 0.01);

-- The shipped QuestSuperTrack rows 32841 and 32844 each reference their own
-- unshared final node. Update the existing 21335 override and supply 21338.
UPDATE `coa_client_super_track`
SET `PositionX` = -10684.559, `PositionY` = 958.452, `PositionZ` = 38.467
WHERE `ID` = 21335 AND `MapID` = 0 AND `Radius` = 5.5 AND `NextID` = 0 AND `Flags` = 0
  AND ABS(`PositionX` + 10679.300) < 0.01 AND ABS(`PositionY` - 957.900) < 0.01 AND ABS(`PositionZ` - 38.470) < 0.01
  AND EXISTS (SELECT 1 FROM `creature` WHERE `guid` = 9950106 AND `id` = 776790 AND `map` = 0
    AND ABS(`position_x` + 10684.559) < 0.01 AND ABS(`position_y` - 958.452) < 0.01 AND ABS(`position_z` - 38.467) < 0.01);

DELETE FROM `coa_client_super_track`
WHERE `ID` = 21338 AND `MapID` = 0 AND `Radius` = 5.5 AND `NextID` = 0 AND `Flags` = 0
  AND ABS(`PositionX` + 10684.559) < 0.01 AND ABS(`PositionY` - 958.452) < 0.01 AND ABS(`PositionZ` - 38.467) < 0.01
  AND EXISTS (SELECT 1 FROM `creature` WHERE `guid` = 9950106 AND `id` = 776790 AND `map` = 0
    AND ABS(`position_x` + 10684.559) < 0.01 AND ABS(`position_y` - 958.452) < 0.01 AND ABS(`position_z` - 38.467) < 0.01);
INSERT INTO `coa_client_super_track` (`ID`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Radius`, `NextID`, `Flags`)
SELECT 21338, 0, -10684.559, 958.452, 38.467, 5.5, 0, 0
FROM `creature` AS `c`
LEFT JOIN `coa_client_super_track` AS `t` ON `t`.`ID` = 21338
WHERE `c`.`guid` = 9950106 AND `c`.`id` = 776790 AND `c`.`map` = 0 AND `t`.`ID` IS NULL
  AND ABS(`c`.`position_x` + 10684.559) < 0.01 AND ABS(`c`.`position_y` - 958.452) < 0.01 AND ABS(`c`.`position_z` - 38.467) < 0.01;
