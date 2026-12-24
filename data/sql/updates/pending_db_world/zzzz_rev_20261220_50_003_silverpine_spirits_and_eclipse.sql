-- Arkorius (254029), from World Edit: turned to face 2.8581 at his spot
UPDATE `creature` SET `orientation` = 2.8581 WHERE `guid` = 12105104 AND `id` = 254029;

-- Night of the Eclipse (254065): the Curse-Binding Rod (12105113) moved by the contributor from the mill's attic crate
-- (its recorded live spot) to a building in Ambermill (World Edit), lying on its side.
UPDATE `gameobject` SET `position_x` = 41.644, `position_y` = 794.531, `position_z` = 71.093, `orientation` = 1.4852,
    `rotation0` = -0.520936, `rotation1` = -0.478151, `rotation2` = -0.478149, `rotation3` = -0.520934 WHERE `guid` = 12105113 AND `id` = 254681;

-- The quest map marker for the rod follows it.
UPDATE `quest_poi_points` SET `X` = 42, `Y` = 795 WHERE `QuestID` = 254065 AND `Idx1` = 1 AND `Idx2` = 0;

-- The in-world diamond: the client's QuestSuperTrack row 32497 points the rod objective at SuperTrack node 8565, the
-- old attic spot, and node positions now ship only in the client's data. The core streams a replacement row only when
-- it carries race masks, so this all-race row keeps the crystal (8566), dreamcatcher (8567) and turn-in (8568) nodes
-- and leaves the rod objective without a node; the client then points at the rod's quest map marker instead.
DELETE FROM `coa_client_quest_super_track` WHERE `ID` = 32497;
INSERT INTO `coa_client_quest_super_track` (`ID`, `QuestID`, `ObjectiveIndex`, `NodeIndex`, `SuperTrackID`, `AllowableRaces`) VALUES
(32497, 254065, 1, 0, 8566, 4294967295),
(32497, 254065, 2, 0, 8567, 4294967295),
(32497, 254065, -1, 0, 8568, 4294967295);

-- Night of the Eclipse: the Collector's Chest (12105112) nudged and turned with World Edit
UPDATE `gameobject` SET `position_x` = -217.014, `position_y` = 813.564, `position_z` = 75.416, `orientation` = 4.3158,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.832549, `rotation3` = 0.553952 WHERE `guid` = 12105112 AND `id` = 254680;

-- Gilnean Villager (254967): display 254963 is a human character display whose CreatureDisplayInfoExtra row has no
-- baked texture; the client crashed in Extensions.dll (0x7130ECBA, null read) every time one appeared (the Night of
-- the Eclipse completions and cures). Stock Injured Peasant display 14534 (human male, baked texture in the client)
DELETE FROM `creature_template_model` WHERE `CreatureID` = 254967;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(254967, 0, 14534, 1, 1, 0);

-- Night of the Eclipse: the cured Gilnean Villagers lie unconscious, so they offer no gossip.
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~1 WHERE `entry` = 254967;

