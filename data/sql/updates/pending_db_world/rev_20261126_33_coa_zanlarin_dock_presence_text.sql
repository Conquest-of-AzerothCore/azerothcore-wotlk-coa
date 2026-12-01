-- Out of Mind, Out of Sight (255103): an invisible trigger on the Menethil dock where the phased Zanlarin Runestar
-- stands tells a player who has the quest but is not wearing the Mindshield Ring that something is watching them
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`)
VALUES
(255452, 0, 0, 0, 0, 0, 'Strange Presence', NULL, NULL, 0, 60, 60, 0, 114, 0, 1, 1.14286, 1, 1, 20, 0, 0, 2.4, 2000, 2000, 1, 1, 1, 33555200, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 6.32812, 1, 1, 1, 0, 0, 1, 0, 130, '', 0)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`), `unit_flags` = VALUES(`unit_flags`), `type` = VALUES(`type`), `AIName` = VALUES(`AIName`), `flags_extra` = VALUES(`flags_extra`), `ScriptName` = VALUES(`ScriptName`);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 255452;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(255452, 0, 11686, 1, 1, 0);
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 255452;
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(255452, 0, 0, 1, 0, 0, 0, NULL);

DELETE FROM `creature_text` WHERE `CreatureID` = 255452;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(255452, 0, 0, 'You feel uneasy... as if a strange presence is watching you...', 42, 0, 100, 0, 0, 0, 0, 0, 'Strange Presence - Menethil dock hint for 255103');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 255452 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(255452, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Strange Presence - On Reset - Set Passive'),
(255452, 0, 1, 0, 10, 0, 100, 0, 2, 20, 30000, 30000, 1, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Strange Presence - Player In Sight - Whisper the warning');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 255452 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 2, 255452, 0, 0, 9, 0, 255103, 0, 0, 0, 0, 0, '', 'Strange Presence warns only players on Out of Mind, Out of Sight'),
(22, 2, 255452, 0, 0, 1, 0, 355674, 0, 0, 1, 0, 0, '', 'Strange Presence warns only players without the Mindshield Ring');

DELETE FROM `creature_addon` WHERE `guid` = 12142448;
DELETE FROM `creature` WHERE `guid` = 12142448;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142448, 255452, 0, 11, 150, 1, 1, 0, -3723.04, -616.655, 5.472, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Strange Presence: Menethil dock hint for Zanlarin Runestar (255103)');
