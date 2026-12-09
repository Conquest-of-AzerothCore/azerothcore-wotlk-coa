-- Thaurgrim's Wound (175190, issue #15346): no source gave the four "Clues of the plot gathered" credits
-- (165516), so the quest could not be completed. Four inspectable clues now give one credit each, once per
-- character (go_coa_thaurgrims_wound_clue), while the quest is in progress, and the quest gets objective POIs.
-- ESTIMATED: the clue names, models, positions and POIs are our own choice; no client, WDB, archive or
-- addon source records them. The original disguise and Nagrim scene are not reproduced.
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(2302012, 10, 300450, 'Guild Orders', 'Inspect', '', '', 1, 0, 175190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartGameObjectAI', 'go_coa_thaurgrims_wound_clue', 0),
(2302013, 10, 300522, 'Shadowburn Ledger', 'Inspect', '', '', 1, 0, 175190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartGameObjectAI', 'go_coa_thaurgrims_wound_clue', 0),
(2302014, 10, 300541, 'Dun Kazad Shipment', 'Inspect', '', '', 1, 0, 175190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartGameObjectAI', 'go_coa_thaurgrims_wound_clue', 0),
(2302015, 10, 300525, 'Thane\'s Seal', 'Inspect', '', '', 1, 0, 175190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartGameObjectAI', 'go_coa_thaurgrims_wound_clue', 0) ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `IconName` = VALUES(`IconName`), `size` = VALUES(`size`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`), `AIName` = VALUES(`AIName`), `ScriptName` = VALUES(`ScriptName`);

DELETE FROM `gameobject` WHERE `guid` BETWEEN 9998508 AND 9998511;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(9998508, 2302012, 0, 0, 0, 1, 1, -6708.0, -645.0, 424.6, 0, 0, 0, 0, 1, 30, 100, 1, '', 0, 'Guild Orders, Thaurgrim\'s Wound clue by the recruit camp (estimated)'),
(9998509, 2302013, 0, 0, 0, 1, 1, -7030.0, -675.5, 472.7, 0, 0, 0, 0, 1, 30, 100, 1, '', 0, 'Shadowburn Ledger, Thaurgrim\'s Wound clue by the slave dig (estimated)'),
(9998510, 2302014, 0, 0, 0, 1, 1, -6797.0, -740.0, 323.6, 0, 0, 0, 0, 1, 30, 100, 1, '', 0, 'Dun Kazad Shipment, Thaurgrim\'s Wound clue by the warlock coven (estimated)'),
(9998511, 2302015, 0, 0, 0, 1, 1, -6886.0, -655.0, 433.1, 0, 0, 0, 0, 1, 30, 100, 1, '', 0, 'Thane\'s Seal, Thaurgrim\'s Wound clue by Nagrim (estimated)');

DELETE FROM `smart_scripts` WHERE `entryorguid` BETWEEN 2302012 AND 2302015 AND `source_type` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2302012, 1, 0, 0, 64, 0, 100, 0, 1, 0, 0, 0, 0, 0, 33, 165516, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Guild Orders - On Use - Quest Credit Clues of the plot gathered'),
(2302013, 1, 0, 0, 64, 0, 100, 0, 1, 0, 0, 0, 0, 0, 33, 165516, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Shadowburn Ledger - On Use - Quest Credit Clues of the plot gathered'),
(2302014, 1, 0, 0, 64, 0, 100, 0, 1, 0, 0, 0, 0, 0, 33, 165516, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Dun Kazad Shipment - On Use - Quest Credit Clues of the plot gathered'),
(2302015, 1, 0, 0, 64, 0, 100, 0, 1, 0, 0, 0, 0, 0, 33, 165516, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Thane\'s Seal - On Use - Quest Credit Clues of the plot gathered');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` BETWEEN 2302012 AND 2302015 AND `SourceId` = 1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 2302012, 1, 0, 9, 0, 175190, 0, 0, 0, 0, 0, '', 'Guild Orders - only while Thaurgrim\'s Wound is in progress'),
(22, 1, 2302013, 1, 0, 9, 0, 175190, 0, 0, 0, 0, 0, '', 'Shadowburn Ledger - only while Thaurgrim\'s Wound is in progress'),
(22, 1, 2302014, 1, 0, 9, 0, 175190, 0, 0, 0, 0, 0, '', 'Dun Kazad Shipment - only while Thaurgrim\'s Wound is in progress'),
(22, 1, 2302015, 1, 0, 9, 0, 175190, 0, 0, 0, 0, 0, '', 'Thane\'s Seal - only while Thaurgrim\'s Wound is in progress');

DELETE FROM `quest_poi` WHERE `QuestID` = 175190;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`) VALUES
(175190, 0, 0, 0, 2062, 0, 0, 1),
(175190, 1, 0, 0, 2062, 0, 0, 1),
(175190, 2, 0, 0, 2062, 0, 0, 1),
(175190, 3, 0, 0, 2062, 0, 0, 1),
(175190, 4, -1, 0, 2062, 0, 0, 1);
DELETE FROM `quest_poi_points` WHERE `QuestID` = 175190;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`) VALUES
(175190, 0, 0, -6718, -645),
(175190, 0, 1, -6715, -652),
(175190, 0, 2, -6708, -655),
(175190, 0, 3, -6701, -652),
(175190, 0, 4, -6698, -645),
(175190, 0, 5, -6701, -638),
(175190, 0, 6, -6708, -635),
(175190, 0, 7, -6715, -638),
(175190, 1, 0, -7040, -676),
(175190, 1, 1, -7037, -683),
(175190, 1, 2, -7030, -686),
(175190, 1, 3, -7023, -683),
(175190, 1, 4, -7020, -676),
(175190, 1, 5, -7023, -669),
(175190, 1, 6, -7030, -666),
(175190, 1, 7, -7037, -669),
(175190, 2, 0, -6807, -740),
(175190, 2, 1, -6804, -747),
(175190, 2, 2, -6797, -750),
(175190, 2, 3, -6790, -747),
(175190, 2, 4, -6787, -740),
(175190, 2, 5, -6790, -733),
(175190, 2, 6, -6797, -730),
(175190, 2, 7, -6804, -733),
(175190, 3, 0, -6896, -655),
(175190, 3, 1, -6893, -662),
(175190, 3, 2, -6886, -665),
(175190, 3, 3, -6879, -662),
(175190, 3, 4, -6876, -655),
(175190, 3, 5, -6879, -648),
(175190, 3, 6, -6886, -645),
(175190, 3, 7, -6893, -648),
(175190, 4, 0, -6884, -536);
