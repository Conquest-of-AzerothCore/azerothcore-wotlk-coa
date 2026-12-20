-- Gan'arg Workers at the Swamp of Sorrows. Video Y58NG-yQBjs at 2:46:39 and 2:48:40.
-- Display 18288 has a built-in scale of 1.5. Keep its other uses and shared model info unchanged.
-- The worker at the obelisk watches the approach, empty-handed. Only the captive copy of Ja'kani turns.
START TRANSACTION;

SELECT (
    EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 255351 AND `name` = 'Gan''arg Worker' AND `lootid` = 255351)
    AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 255356 AND `name` = 'Gan''arg Worker' AND `lootid` = 0)
    AND EXISTS (SELECT 1 FROM `creature_template_model` WHERE `CreatureID` = 255351 AND `Idx` = 0 AND `CreatureDisplayID` = 18288 AND `DisplayScale` = 1)
    AND EXISTS (SELECT 1 FROM `creature_template_model` WHERE `CreatureID` = 255356 AND `Idx` = 0 AND `CreatureDisplayID` = 18288 AND `DisplayScale` = 1)
    AND NOT EXISTS (SELECT 1 FROM `creature_template_model` WHERE `CreatureID` IN (255351, 255356) AND `Idx` <> 0)
) INTO @ganarg_models;

SELECT (
    @ganarg_models = 1
    AND EXISTS (SELECT 1 FROM `creature` WHERE `guid` = 12822010 AND `id` = 255351 AND `map` = 0 AND `MovementType` = 0
        AND `position_x` BETWEEN -9721.183 AND -9721.177 AND `position_y` BETWEEN -3520.673 AND -3520.667
        AND `position_z` BETWEEN 123.6230 AND 123.6270 AND `orientation` BETWEEN 1.26992 AND 1.26996 AND `equipment_id` = 2)
    AND EXISTS (SELECT 1 FROM `creature_addon` WHERE `guid` = 12822010 AND `emote` = 233 AND `path_id` = 0)
    AND EXISTS (SELECT 1 FROM `creature` WHERE `guid` = 12822000 AND `id` = 255355 AND `map` = 0 AND `MovementType` = 0
        AND `position_x` BETWEEN -9724.603 AND -9724.597 AND `position_y` BETWEEN -3512.803 AND -3512.797
        AND `position_z` BETWEEN 124.693 AND 124.697 AND `orientation` BETWEEN 4.85098 AND 4.85102)
) INTO @ganarg_guard;

UPDATE `creature_template_model` SET `DisplayScale` = 0.5
WHERE @ganarg_models = 1 AND `CreatureID` IN (255351, 255356) AND `Idx` = 0 AND `CreatureDisplayID` = 18288;

UPDATE `creature` SET `position_x` = -9721.25, `position_y` = -3517.55, `position_z` = 124.0642, `orientation` = 3.78, `equipment_id` = 0
WHERE @ganarg_guard = 1 AND `guid` = 12822010 AND `id` = 255351 AND `map` = 0;

UPDATE `creature_addon` SET `emote` = 0 WHERE @ganarg_guard = 1 AND `guid` = 12822010;

UPDATE `creature` SET `orientation` = 3.88 WHERE @ganarg_guard = 1 AND `guid` = 12822000 AND `id` = 255355 AND `map` = 0;

COMMIT;
