-- Uldaman: Archaedas enrages at 15% health, as testers saw on Ascension and Bronzebeard.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 2748 AND `source_type` = 0 AND `id` IN (29, 30);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2748, 0, 29, 30, 2, 0, 100, 0, 0, 15, 120000, 120000, 0, 0, 11, 8599, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Archaedas - Between 0-15% Health - Cast ''Enrage'''),
(2748, 0, 30, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Archaedas - Between 0-15% Health - Say Line 4');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 30 AND `SourceEntry` = 2748 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 30, 2748, 0, 0, 38, 1, 15, 4, 0, 0, 0, 0, '', 'Archaedas casts Enrage only at or below 15% health');

DELETE FROM `creature_text` WHERE `CreatureID` = 2748 AND `GroupID` = 4;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(2748, 4, 0, '%s becomes enraged!', 16, 0, 100, 0, 0, 0, 24144, 0, 'Archaedas - Enrage');
