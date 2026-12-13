-- Fort Airheart restore (#13868): the three Fort Airheart quests from Ascension's Barrens, their givers and the fort's
-- garrison, which this server lacked.
-- Quests 255022-255024: AscensionDB WDB questcache captures (conquest-of-azeroth, September 2026): titles, texts,
-- levels, flags, objectives and rewards. RewardMoneyDifficulty takes the captured RewMoneyMaxLevel, as the
-- Hillsbrad quests 255020/255021 do.
-- NPCs 255230-255233, 255283, 255296 and 255297: AscensionDB WDB creaturecache captures (conquest-of-azeroth,
-- September 2026): names, subname, ranks, health and mana modifiers, movement ids and the Soldier, Mender and
-- Viktorin displays.
-- Everything the captures do not carry comes from Project Descension's stand-ins, descension-server commit 15ad9dc2,
-- db/history/batches/container-batch-34/sql/fort-airheart/01-14 (descension-bugs #59), taken with the user's
-- approval: levels, factions, NPC flags, loot and gold, unit classes, equipment, the combat SmartAI, Dieter's
-- vendor list, the escort path and texts, the quest turn-in texts, the 17 spawn positions and respawn times, and the
-- stand-in displays 4833, 4839, 19184 and 19183 for the four captured displays the client lacks. Dieter's level 22
-- is his db.exil.es page (npc/255232, 'Level 22 Elite', AscensionDB Exiles DB export 2026-09-13).
-- Viktorin Newbery takes 'Traitor Amongst Traitors' back himself: he waits 60 s at the end of his path instead of
-- Descension's separate ender 255553, so his end line drops 'Find me just down the road.'

INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`,
  `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`,
  `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`,
  `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`,
  `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`,
  `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`,
  `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`,
  `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(255230, 0, 0, 0, 0, 0, 'Theramore Soldier', NULL, NULL, 0, 20, 21, 0, 1077, 0, 1, 1.14286, 1, 1, 18, 1, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 3385, 3385, 0, 0, 0, 50, 180, 'SmartAI', 0, 1, 5, 1, 1, 1, 0, 999, 1, 0, 0, '', 0),
(255231, 0, 0, 0, 0, 0, 'Theramore Mender', NULL, NULL, 0, 20, 21, 0, 1077, 0, 1, 1.14286, 1, 1, 18, 1, 0, 1, 2000, 2000, 1, 1, 2, 0, 2048, 0, 0, 7, 0, 3386, 3386, 0, 0, 0, 50, 180, 'SmartAI', 0, 1, 5, 1.2, 1, 1, 0, 999, 1, 0, 0, '', 0),
(255232, 0, 0, 0, 0, 0, 'Dieter Holdston', 'Theramore Smith', NULL, 0, 22, 22, 0, 1077, 4224, 1, 1.14286, 1, 1, 18, 2, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 10, 1, 1, 1, 0, 999, 1, 0, 0, '', 0),
(255233, 0, 0, 0, 0, 0, 'Captain Farran', NULL, NULL, 0, 23, 23, 0, 1077, 0, 1, 1.14286, 1, 1, 18, 3, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 3385, 0, 0, 0, 0, 400, 1200, 'SmartAI', 0, 1, 16, 1, 1, 1, 0, 999, 1, 0, 0, '', 0),
(255283, 0, 0, 0, 0, 0, 'Viktorin Newbery', NULL, NULL, 0, 21, 21, 0, 35, 2, 1, 1.14286, 1, 1, 18, 1, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 5, 1, 1, 1, 0, 999, 1, 0, 0, '', 0),
(255296, 0, 0, 0, 0, 0, 'Soslenu Irontusks', NULL, NULL, 0, 23, 23, 0, 104, 2, 1, 1.14286, 1, 1, 18, 0, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.1844, 1, 1, 1, 0, 999, 1, 0, 0, '', 0),
(255297, 0, 0, 0, 0, 0, 'Hausisse Irontusks', NULL, NULL, 0, 23, 23, 0, 104, 2, 1, 1.14286, 1, 1, 18, 0, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.1844, 1, 1, 1, 0, 999, 1, 0, 0, '', 0)
ON DUPLICATE KEY UPDATE `difficulty_entry_1` = VALUES(`difficulty_entry_1`), `difficulty_entry_2` =
  VALUES(`difficulty_entry_2`), `difficulty_entry_3` = VALUES(`difficulty_entry_3`), `KillCredit1` =
  VALUES(`KillCredit1`), `KillCredit2` = VALUES(`KillCredit2`), `name` = VALUES(`name`), `subname` =
  VALUES(`subname`), `IconName` = VALUES(`IconName`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` =
  VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `exp` = VALUES(`exp`), `faction` = VALUES(`faction`), `npcflag`
  = VALUES(`npcflag`), `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`), `speed_swim` =
  VALUES(`speed_swim`), `speed_flight` = VALUES(`speed_flight`), `detection_range` = VALUES(`detection_range`), `rank`
  = VALUES(`rank`), `dmgschool` = VALUES(`dmgschool`), `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` =
  VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`), `BaseVariance` = VALUES(`BaseVariance`),
  `RangeVariance` = VALUES(`RangeVariance`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`),
  `unit_flags2` = VALUES(`unit_flags2`), `dynamicflags` = VALUES(`dynamicflags`), `family` = VALUES(`family`), `type`
  = VALUES(`type`), `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `pickpocketloot` =
  VALUES(`pickpocketloot`), `skinloot` = VALUES(`skinloot`), `PetSpellDataId` = VALUES(`PetSpellDataId`), `VehicleId`
  = VALUES(`VehicleId`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`), `AIName` = VALUES(`AIName`),
  `MovementType` = VALUES(`MovementType`), `HoverHeight` = VALUES(`HoverHeight`), `HealthModifier` =
  VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`), `ArmorModifier` = VALUES(`ArmorModifier`),
  `ExperienceModifier` = VALUES(`ExperienceModifier`), `RacialLeader` = VALUES(`RacialLeader`), `movementId` =
  VALUES(`movementId`), `RegenHealth` = VALUES(`RegenHealth`), `CreatureImmunitiesId` =
  VALUES(`CreatureImmunitiesId`), `flags_extra` = VALUES(`flags_extra`), `ScriptName` = VALUES(`ScriptName`),
  `VerifiedBuild` = VALUES(`VerifiedBuild`);

-- 4833, 4839, 19184 and 19183 are stand-ins: the captured displays 255232, 255233, 255296 and 255297 are in neither
-- the client's nor the server's CreatureDisplayInfo.
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (255230,255231,255232,255233,255283,255296,255297);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
  `VerifiedBuild`) VALUES
(255230, 0, 1858, 1, 1, 0),
(255231, 0, 1856, 1, 1, 0),
(255231, 1, 1857, 1, 1, 0),
(255232, 0, 4833, 1, 1, 0),
(255233, 0, 4839, 1, 1, 0),
(255283, 0, 1858, 1, 1, 0),
(255296, 0, 19184, 1, 1, 0),
(255297, 0, 19183, 1, 1, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (255230,255231,255232,255233);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(255230, 1, 1899, 1984, 0, 0),
(255231, 1, 12328, 0, 0, 0),
(255232, 1, 1903, 0, 0, 0),
(255233, 1, 2179, 0, 2551, 0);

DELETE FROM `npc_vendor` WHERE `entry` = 255232;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(255232, 0, 2148, 0, 0, 0, 0),
(255232, 0, 2149, 0, 0, 0, 0),
(255232, 0, 2150, 0, 0, 0, 0),
(255232, 0, 2151, 0, 0, 0, 0),
(255232, 0, 2152, 0, 0, 0, 0),
(255232, 0, 2153, 0, 0, 0, 0),
(255232, 0, 2446, 0, 0, 0, 0),
(255232, 0, 4817, 1, 9000, 0, 0),
(255232, 0, 4818, 1, 9000, 0, 0),
(255232, 0, 4824, 1, 9000, 0, 0),
(255232, 0, 4825, 1, 9000, 0, 0),
(255232, 0, 4826, 1, 9000, 0, 0),
(255232, 0, 17192, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (255230,255231,255233,255283) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
  `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
  `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`,
  `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`,
  `target_y`, `target_z`, `target_o`, `comment`) VALUES
(255230, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 7164, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theramore Soldier - On Aggro - Cast ''Defensive Stance'''),
(255230, 0, 1, 0, 105, 0, 25, 0, 2100, 2400, 12800, 15200, 0, 5, 11, 72, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Theramore Soldier - On Victim Casting - Cast ''Shield Bash'''),
(255230, 0, 2, 0, 2, 0, 100, 1, 20, 40, 0, 0, 0, 0, 11, 6713, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Theramore Soldier - Between 20-40% Health - Cast ''Disarm'' (No Repeat)'),
(255231, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 12000, 14000, 0, 0, 11, 6074, 32, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theramore Mender - In Combat - Cast ''Renew'''),
(255231, 0, 1, 0, 0, 0, 100, 0, 1000, 3000, 4000, 5500, 0, 0, 11, 9734, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Theramore Mender - In Combat - Cast ''Holy Smite'''),
(255231, 0, 2, 0, 2, 0, 100, 1, 5, 40, 0, 0, 0, 0, 11, 2052, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theramore Mender - Between 5-40% Health - Cast ''Lesser Heal'' (No Repeat)'),
(255233, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 7164, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Captain Farran - On Aggro - Cast ''Defensive Stance'''),
(255233, 0, 1, 0, 105, 0, 25, 0, 2100, 2400, 12800, 15200, 0, 5, 11, 72, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Captain Farran - On Victim Casting - Cast ''Shield Bash'''),
(255233, 0, 2, 0, 2, 0, 100, 1, 20, 40, 0, 0, 0, 0, 11, 6713, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Captain Farran - Between 20-40% Health - Cast ''Disarm'' (No Repeat)'),
(255283, 0, 0, 1, 19, 0, 100, 0, 255024, 0, 0, 0, 0, 0, 53, 1, 255283, 0, 255024, 60000, 1, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Viktorin Newbery - On Quest ''Traitor Amongst Traitors'' Taken - Start Escort'),
(255283, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 91, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Viktorin Newbery - Linked - Stand Up'),
(255283, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Viktorin Newbery - Linked - Say Line 0'),
(255283, 0, 3, 0, 40, 0, 100, 0, 9, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Viktorin Newbery - On Waypoint 9 Reached - Say Line 1');

DELETE FROM `creature_text` WHERE `CreatureID` = 255283;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`,
  `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(255283, 0, 0, 'Thank you. Stay close - if Farran''s men see me walk out of here, they will not hesitate.', 12, 0, 100, 0, 0, 0, 0, 0, 'Viktorin Newbery - escort start'),
(255283, 1, 0, 'This is far enough. I will make for Theramore and tell Lady Proudmoore everything.', 12, 0, 100, 0, 0, 0, 0, 0, 'Viktorin Newbery - escort end');

DELETE FROM `waypoints` WHERE `entry` = 255283;
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`,
  `point_comment`) VALUES
(255283, 1, -2840, -2522, 211.95, NULL, 0, 'Viktorin Newbery - courtyard east'),
(255283, 2, -2847, -2505, 211.7, NULL, 0, 'Viktorin Newbery - courtyard'),
(255283, 3, -2858, -2490, 211.46, NULL, 0, 'Viktorin Newbery - west of the well'),
(255283, 4, -2866, -2470, 211.41, NULL, 0, 'Viktorin Newbery - east of the fence'),
(255283, 5, -2867, -2458, 211.41, NULL, 0, 'Viktorin Newbery - inside the gate'),
(255283, 6, -2867, -2444, 211.41, NULL, 0, 'Viktorin Newbery - the gate'),
(255283, 7, -2868, -2428, 211.41, NULL, 0, 'Viktorin Newbery - outside the gate'),
(255283, 8, -2867, -2410, 211.41, NULL, 0, 'Viktorin Newbery - the road'),
(255283, 9, -2866, -2395, 211.41, NULL, 0, 'Viktorin Newbery - escort end');

INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`,
  `SuggestedGroupNum`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `Flags`, `RewardItem1`,
  `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`,
  `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`,
  `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardFactionID1`, `RewardFactionValue1`, `AllowableRaces`,
  `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`,
  `RequiredNpcOrGo2`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `VerifiedBuild`) VALUES
(255022, 2, 21, 18, 17, 0, 3, 6, 0, 1170, 8, 375250, 150, 1397886, 1, 0, 0, 0, 0, 0, 0, 0, 0, 81, 6, 0,
  'Blood Must Have Blood', 'Slay Theramore Marines and Theramore Menders at Fort Airheart',
  'The human fort atop the mountain has long been too close for comfort. Warchief Thrall ordered us to leave them alone, and leave them alone we have, as they had done the same in kind.$B$BBut yesterday my daughter was cut down by human blade, and though she lives, it is only by the strength of her will. She is not a warrior, she was only gathering food for our dinner.$B$BThe peace our warchief wishes will not happen while they seek bloodshed, I am sure he too will understand.',
  '', 'Return to Soslenu Irontusks at Camp Taurajo in the Barrens.', 255230, 255231, 6, 6, 0),
(255023, 2, 21, 18, 17, 0, 3, 6, 0, 1170, 8, 375250, 150, 1397886, 1, 355151, 1, 355152, 1, 355153, 1, 355154, 1, 81, 6,
  0, 'Daelin''s Legacy', 'Kill Captain Farran at Fort Airheart.',
  'You...please, listen...$B$BWhen they left me for dead...they said Captain Farran...ordered them to attack...$B$B...Wants war...with Taurajo...$B$B<The Tauren seems to be struggling to talk through her injuries, but it sounds like you should kill this Captain Farran.>',
  '', 'Return to Hausisse Irontusks at Camp Taurajo in the Barrens.', 255233, 0, 1, 0, 0),
(255024, 2, 21, 18, 17, 0, 3, 6, 0, 1170, 2, 375250, 150, 1397886, 1, 0, 0, 0, 0, 0, 0, 0, 0, 81, 6, 0,
  'Traitor Amongst Traitors', 'Escort Viktorin Newbery out of Fort Airheart',
  'Wait!$B$B<The human, surprisingly, seems to speak mostly fluent orcish.>$B$BBefore you kill me, at least hear me out, I''m not your enemy. None of us are supposed to be, war with the Horde is the last thing Lady Proudmoore wants. Our orders were to keep the peace, but our captain was originally one of Daelin''s men, seems like he''s still more loyal to his old Grand Admiral than he is to Lady Proudmoore...$B$BNot that I can blame only him, I was the only one who spoke up against him, so I''ve been deemed a traitor. I know you don''t have any reason to trust me, but I''d like to get out of here so I can report all this to Lady Proudmoore. She wants peace with your people, and I at least believe in her ideals...seems like I''m the only one.',
  'Help Viktorin Newbery escape Fort Airheart', 'Speak to Viktorin Newbery in the Barrens.', 0, 0, 0, 0, 0)
ON DUPLICATE KEY UPDATE `QuestType` = VALUES(`QuestType`), `QuestLevel` = VALUES(`QuestLevel`), `MinLevel` =
  VALUES(`MinLevel`), `QuestSortID` = VALUES(`QuestSortID`), `QuestInfoID` = VALUES(`QuestInfoID`),
  `SuggestedGroupNum` = VALUES(`SuggestedGroupNum`), `RewardXPDifficulty` = VALUES(`RewardXPDifficulty`),
  `RewardMoney` = VALUES(`RewardMoney`), `RewardMoneyDifficulty` = VALUES(`RewardMoneyDifficulty`), `Flags` =
  VALUES(`Flags`), `RewardItem1` = VALUES(`RewardItem1`), `RewardAmount1` = VALUES(`RewardAmount1`), `RewardItem2` =
  VALUES(`RewardItem2`), `RewardAmount2` = VALUES(`RewardAmount2`), `RewardChoiceItemID1` =
  VALUES(`RewardChoiceItemID1`), `RewardChoiceItemQuantity1` = VALUES(`RewardChoiceItemQuantity1`),
  `RewardChoiceItemID2` = VALUES(`RewardChoiceItemID2`), `RewardChoiceItemQuantity2` =
  VALUES(`RewardChoiceItemQuantity2`), `RewardChoiceItemID3` = VALUES(`RewardChoiceItemID3`),
  `RewardChoiceItemQuantity3` = VALUES(`RewardChoiceItemQuantity3`), `RewardChoiceItemID4` =
  VALUES(`RewardChoiceItemID4`), `RewardChoiceItemQuantity4` = VALUES(`RewardChoiceItemQuantity4`), `RewardFactionID1`
  = VALUES(`RewardFactionID1`), `RewardFactionValue1` = VALUES(`RewardFactionValue1`), `AllowableRaces` =
  VALUES(`AllowableRaces`), `LogTitle` = VALUES(`LogTitle`), `LogDescription` = VALUES(`LogDescription`),
  `QuestDescription` = VALUES(`QuestDescription`), `AreaDescription` = VALUES(`AreaDescription`), `QuestCompletionLog`
  = VALUES(`QuestCompletionLog`), `RequiredNpcOrGo1` = VALUES(`RequiredNpcOrGo1`), `RequiredNpcOrGo2` =
  VALUES(`RequiredNpcOrGo2`), `RequiredNpcOrGoCount1` = VALUES(`RequiredNpcOrGoCount1`), `RequiredNpcOrGoCount2` =
  VALUES(`RequiredNpcOrGoCount2`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `quest_template_addon` WHERE `ID` IN (255022,255023,255024);
INSERT INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`,
  `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`,
  `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`,
  `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`) VALUES
(255022, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(255023, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(255024, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (255022,255023,255024);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`,
  `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(255022, 0, 0, 0, 0, 0, 0, 0, 0, 'Then it is done. My daughter''s blood has been answered, and the humans will think twice before they come down from that mountain again.$B$BTake this, with the thanks of the Irontusks.', 0),
(255023, 0, 0, 0, 0, 0, 0, 0, 0, 'Farran... is dead? Then perhaps the peace the Warchief wants can hold a while longer.$B$BThank you, $N. Rest now - I will.', 0),
(255024, 0, 0, 0, 0, 0, 0, 0, 0, 'We made it out. I will not forget this, $N.$B$BLady Proudmoore will hear the truth about Fort Airheart - and about her captain.', 0);

DELETE FROM `creature_queststarter` WHERE `quest` IN (255022,255023,255024);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(255296, 255022),
(255297, 255023),
(255283, 255024);

DELETE FROM `creature_questender` WHERE `quest` IN (255022,255023,255024);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(255296, 255022),
(255297, 255023),
(255283, 255024);

DELETE FROM `creature` WHERE `guid` BETWEEN 6206001 AND 6206026;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
  `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`,
  `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`,
  `CreateObject`, `Comment`) VALUES
(6206001, 255232, 1, 0, 0, 1, 1, 1, -2894, -2484, 213.11, 5.78, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Dieter Holdston (Descension 15ad9dc2 stand-in)'),
(6206002, 255233, 1, 0, 0, 1, 1, 1, -2818, -2520, 215.6, 3.6, 600, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Captain Farran (Descension 15ad9dc2 stand-in)'),
(6206003, 255283, 1, 0, 0, 1, 1, 0, -2831, -2537, 212.25, 2.18, 120, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Viktorin Newbery (Descension 15ad9dc2 stand-in)'),
(6206005, 255296, 1, 0, 0, 1, 1, 0, -2366.5, -1985.5, 96.95, 4, 120, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Soslenu Irontusks, Camp Taurajo (Descension 15ad9dc2 stand-in)'),
(6206006, 255297, 1, 0, 0, 1, 1, 0, -2364, -1988.5, 96.95, 2.7, 120, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Hausisse Irontusks, Camp Taurajo (Descension 15ad9dc2 stand-in)'),
(6206011, 255230, 1, 0, 0, 1, 1, 1, -2862, -2459, 211.45, 1.57, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Theramore Soldier (Descension 15ad9dc2 stand-in)'),
(6206012, 255230, 1, 0, 0, 1, 1, 1, -2872, -2459, 211.45, 1.57, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Theramore Soldier (Descension 15ad9dc2 stand-in)'),
(6206013, 255230, 1, 0, 0, 1, 1, 1, -2853, -2487, 211.5, 1.57, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Theramore Soldier (Descension 15ad9dc2 stand-in)'),
(6206014, 255230, 1, 0, 0, 1, 1, 1, -2881, -2522, 212.15, 4.25, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Theramore Soldier (Descension 15ad9dc2 stand-in)'),
(6206015, 255230, 1, 0, 0, 1, 1, 1, -2840, -2510, 211.8, 2.3, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Theramore Soldier (Descension 15ad9dc2 stand-in)'),
(6206016, 255230, 1, 0, 0, 1, 1, 1, -2905, -2530, 211.7, 0.6, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Theramore Soldier (Descension 15ad9dc2 stand-in)'),
(6206021, 255231, 1, 0, 0, 1, 1, 1, -2898, -2512, 211.7, 0.8, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Theramore Mender (Descension 15ad9dc2 stand-in)'),
(6206022, 255231, 1, 0, 0, 1, 1, 1, -2825, -2470, 212.8, 3.14, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Theramore Mender (Descension 15ad9dc2 stand-in)'),
(6206023, 255231, 1, 0, 0, 1, 1, 1, -2858, -2530, 214.3, 1.57, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Theramore Mender (Descension 15ad9dc2 stand-in)'),
(6206024, 255231, 1, 0, 0, 1, 1, 1, -2853, -2474, 211.8, 2.4, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Theramore Mender (Descension 15ad9dc2 stand-in)'),
(6206025, 255231, 1, 0, 0, 1, 1, 1, -2885, -2500, 211.7, 0.3, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Theramore Mender (Descension 15ad9dc2 stand-in)'),
(6206026, 255231, 1, 0, 0, 1, 1, 1, -2840, -2490, 211.6, 3, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Theramore Mender (Descension 15ad9dc2 stand-in)');

DELETE FROM `creature_addon` WHERE `guid` BETWEEN 6206001 AND 6206026;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`,
  `auras`) VALUES
(6206003, 0, 0, 8, 0, 0, 0, NULL),
(6206006, 0, 0, 3, 0, 0, 0, NULL);