-- Night of the Eclipse. Route attackers to the device, follow the placer and cure the final wave.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 254965;
DELETE FROM `coa_client_quest_super_track` WHERE `ID` = 32498;
INSERT INTO `coa_client_quest_super_track` (`ID`, `QuestID`, `ObjectiveIndex`, `NodeIndex`, `SuperTrackID`, `AllowableRaces`) VALUES
(32498, 254066, 0, 0, 8569, 4294967295),
(32498, 254066, -1, 0, 8568, 4294967295);
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `faction`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags2`, `type`, `AIName`, `HealthModifier`, `flags_extra`) VALUES
(9925690, 'Moonrage Worgen', 14, 15, 24, 2000, 2000, 1, 2048, 7, 'SmartAI', 0.4, 64),
(9925691, 'Moonrage Worgen', 14, 15, 24, 2000, 2000, 1, 2048, 7, 'SmartAI', 0.4, 64),
(9925692, 'Moonrage Worgen', 14, 15, 24, 2000, 2000, 1, 2048, 7, 'SmartAI', 0.4, 64) ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`), `unit_class` = VALUES(`unit_class`), `unit_flags2` = VALUES(`unit_flags2`), `type` = VALUES(`type`), `AIName` = VALUES(`AIName`), `HealthModifier` = VALUES(`HealthModifier`), `flags_extra` = VALUES(`flags_extra`);
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `HealthModifier`, `flags_extra`) VALUES
(254968, 'Amarion', 'Gilnean Hunter', 16, 16, 35, 2000, 2000, 1, 770, 2048, 7, 3, 64) ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `subname` = VALUES(`subname`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `type` = VALUES(`type`), `HealthModifier` = VALUES(`HealthModifier`), `flags_extra` = VALUES(`flags_extra`);
UPDATE `creature_template` SET `unit_flags` = 770, `flags_extra` = 64 WHERE `entry` = 254967;
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (9925690, 9925691, 9925692, 254968);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9925690, 0, 11180, 1, 1, 0),
(9925691, 0, 11180, 1, 1, 0),
(9925692, 0, 11180, 1, 1, 0),
(254968, 0, 22012, 1, 1, 0);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 254968;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(254968, 1, 0, 0, 2507, 0);
INSERT INTO `creature_template` (
`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`,
`subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`,
`speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`,
`BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`,
`dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`,
`VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`,
`ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`,
`flags_extra`, `ScriptName`, `VerifiedBuild`)
VALUES
(9925693, 0, 0, 0, 0, 0, 'Night of the Eclipse Upstairs Marker', '', '', 0, 1, 1, 0, 35, 0, 1, 1.14286, 1, 1, 18, 0,
0, 1, 2000, 2000, 1, 1, 1, 33554432, 2048, 0, 0, 10, 1024, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 0.93, 1, 1, 1, 0, 0, 1,
0, 130, '', 12340)
ON DUPLICATE KEY UPDATE
`difficulty_entry_1` = VALUES(`difficulty_entry_1`), `difficulty_entry_2` = VALUES(`difficulty_entry_2`),
`difficulty_entry_3` = VALUES(`difficulty_entry_3`), `KillCredit1` = VALUES(`KillCredit1`),
`KillCredit2` = VALUES(`KillCredit2`), `name` = VALUES(`name`), `subname` = VALUES(`subname`),
`IconName` = VALUES(`IconName`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`),
`maxlevel` = VALUES(`maxlevel`), `exp` = VALUES(`exp`), `faction` = VALUES(`faction`),
`npcflag` = VALUES(`npcflag`), `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`),
`speed_swim` = VALUES(`speed_swim`), `speed_flight` = VALUES(`speed_flight`),
`detection_range` = VALUES(`detection_range`), `rank` = VALUES(`rank`), `dmgschool` = VALUES(`dmgschool`),
`DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`),
`RangeAttackTime` = VALUES(`RangeAttackTime`), `BaseVariance` = VALUES(`BaseVariance`),
`RangeVariance` = VALUES(`RangeVariance`), `unit_class` = VALUES(`unit_class`),
`unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`),
`dynamicflags` = VALUES(`dynamicflags`), `family` = VALUES(`family`), `type` = VALUES(`type`),
`type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `pickpocketloot` = VALUES(`pickpocketloot`),
`skinloot` = VALUES(`skinloot`), `PetSpellDataId` = VALUES(`PetSpellDataId`), `VehicleId` = VALUES(`VehicleId`),
`mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`), `AIName` = VALUES(`AIName`),
`MovementType` = VALUES(`MovementType`), `HoverHeight` = VALUES(`HoverHeight`),
`HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`),
`ArmorModifier` = VALUES(`ArmorModifier`), `ExperienceModifier` = VALUES(`ExperienceModifier`),
`RacialLeader` = VALUES(`RacialLeader`), `movementId` = VALUES(`movementId`),
`RegenHealth` = VALUES(`RegenHealth`), `CreatureImmunitiesId` = VALUES(`CreatureImmunitiesId`),
`flags_extra` = VALUES(`flags_extra`), `ScriptName` = VALUES(`ScriptName`),
`VerifiedBuild` = VALUES(`VerifiedBuild`);
DELETE FROM `creature` WHERE `guid` IN (12143960, 12143961);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`,
    `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`,
    `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`,
    `Comment`) VALUES
(12143960, 9925693, 0, 0, 0, 1, 1, 0, 207.0, 1627.0, 150.0, 0, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Eclipse upstairs marker'),
(12143961, 9925693, 0, 0, 0, 1, 1, 0, 216.0, 1625.5, 150.2, 0, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Eclipse upstairs marker');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22
    AND `SourceEntry` IN (254964, 254965, 9925690, 9925691, 9925692);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 21, 254965, 0, 0, 29, 2, 9925693, 8, 0, 0, 0, 0, '', 'Moonrage Worgen climb: victim upstairs'),
(22, 21, 254965, 0, 0, 29, 1, 9925693, 8, 0, 1, 0, 0, '', 'Moonrage Worgen climb: self not upstairs'),
(22, 28, 254965, 0, 0, 29, 2, 9925693, 8, 0, 1, 0, 0, '', 'Moonrage Worgen descent: victim not upstairs'),
(22, 28, 254965, 0, 0, 29, 1, 9925693, 8, 0, 0, 0, 0, '', 'Moonrage Worgen descent: self upstairs'),
(22, 21, 9925690, 0, 0, 29, 2, 9925693, 8, 0, 0, 0, 0, '', 'Moonrage Worgen climb: victim upstairs'),
(22, 21, 9925690, 0, 0, 29, 1, 9925693, 8, 0, 1, 0, 0, '', 'Moonrage Worgen climb: self not upstairs'),
(22, 28, 9925690, 0, 0, 29, 2, 9925693, 8, 0, 1, 0, 0, '', 'Moonrage Worgen descent: victim not upstairs'),
(22, 28, 9925690, 0, 0, 29, 1, 9925693, 8, 0, 0, 0, 0, '', 'Moonrage Worgen descent: self upstairs'),
(22, 21, 9925691, 0, 0, 29, 2, 9925693, 8, 0, 0, 0, 0, '', 'Moonrage Worgen climb: victim upstairs'),
(22, 21, 9925691, 0, 0, 29, 1, 9925693, 8, 0, 1, 0, 0, '', 'Moonrage Worgen climb: self not upstairs'),
(22, 28, 9925691, 0, 0, 29, 2, 9925693, 8, 0, 1, 0, 0, '', 'Moonrage Worgen descent: victim not upstairs'),
(22, 28, 9925691, 0, 0, 29, 1, 9925693, 8, 0, 0, 0, 0, '', 'Moonrage Worgen descent: self upstairs'),
(22, 21, 9925692, 0, 0, 29, 2, 9925693, 8, 0, 0, 0, 0, '', 'Moonrage Worgen climb: victim upstairs'),
(22, 21, 9925692, 0, 0, 29, 1, 9925693, 8, 0, 1, 0, 0, '', 'Moonrage Worgen climb: self not upstairs'),
(22, 28, 9925692, 0, 0, 29, 2, 9925693, 8, 0, 1, 0, 0, '', 'Moonrage Worgen descent: victim not upstairs'),
(22, 28, 9925692, 0, 0, 29, 1, 9925693, 8, 0, 0, 0, 0, '', 'Moonrage Worgen descent: self upstairs'),
(22, 21, 254964, 0, 0, 29, 2, 9925693, 8, 0, 0, 0, 0, '', 'Amarion climb: victim upstairs'),
(22, 21, 254964, 0, 0, 29, 1, 9925693, 8, 0, 1, 0, 0, '', 'Amarion climb: self not upstairs'),
(22, 28, 254964, 0, 0, 29, 2, 9925693, 8, 0, 1, 0, 0, '', 'Amarion descent: victim not upstairs'),
(22, 28, 254964, 0, 0, 29, 1, 9925693, 8, 0, 0, 0, 0, '', 'Amarion descent: self upstairs');
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9925693;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9925693, 0, 11686, 1, 1, 0);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (254962, 254964, 254965, 9925690, 9925691, 9925692);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(254962, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 25496200, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Just Summoned - Run Event'),
(254962, 0, 1, 2, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 254965, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - On Death - Despawn Moonrage Worgen'),
(254962, 0, 2, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 254964, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Linked - Despawn Amarion'),
(254962, 0, 3, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 21, 10, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Just Summoned - Store the Placer (Closest Player)'),
(254962, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 9925690, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Linked - Despawn Final-Wave Worgen'),
(254962, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 9925691, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Linked - Despawn Final-Wave Worgen'),
(254962, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 9925692, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Linked - Despawn Final-Wave Worgen'),
(254962, 0, 7, 0, 38, 1, 100, 1, 3, 1, 0, 0, 0, 0, 80, 25496201, 2, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - On Amarion Cured - Run Ending'),
(254962, 0, 8, 0, 59, 1, 100, 1, 1, 0, 0, 0, 0, 0, 80, 25496201, 2, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - On Fallback Timer - Run Ending'),
(254964, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 211, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Just Summoned - Keep Phase Through Evade'),
(254964, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Linked - Set Phase 1'),
(254964, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 42, 0, 25, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Linked - Cannot Drop Below 25%'),
(254964, 0, 3, 4, 60, 1, 100, 0, 500, 500, 2000, 2000, 0, 0, 28, 2191034, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Every 2 s - Clear Pack Hunter'),
(254964, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 86, 2191034, 2, 1, 0, 0, 0, 11, 254965, 30, 1, 0, 0, 0, 0, 0, 'Amarion - Linked - One Pack Hunter Stack per Worgen Standing in 30 yd'),
(254964, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 86, 2191034, 2, 1, 0, 0, 0, 11, 9925690, 30, 1, 0, 0, 0, 0, 0, 'Amarion - Linked - One Pack Hunter Stack per Worgen Standing in 30 yd'),
(254964, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 86, 2191034, 2, 1, 0, 0, 0, 11, 9925691, 30, 1, 0, 0, 0, 0, 0, 'Amarion - Linked - One Pack Hunter Stack per Worgen Standing in 30 yd'),
(254964, 0, 7, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 86, 2191034, 2, 1, 0, 0, 0, 11, 9925692, 30, 1, 0, 0, 0, 0, 0, 'Amarion - Linked - One Pack Hunter Stack per Worgen Standing in 30 yd'),
(254964, 0, 8, 11, 38, 1, 100, 0, 1, 1, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - On Data Set - Set Aggressive'),
(254964, 0, 9, 0, 2, 5, 100, 1, 0, 25, 0, 0, 0, 0, 80, 25496400, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Below 25% - Cure'),
(254964, 0, 10, 0, 38, 5, 100, 0, 2, 1, 0, 0, 0, 0, 80, 25496400, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - On Lilly\'s Device Fallback - Cure'),
(254964, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Linked - Attack the Device\'s Placer'),
(254964, 0, 20, 21, 60, 1, 100, 0, 1000, 1000, 1000, 1000, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Victim Upstairs, Self Not - Start Climb'),
(254964, 0, 21, 22, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Linked - Set Passive'),
(254964, 0, 22, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 69, 3, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 202.8, 1619.3, 140.51, 0, 'Amarion - Linked - Walk to the Stair Foot'),
(254964, 0, 23, 0, 34, 4, 100, 0, 8, 3, 0, 0, 0, 0, 69, 4, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 209, 1625.6, 149.27, 0, 'Amarion - At the Stair Foot - Climb to the Landing'),
(254964, 0, 24, 25, 34, 4, 100, 0, 8, 4, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - On the Landing - Set Phase 1'),
(254964, 0, 25, 26, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Linked - Set Aggressive'),
(254964, 0, 26, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Linked - Attack the Device\'s Placer'),
(254964, 0, 27, 28, 60, 1, 100, 0, 1000, 1000, 1000, 1000, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Victim Downstairs, Self Up - Start Descent'),
(254964, 0, 28, 29, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Linked - Set Passive'),
(254964, 0, 29, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 69, 5, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 202.8, 1619.3, 140.51, 0, 'Amarion - Linked - Walk down to the Stair Foot'),
(254964, 0, 30, 31, 34, 4, 100, 0, 8, 5, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - At the Stair Foot - Set Phase 1'),
(254964, 0, 31, 32, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Linked - Set Aggressive'),
(254964, 0, 32, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Linked - Attack the Device\'s Placer'),
(254965, 0, 0, 1, 38, 0, 100, 0, 1, 1, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - On Data Set - Set Aggressive'),
(254965, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Phase 1'),
(254965, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Attack the Device\'s Placer'),
(254965, 0, 20, 21, 60, 1, 100, 0, 1000, 1000, 1000, 1000, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Victim Upstairs, Self Not - Start Climb'),
(254965, 0, 21, 22, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Passive'),
(254965, 0, 22, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 69, 3, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 202.8, 1619.3, 140.51, 0, 'Moonrage Worgen - Linked - Walk to the Stair Foot'),
(254965, 0, 23, 0, 34, 4, 100, 0, 8, 3, 0, 0, 0, 0, 69, 4, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 209, 1625.6, 149.27, 0, 'Moonrage Worgen - At the Stair Foot - Climb to the Landing'),
(254965, 0, 24, 25, 34, 4, 100, 0, 8, 4, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - On the Landing - Set Phase 1'),
(254965, 0, 25, 26, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Aggressive'),
(254965, 0, 26, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Attack the Device\'s Placer'),
(254965, 0, 27, 28, 60, 1, 100, 0, 1000, 1000, 1000, 1000, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Victim Downstairs, Self Up - Start Descent'),
(254965, 0, 28, 29, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Passive'),
(254965, 0, 29, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 69, 5, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 202.8, 1619.3, 140.51, 0, 'Moonrage Worgen - Linked - Walk down to the Stair Foot'),
(254965, 0, 30, 31, 34, 4, 100, 0, 8, 5, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - At the Stair Foot - Set Phase 1'),
(254965, 0, 31, 32, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Aggressive'),
(254965, 0, 32, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Attack the Device\'s Placer'),
(9925690, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 211, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Just Summoned - Keep Phase Through Evade'),
(9925690, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Phase 1'),
(9925690, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 42, 0, 50, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Cannot Drop Below 50%'),
(9925690, 0, 3, 6, 38, 1, 100, 0, 1, 1, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - On Data Set - Set Aggressive'),
(9925690, 0, 4, 0, 2, 5, 100, 1, 0, 50, 0, 0, 0, 0, 80, 992569000, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Below 50% - Cure'),
(9925690, 0, 5, 0, 38, 5, 100, 0, 2, 1, 0, 0, 0, 0, 80, 992569000, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - On Lilly\'s Device Fallback - Cure'),
(9925690, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Attack the Device\'s Placer'),
(9925690, 0, 20, 21, 60, 1, 100, 0, 1000, 1000, 1000, 1000, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Victim Upstairs, Self Not - Start Climb'),
(9925690, 0, 21, 22, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Passive'),
(9925690, 0, 22, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 69, 3, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 202.8, 1619.3, 140.51, 0, 'Moonrage Worgen - Linked - Walk to the Stair Foot'),
(9925690, 0, 23, 0, 34, 4, 100, 0, 8, 3, 0, 0, 0, 0, 69, 4, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 209, 1625.6, 149.27, 0, 'Moonrage Worgen - At the Stair Foot - Climb to the Landing'),
(9925690, 0, 24, 25, 34, 4, 100, 0, 8, 4, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - On the Landing - Set Phase 1'),
(9925690, 0, 25, 26, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Aggressive'),
(9925690, 0, 26, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Attack the Device\'s Placer'),
(9925690, 0, 27, 28, 60, 1, 100, 0, 1000, 1000, 1000, 1000, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Victim Downstairs, Self Up - Start Descent'),
(9925690, 0, 28, 29, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Passive'),
(9925690, 0, 29, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 69, 5, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 202.8, 1619.3, 140.51, 0, 'Moonrage Worgen - Linked - Walk down to the Stair Foot'),
(9925690, 0, 30, 31, 34, 4, 100, 0, 8, 5, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - At the Stair Foot - Set Phase 1'),
(9925690, 0, 31, 32, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Aggressive'),
(9925690, 0, 32, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Attack the Device\'s Placer'),
(9925691, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 211, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Just Summoned - Keep Phase Through Evade'),
(9925691, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Phase 1'),
(9925691, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 42, 0, 50, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Cannot Drop Below 50%'),
(9925691, 0, 3, 6, 38, 1, 100, 0, 1, 1, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - On Data Set - Set Aggressive'),
(9925691, 0, 4, 0, 2, 5, 100, 1, 0, 50, 0, 0, 0, 0, 80, 992569100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Below 50% - Cure'),
(9925691, 0, 5, 0, 38, 5, 100, 0, 2, 1, 0, 0, 0, 0, 80, 992569100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - On Lilly\'s Device Fallback - Cure'),
(9925691, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Attack the Device\'s Placer'),
(9925691, 0, 20, 21, 60, 1, 100, 0, 1000, 1000, 1000, 1000, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Victim Upstairs, Self Not - Start Climb'),
(9925691, 0, 21, 22, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Passive'),
(9925691, 0, 22, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 69, 3, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 202.8, 1619.3, 140.51, 0, 'Moonrage Worgen - Linked - Walk to the Stair Foot'),
(9925691, 0, 23, 0, 34, 4, 100, 0, 8, 3, 0, 0, 0, 0, 69, 4, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 209, 1625.6, 149.27, 0, 'Moonrage Worgen - At the Stair Foot - Climb to the Landing'),
(9925691, 0, 24, 25, 34, 4, 100, 0, 8, 4, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - On the Landing - Set Phase 1'),
(9925691, 0, 25, 26, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Aggressive'),
(9925691, 0, 26, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Attack the Device\'s Placer'),
(9925691, 0, 27, 28, 60, 1, 100, 0, 1000, 1000, 1000, 1000, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Victim Downstairs, Self Up - Start Descent'),
(9925691, 0, 28, 29, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Passive'),
(9925691, 0, 29, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 69, 5, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 202.8, 1619.3, 140.51, 0, 'Moonrage Worgen - Linked - Walk down to the Stair Foot'),
(9925691, 0, 30, 31, 34, 4, 100, 0, 8, 5, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - At the Stair Foot - Set Phase 1'),
(9925691, 0, 31, 32, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Aggressive'),
(9925691, 0, 32, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Attack the Device\'s Placer'),
(9925692, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 211, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Just Summoned - Keep Phase Through Evade'),
(9925692, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Phase 1'),
(9925692, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 42, 0, 50, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Cannot Drop Below 50%'),
(9925692, 0, 3, 6, 38, 1, 100, 0, 1, 1, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - On Data Set - Set Aggressive'),
(9925692, 0, 4, 0, 2, 5, 100, 1, 0, 50, 0, 0, 0, 0, 80, 992569200, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Below 50% - Cure'),
(9925692, 0, 5, 0, 38, 5, 100, 0, 2, 1, 0, 0, 0, 0, 80, 992569200, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - On Lilly\'s Device Fallback - Cure'),
(9925692, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Attack the Device\'s Placer'),
(9925692, 0, 20, 21, 60, 1, 100, 0, 1000, 1000, 1000, 1000, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Victim Upstairs, Self Not - Start Climb'),
(9925692, 0, 21, 22, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Passive'),
(9925692, 0, 22, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 69, 3, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 202.8, 1619.3, 140.51, 0, 'Moonrage Worgen - Linked - Walk to the Stair Foot'),
(9925692, 0, 23, 0, 34, 4, 100, 0, 8, 3, 0, 0, 0, 0, 69, 4, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 209, 1625.6, 149.27, 0, 'Moonrage Worgen - At the Stair Foot - Climb to the Landing'),
(9925692, 0, 24, 25, 34, 4, 100, 0, 8, 4, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - On the Landing - Set Phase 1'),
(9925692, 0, 25, 26, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Aggressive'),
(9925692, 0, 26, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Attack the Device\'s Placer'),
(9925692, 0, 27, 28, 60, 1, 100, 0, 1000, 1000, 1000, 1000, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Victim Downstairs, Self Up - Start Descent'),
(9925692, 0, 28, 29, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Passive'),
(9925692, 0, 29, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 69, 5, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 202.8, 1619.3, 140.51, 0, 'Moonrage Worgen - Linked - Walk down to the Stair Foot'),
(9925692, 0, 30, 31, 34, 4, 100, 0, 8, 5, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - At the Stair Foot - Set Phase 1'),
(9925692, 0, 31, 32, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Set Aggressive'),
(9925692, 0, 32, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Linked - Attack the Device\'s Placer');
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` IN (25496200, 25496201, 25496400, 992569000, 992569100, 992569200);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(25496200, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Set Passive'),
(25496200, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Set Phase 1'),
(25496200, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 211, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Keep Phase Through Evade'),
(25496200, 9, 3, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 0, 12, 254965, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 187.7, 1614.3, 138.75, 0, 'Lilly\'s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254965, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 189.2, 1612, 138.6, 0, 'Lilly\'s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254965, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 186, 1616.8, 139.6, 0, 'Lilly\'s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 204, 254965, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Send Placer To New Attackers'),
(25496200, 9, 7, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 204, 254965, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Order Attack On Placer'),
(25496200, 9, 8, 0, 0, 0, 100, 0, 30000, 30000, 0, 0, 0, 0, 12, 254965, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 195.8, 1606.2, 137.55, 0, 'Lilly\'s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 9, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254965, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 197.9, 1604.5, 137.4, 0, 'Lilly\'s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 10, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254965, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 193.6, 1607.4, 138.1, 0, 'Lilly\'s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 11, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 204, 254965, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Send Placer To New Attackers'),
(25496200, 9, 12, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 204, 254965, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Order Attack On Placer'),
(25496200, 9, 13, 0, 0, 0, 100, 0, 30000, 30000, 0, 0, 0, 0, 12, 9925690, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 188.5, 1630, 139.01, 0, 'Lilly\'s Device - Actionlist - Summon Final-Wave Moonrage Worgen'),
(25496200, 9, 14, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 9925691, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 190, 1632.4, 138.9, 0, 'Lilly\'s Device - Actionlist - Summon Final-Wave Moonrage Worgen'),
(25496200, 9, 15, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 9925692, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 189.2, 1612, 138.6, 0, 'Lilly\'s Device - Actionlist - Summon Final-Wave Moonrage Worgen'),
(25496200, 9, 16, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254964, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 190.5, 1624.5, 138.11, 0, 'Lilly\'s Device - Actionlist - Summon Amarion'),
(25496200, 9, 17, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 204, 9925690, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Send Placer To New Attackers'),
(25496200, 9, 18, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 204, 9925690, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Order Attack On Placer'),
(25496200, 9, 19, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 204, 9925691, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Send Placer To New Attackers'),
(25496200, 9, 20, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 204, 9925691, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Order Attack On Placer'),
(25496200, 9, 21, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 204, 9925692, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Send Placer To New Attackers'),
(25496200, 9, 22, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 204, 9925692, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Order Attack On Placer'),
(25496200, 9, 23, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 204, 254964, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Send Placer To New Attackers'),
(25496200, 9, 24, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 204, 254964, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Order Attack On Placer'),
(25496200, 9, 25, 0, 0, 0, 100, 0, 30000, 30000, 0, 0, 0, 0, 45, 2, 1, 0, 0, 0, 0, 204, 254964, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Cure Amarion If Still Standing'),
(25496200, 9, 26, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 0, 0, 67, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Actionlist - Start Ending If Amarion Did Not Answer'),
(25496201, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Ending - Set Phase 2'),
(25496201, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 254961, 0, 0, 0, 0, 0, 18, 40, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Ending - Quest Credit to Players in 40 yd'),
(25496201, 9, 2, 0, 0, 0, 100, 0, 2500, 2500, 0, 0, 0, 0, 45, 2, 1, 0, 0, 0, 0, 204, 9925690, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Ending - Cure Final-Wave Worgen Still Standing'),
(25496201, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 2, 1, 0, 0, 0, 0, 204, 9925691, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Ending - Cure Final-Wave Worgen Still Standing'),
(25496201, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 2, 1, 0, 0, 0, 0, 204, 9925692, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Ending - Cure Final-Wave Worgen Still Standing'),
(25496201, 9, 5, 0, 0, 0, 100, 0, 2500, 2500, 0, 0, 0, 0, 51, 0, 0, 0, 0, 0, 0, 204, 254965, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Ending - Kill Remaining Moonrage Worgen'),
(25496201, 9, 6, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lilly\'s Device - Ending - Despawn'),
(25496400, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Cure - Set Phase 2'),
(25496400, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 117, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Cure - Disable Evade'),
(25496400, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Cure - Remove All Auras'),
(25496400, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 86, 35371, 2, 23, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Cure - Lilly\'s Device Casts White Beam'),
(25496400, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 103, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Cure - Root'),
(25496400, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 18, 770, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Cure - Set Not Attackable, Immune To PC and NPC'),
(25496400, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 27, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Cure - Stop Combat'),
(25496400, 9, 7, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 90, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Cure - Fall Unconscious Under the Beam'),
(25496400, 9, 8, 0, 0, 0, 100, 0, 1500, 1500, 0, 0, 0, 0, 36, 254968, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Cure - Turn Human'),
(25496400, 9, 9, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Cure - Set Passive'),
(25496400, 9, 10, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 90, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Cure - Lie Unconscious'),
(25496400, 9, 11, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 3, 1, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Cure - Tell Lilly\'s Device'),
(25496400, 9, 12, 0, 0, 0, 100, 0, 1500, 1500, 0, 0, 0, 0, 92, 0, 35371, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Cure - Lilly\'s Device Stops Beam'),
(25496400, 9, 13, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 90000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Cure - Despawn in 90 s'),
(992569000, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Set Phase 2'),
(992569000, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 117, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Disable Evade'),
(992569000, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Remove All Auras'),
(992569000, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 86, 35371, 2, 23, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Lilly\'s Device Casts White Beam'),
(992569000, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 103, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Cure - Root'),
(992569000, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 18, 770, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Set Not Attackable, Immune To PC and NPC'),
(992569000, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 27, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Stop Combat'),
(992569000, 9, 7, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 90, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Cure - Fall Unconscious Under the Beam'),
(992569000, 9, 8, 0, 0, 0, 100, 0, 1500, 1500, 0, 0, 0, 0, 36, 254967, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Turn Human'),
(992569000, 9, 9, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Set Passive'),
(992569000, 9, 10, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 90, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Lie Unconscious'),
(992569000, 9, 11, 0, 0, 0, 100, 0, 1500, 1500, 0, 0, 0, 0, 92, 0, 35371, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Lilly\'s Device Stops Beam'),
(992569000, 9, 12, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 90000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Despawn in 90 s'),
(992569100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Set Phase 2'),
(992569100, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 117, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Disable Evade'),
(992569100, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Remove All Auras'),
(992569100, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 86, 35371, 2, 23, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Lilly\'s Device Casts White Beam'),
(992569100, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 103, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Cure - Root'),
(992569100, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 18, 770, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Set Not Attackable, Immune To PC and NPC'),
(992569100, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 27, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Stop Combat'),
(992569100, 9, 7, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 90, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Cure - Fall Unconscious Under the Beam'),
(992569100, 9, 8, 0, 0, 0, 100, 0, 1500, 1500, 0, 0, 0, 0, 36, 254967, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Turn Human'),
(992569100, 9, 9, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 3, 0, 10930, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Own Look'),
(992569100, 9, 10, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Set Passive'),
(992569100, 9, 11, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 90, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Lie Unconscious'),
(992569100, 9, 12, 0, 0, 0, 100, 0, 1500, 1500, 0, 0, 0, 0, 92, 0, 35371, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Lilly\'s Device Stops Beam'),
(992569100, 9, 13, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 90000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Despawn in 90 s'),
(992569200, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Set Phase 2'),
(992569200, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 117, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Disable Evade'),
(992569200, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Remove All Auras'),
(992569200, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 86, 35371, 2, 23, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Lilly\'s Device Casts White Beam'),
(992569200, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 103, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Cure - Root'),
(992569200, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 18, 770, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Set Not Attackable, Immune To PC and NPC'),
(992569200, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 27, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Stop Combat'),
(992569200, 9, 7, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 90, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Cure - Fall Unconscious Under the Beam'),
(992569200, 9, 8, 0, 0, 0, 100, 0, 1500, 1500, 0, 0, 0, 0, 36, 254967, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Turn Human'),
(992569200, 9, 9, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 3, 0, 14535, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Own Look'),
(992569200, 9, 10, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Set Passive'),
(992569200, 9, 11, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 90, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Lie Unconscious'),
(992569200, 9, 12, 0, 0, 0, 100, 0, 1500, 1500, 0, 0, 0, 0, 92, 0, 35371, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Lilly\'s Device Stops Beam'),
(992569200, 9, 13, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 90000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonrage Worgen - Cure - Despawn in 90 s');

-- Sepulcher crypt: "Cuddles" (361226) greets a player who talks to him (contributor's line).
DELETE FROM `npc_text` WHERE `ID` = 361226;
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`) VALUES
(361226, 'Fresh meat?', 'Fresh meat?', 0, 0, 1);

DELETE FROM `gossip_menu` WHERE `MenuID` = 361226;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(361226, 361226);

UPDATE `creature_template` SET `gossip_menu_id` = 361226, `npcflag` = `npcflag` | 1 WHERE `entry` = 361226;

-- The Denholms' Rest (255148). Alkuin has a blue cast in hqHRzjdCkS8 at 16:00.
-- Use Father Dayton's ghost effect for both living spirits. Retain the shared reset.
START TRANSACTION;

DELETE FROM `creature_template_addon`
WHERE `entry` IN (255540, 255541) AND `auras` = '22650' AND `bytes2` = 1
  AND `path_id` = 0 AND `mount` = 0 AND `bytes1` = 0 AND `emote` = 0 AND `visibilityDistanceType` = 0;

INSERT INTO `creature_template_addon` (`entry`, `bytes2`, `auras`)
SELECT `ct`.`entry`, 1, '22650'
FROM `creature_template` AS `ct`
LEFT JOIN `creature_template_addon` AS `a` ON `a`.`entry` = `ct`.`entry`
WHERE `ct`.`entry` IN (255540, 255541) AND `a`.`entry` IS NULL;

-- Look across the open floor of the farmhouse toward (1057.25, 1598.60).
UPDATE `creature` SET `orientation` = 4.4912
WHERE `guid` = 12105101 AND `id` = 255540 AND `map` = 0 AND `orientation` BETWEEN 3.0999 AND 3.1001;

COMMIT;
