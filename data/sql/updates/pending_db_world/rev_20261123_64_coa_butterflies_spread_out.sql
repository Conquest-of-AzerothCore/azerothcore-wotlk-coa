-- Butterflies (161847) freed for A Trail of Petals (1660017) each take their own spot behind the player, chosen by
-- how many newborns are saved (the baby credits before the butterfly appears), instead of all stacking on one point
DELETE FROM `smart_scripts` WHERE `entryorguid` = 161847 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`,
    `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`,
    `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`,
    `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`,
    `target_y`, `target_z`, `target_o`, `comment`) VALUES
(161847, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 29, 2, 135, 161848, 161847, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - On Just Summoned as newborn 1 - Follow the summoner 2 yd away, back-left; within 5.5 yd of Eldya credit Butterflies delivered and despawn'),
(161847, 0, 1, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 29, 3, 180, 161848, 161847, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - On Just Summoned as newborn 2 - Follow the summoner 3 yd away, directly behind; within 5.5 yd of Eldya credit Butterflies delivered and despawn'),
(161847, 0, 2, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 29, 2, 225, 161848, 161847, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - On Just Summoned as newborn 3 - Follow the summoner 2 yd away, back-right; within 5.5 yd of Eldya credit Butterflies delivered and despawn');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 161847 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 161847, 0, 0, 48, 0, 1660017, 0, 1, 0, 0, 0, '', 'Butterfly follow spot 1 needs Newborns saved at 1'),
(22, 2, 161847, 0, 0, 48, 0, 1660017, 0, 2, 0, 0, 0, '', 'Butterfly follow spot 2 needs Newborns saved at 2'),
(22, 3, 161847, 0, 0, 48, 0, 1660017, 0, 3, 0, 0, 0, '', 'Butterfly follow spot 3 needs Newborns saved at 3');
