-- CoA misc singles: Brother Durnar and the Brewin' Brothers quest data (Loch Modan), Teralis and Adazekar on
-- their Quel'thalas island, Terry Palin, and the female Scheming Protector's look and gossip. Realm caches and
-- footage; Brother Bran and the quest starters and enders are held back.

-- Creatures (realm creature cache; levels from tooltips where seen).
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(991493, 0, 0, 0, 0, 0, 'Brother Durnar', 'Brewin'' Brothers Co', NULL, 25560, 20, 20, 0, 55, 129, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1, 1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(354078, 0, 0, 0, 0, 0, 'Mo''grosh Ogre Kill Credit', NULL, NULL, 0, 1, 1, 0, 35, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 33554434, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1, 1, 1, 1, 0, 0, 1, 0, 128, '', 0),
(59015, 0, 0, 0, 0, 0, 'Teralis', NULL, NULL, 5901500, 64, 64, 0, 35, 1, 1, 1.14286, 1, 1, 20, 2, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 8.4375, 3, 1, 1, 0, 0, 1, 0, 0, '', 0),
(59016, 0, 0, 0, 0, 0, 'Adazekar', NULL, 'Attack', 0, 70, 70, 0, 14, 0, 1, 1.14286, 1, 1, 20, 2, 0, 1, 2000, 2000, 1, 1, 1, 2, 2048, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 22, 3, 1, 1, 0, 0, 1, 0, 0, '', 0) ON DUPLICATE KEY UPDATE `difficulty_entry_1` = VALUES(`difficulty_entry_1`), `difficulty_entry_2` = VALUES(`difficulty_entry_2`), `difficulty_entry_3` = VALUES(`difficulty_entry_3`), `KillCredit1` = VALUES(`KillCredit1`), `KillCredit2` = VALUES(`KillCredit2`), `name` = VALUES(`name`), `subname` = VALUES(`subname`), `IconName` = VALUES(`IconName`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `exp` = VALUES(`exp`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`), `speed_swim` = VALUES(`speed_swim`), `speed_flight` = VALUES(`speed_flight`), `detection_range` = VALUES(`detection_range`), `rank` = VALUES(`rank`), `dmgschool` = VALUES(`dmgschool`), `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`), `BaseVariance` = VALUES(`BaseVariance`), `RangeVariance` = VALUES(`RangeVariance`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `dynamicflags` = VALUES(`dynamicflags`), `family` = VALUES(`family`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `pickpocketloot` = VALUES(`pickpocketloot`), `skinloot` = VALUES(`skinloot`), `PetSpellDataId` = VALUES(`PetSpellDataId`), `VehicleId` = VALUES(`VehicleId`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`), `AIName` = VALUES(`AIName`), `MovementType` = VALUES(`MovementType`), `HoverHeight` = VALUES(`HoverHeight`), `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`), `ArmorModifier` = VALUES(`ArmorModifier`), `ExperienceModifier` = VALUES(`ExperienceModifier`), `RacialLeader` = VALUES(`RacialLeader`), `movementId` = VALUES(`movementId`), `RegenHealth` = VALUES(`RegenHealth`), `CreatureImmunitiesId` = VALUES(`CreatureImmunitiesId`), `flags_extra` = VALUES(`flags_extra`), `ScriptName` = VALUES(`ScriptName`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

UPDATE `creature_template` SET `KillCredit1` = 354078 WHERE `entry` IN (1178, 1179, 1180, 1181);
UPDATE `creature_template` SET `subname` = 'Woodcutting Trainer' WHERE `entry` = 1650;
UPDATE `creature_template` SET `gossip_menu_id` = 35021 WHERE `entry` = 776791;

-- Live displays 811492 and 177242 are not in the client; presets rebuild them.
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (991493, 354078, 59015, 59016, 776791);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(991493, 0, 53, 1, 1, 0),
(354078, 0, 11686, 1, 1, 0),
(59015, 0, 51163, 1, 1, 0),
(59016, 0, 36465, 1, 1, 0),
(776791, 0, 50, 1, 1, 0);

DELETE FROM `creature_display_preset` WHERE `entry` IN (991493, 776791);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(991493, 53, 3, 0, 1, 1, 5, 7, 6, 5, 0, 0, 0, 0, 66157, 11062, 66167, 66152, 0, 0, 0, 0),
(776791, 50, 1, 1, 1, 2, 0, 9, 0, 0, 0, 0, 0, 5921, 0, 5922, 5747, 5675, 0, 0, 0, 0);

-- Creature and gameobject guids 12142000-12142009 are reserved for this file; 12142000 is Bran's (held).
DELETE FROM `creature` WHERE `guid` BETWEEN 12142001 AND 12142003;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142001, 991493, 0, 0, 0, 1, 1, 0, -5268.77, -4142.55, 331.95, 1.7, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Brother Durnar (Tapworks, behind the bar)'),
(12142002, 59015, 0, 0, 0, 1, 1, 0, 4282.5, -2785.0, 6.06, 3.6, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Teralis (Quel''thalas island, by the stone table)'),
(12142003, 59016, 0, 0, 0, 1, 1, 0, 4282.5, -2800.0, 5.4, 1.5708, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Adazekar (Quel''thalas island, facing Teralis)');

-- Gossip (wdb_npccache texts; option texts from the screenshots and videos).
DELETE FROM `npc_text` WHERE `ID` IN (25560, 35021, 58041, 58045, 58046);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`, `em0_0`, `em0_1`, `VerifiedBuild`) VALUES
(25560, 'Oi, ye don''t need fancy words and glitter tae know good beer. Ye need a brew that hits ye like a warhammer—none of this weak stuff.$B$BMy brew? It''s got the strength of a mountain and the taste of... well, a mountain, too! Ye don’t need a delicate sip, ye need a hearty gulp that''ll put hair on yer chest.$B$BNow, that''s beer.', 'Oi, ye don''t need fancy words and glitter tae know good beer. Ye need a brew that hits ye like a warhammer—none of this weak stuff.$B$BMy brew? It''s got the strength of a mountain and the taste of... well, a mountain, too! Ye don’t need a delicate sip, ye need a hearty gulp that''ll put hair on yer chest.$B$BNow, that''s beer.', 0, 0, 1, 0, 0, 0),
(35021, 'I''ve only seen one skirmish with the Defias and I- I don''t think I can handle another. It''s terrifying, Katherine DIED. She… she lived close to me. And she''s just GONE now. I don''t want to die. I don''t know if I can do this.$B$BJoining the militia was a mistake.$B$BI don''t want to betray the others, but I… I need to get away.', 'I''ve only seen one skirmish with the Defias and I- I don''t think I can handle another. It''s terrifying, Katherine DIED. She… she lived close to me. And she''s just GONE now. I don''t want to die. I don''t know if I can do this.$B$BJoining the militia was a mistake.$B$BI don''t want to betray the others, but I… I need to get away.', 0, 0, 1, 0, 0, 0),
(58041, 'Our people have dwelled on this island for many sunsets, yet only in legends have we heard of a beast like this.$B$BBut there''s no time for words. We can pull the beast from the sky, but it will take more than my strength alone.', 'Our people have dwelled on this island for many sunsets, yet only in legends have we heard of a beast like this.$B$BBut there''s no time for words. We can pull the beast from the sky, but it will take more than my strength alone.', 0, 0, 1, 0, 0, 0),
(58045, 'This is no surprise. For many years he hid deep within the scarred soil, crafting elementals of stone. Now he seeks to leave the broken world of Outland and find new purchase upon your soil. For this reason he created me: but I rejected him, and now he uses my eyes to scry on Azeroth. But we can help eachother...', 'This is no surprise. For many years he hid deep within the scarred soil, crafting elementals of stone. Now he seeks to leave the broken world of Outland and find new purchase upon your soil. For this reason he created me: but I rejected him, and now he uses my eyes to scry on Azeroth. But we can help eachother...', 0, 0, 1, 0, 0, 0),
(58046, 'In this world, power crystalizes in the form of mysterious objects hidden throughout the land. You must find them. Each holds extraordinary power: use it if you wish, but find every last one. Once you have done so, return to me. Use the power to free me from my shackles, and I shall serve you instead of Adazekar.', 'In this world, power crystalizes in the form of mysterious objects hidden throughout the land. You must find them. Each holds extraordinary power: use it if you wish, but find every last one. Once you have done so, return to me. Use the power to free me from my shackles, and I shall serve you instead of Adazekar.', 0, 0, 1, 0, 0, 0);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (25560, 35021, 5901500, 5901501, 5901502, 5901503);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(25560, 25560),
(35021, 35021),
(5901500, 58041),
(5901501, 58041),
(5901502, 58045),
(5901503, 58046);

DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (25560, 5901500, 5901501, 5901502, 5901503);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`) VALUES
(25560, 0, 1, 'I''d like a sample, please.', 0, 3, 128, 0, 0, 0, 0, '', 0),
(5901500, 0, 0, '<Place your hand on the stone>', 0, 1, 1, 5901501, 0, 0, 0, '', 0),
(5901501, 0, 0, 'I have bested many beasts of Hellfire, Wyvern, but never have I found this ''geomancer''.', 0, 1, 1, 5901502, 0, 0, 0, '', 0),
(5901502, 0, 0, 'Fascinating. What do you propose?', 0, 1, 1, 5901503, 0, 0, 0, '', 0),
(5901503, 0, 0, 'It''s a deal, Teralis. I will find all the Mysterious Objects.', 0, 1, 1, 0, 0, 0, 0, '', 0);

DELETE FROM `npc_vendor` WHERE (`entry` = 991493) OR (`entry` = 1650 AND `item` = 6954);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(991493, 0, 772594, 0, 0, 0, 0),
(1650, 1, 6954, 0, 0, 0, 0);

-- Adazekar's lines (video -tL-3KunDBs 0:41-0:48).
DELETE FROM `creature_text` WHERE `CreatureID` = 59016;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(59016, 0, 0, 'So, my creation: you seek to defy me even now? Perhaps your usefulness is ended. I will forge a more obedient servant from your earth.', 12, 0, 100, 0, 0, 0, 0, 0, 'Adazekar - to Teralis'),
(59016, 1, 0, 'And you, mortal. Do not interfear with my creations. They are mine to raise and destroy as I desire: mere constructs of earth and stone. Leave this place, and you may yet survive...', 12, 0, 100, 0, 0, 0, 0, 0, 'Adazekar - to the player');

-- Teralis hands his last option to Adazekar: say, Petrified, say, Elemental Shift to Desolace (-tL-3KunDBs 0:38-0:49).
DELETE FROM `smart_scripts` WHERE (`entryorguid` IN (59015, 59016) AND `source_type` = 0)
  OR (`entryorguid` = 5901600 AND `source_type` = 9);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
  `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
  `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
  `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
  `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(59015, 0, 0, 1, 62, 0, 100, 0, 5901503, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Teralis - On Gossip Option 0 Selected - Close Gossip'),
(59015, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 5901600, 0, 0, 0, 0, 0, 19, 59016, 60, 0, 0, 0, 0, 0, 0, 'Teralis - On Link - Run Script on Closest Adazekar'),
(59016, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Adazekar - On Reset - Set Reactstate Passive'),
(5901600, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Adazekar - Actionlist - Say Line 0'),
(5901600, 9, 1, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 0, 11, 991389, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Adazekar - Actionlist - Cast Petrified'),
(5901600, 9, 2, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Adazekar - Actionlist - Say Line 1'),
(5901600, 9, 3, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 0, 0, 11, 991387, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Adazekar - Actionlist - Cast Elemental Shift');

-- Teleport points: portal 254079 -> island platform (991386), Adazekar -> sea off Sar'theris Strand (991387).
DELETE FROM `spell_target_position` WHERE `ID` IN (991386, 991387);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(991386, 0, 0, 4262.0, -2850.0, 12.222, 1.27, 0),
(991387, 0, 1, -173.0, 2729.0, 0.0, 2.39, 0);

-- Objects (realm gameobject cache).
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(25427, 3, 31, 'Stolen Ale', '', 'Looting', '', 1, 1689, 25427, 0, 1, 0, 0, 0, 0, 254045, 0, 1, 0, 1, '', '', 0),
(254079, 22, 238031, 'Mysterious Portal', '', '', '', 0.8, 991386, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0) ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `IconName` = VALUES(`IconName`), `castBarCaption` = VALUES(`castBarCaption`), `unk1` = VALUES(`unk1`), `size` = VALUES(`size`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`), `Data2` = VALUES(`Data2`), `Data3` = VALUES(`Data3`), `Data4` = VALUES(`Data4`), `Data5` = VALUES(`Data5`), `Data6` = VALUES(`Data6`), `Data7` = VALUES(`Data7`), `Data8` = VALUES(`Data8`), `Data9` = VALUES(`Data9`), `Data10` = VALUES(`Data10`), `Data11` = VALUES(`Data11`), `Data12` = VALUES(`Data12`), `AIName` = VALUES(`AIName`), `ScriptName` = VALUES(`ScriptName`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `gameobject_loot_template` WHERE `Entry` = 25427;
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(25427, 1252807, 0, 100, 1, 1, 0, 1, 1, 'Stolen Ale - Crate Full of Ales');

DELETE FROM `gameobject` WHERE `guid` BETWEEN 12142000 AND 12142001;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12142000, 25427, 0, 0, 0, 1, 1, -4952.39, -4068.84, 299.229, 0, 0, 0, 0, 1, 60, 100, 1, '', 0, 'Stolen Ale (Mo''grosh mound floor)'),
(12142001, 254079, 0, 0, 0, 1, 1, -8305.12, 544.332, 99.603, 0, 0, 0, 0, 1, 180, 100, 1, '', 0, 'Mysterious Portal (Dwarven District, upstairs room)');

-- Quests (wdb_questcache, captured 2026-09-04). No source holds their progress or completion text.
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `StartItem`, `Flags`, `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardFactionID1`, `RewardFactionValue1`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `RequiredItemId1`, `RequiredItemCount1`, `ObjectiveText1`, `VerifiedBuild`) VALUES
(254044, 2, 19, 9, 38, 0, 0, 3, 375, 202, 0, 8, 375250, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 47, 3, 'The Brewin'' Brothers', 'Look into the missing ale shipment from the Brewin'' Brothers Company for Vidra Hearthstove.', 'Traveler, I''d make a request of ye, if I may.  The Inn''s runnin'' low on ale, and we ''aven''t received our scheduled shipment from the Brewin'' Brothers yet.  If ye could go to ''em and find out what the hold up is, maybe bring us back some brews, I''ll make it worth yer while.  Ye can find ''em at their brewery in the east, across the Loch, the Cask and Crucible. ', '', 'Seek out Brother Bran at The Brother''s Tapworks in Loch Modan.', 0, 0, 0, 0, '', 0),
(254045, 2, 19, 9, 38, 1, 3, 5, 375, 202, 0, 0, 375250, 200, 1397886, 1, 0, 0, 0, 0, 0, 0, 0, 0, 47, 4, 'Alenappers!', 'Brother Bran has asked you to recover the stolen Crate of Ales from the ogres to the north.', 'Aren’t you a sight for sore eyes, traveler. We had a shipment of ale all boxed up and ready, but those ogres up north nicked it in the dead of night.  If you’re up for it, I’d have you go retrieve it. With any luck, there might be a bottle or two left for you in there.', '', 'Report back to Brother Bran at The Brother''s Tapworks in Loch Modan.', 0, 0, 1252807, 1, '', 0),
(254058, 2, 19, 9, 38, 1, 3, 6, 375, 202, 0, 0, 375250, 200, 1397886, 1, 0, 0, 0, 0, 0, 0, 0, 0, 47, 4, 'Club Thieving Fingers', 'Brother Bran wants you to deal with the ogres that have been stealing from the Brother''s Tapworks.', 'We at the Brother''s Tapworks have had enough of those filthy ogres up north.  They have been stealing from us for too long, and it is time they were taught a proper lesson. Show them there are consequences for messing with our ale.', '', 'Report back to Brother Bran at The Brother''s Tapworks in Loch Modan.', 354078, 10, 0, 0, 'Mo''grosh Ogre slain', 0),
(254109, 2, 19, 9, 38, 0, 0, 4, 375, 202, 1252809, 0, 375250, 100, 0, 0, 500664, 1, 500809, 1, 500810, 1, 500811, 1, 47, 3, 'Brothers Brew Delivery', 'Deliver Crate of Ale to Vidra Hearthstove in Stoutlager Inn.', 'Thanks to you, $N, we finally recovered our crate of ale from those ogres. They''ve been intercepting our shipments for weeks, stalling business and leaving the Stoutlager Inn without it''s best drink.  Now we just need to finish the job. Take this crate to Vidra Hearthstove at the Stoutlager Inn. Try not to jostle it too much. It''s a delicate delivery.', '', 'Deliver Ale to Vidra Hearthstove in Thelsamar.', 0, 0, 1252809, 1, '', 0) ON DUPLICATE KEY UPDATE `QuestType` = VALUES(`QuestType`), `QuestLevel` = VALUES(`QuestLevel`), `MinLevel` = VALUES(`MinLevel`), `QuestSortID` = VALUES(`QuestSortID`), `QuestInfoID` = VALUES(`QuestInfoID`), `SuggestedGroupNum` = VALUES(`SuggestedGroupNum`), `RewardXPDifficulty` = VALUES(`RewardXPDifficulty`), `RewardMoney` = VALUES(`RewardMoney`), `RewardMoneyDifficulty` = VALUES(`RewardMoneyDifficulty`), `StartItem` = VALUES(`StartItem`), `Flags` = VALUES(`Flags`), `RewardItem1` = VALUES(`RewardItem1`), `RewardAmount1` = VALUES(`RewardAmount1`), `RewardItem2` = VALUES(`RewardItem2`), `RewardAmount2` = VALUES(`RewardAmount2`), `RewardChoiceItemID1` = VALUES(`RewardChoiceItemID1`), `RewardChoiceItemQuantity1` = VALUES(`RewardChoiceItemQuantity1`), `RewardChoiceItemID2` = VALUES(`RewardChoiceItemID2`), `RewardChoiceItemQuantity2` = VALUES(`RewardChoiceItemQuantity2`), `RewardChoiceItemID3` = VALUES(`RewardChoiceItemID3`), `RewardChoiceItemQuantity3` = VALUES(`RewardChoiceItemQuantity3`), `RewardChoiceItemID4` = VALUES(`RewardChoiceItemID4`), `RewardChoiceItemQuantity4` = VALUES(`RewardChoiceItemQuantity4`), `RewardFactionID1` = VALUES(`RewardFactionID1`), `RewardFactionValue1` = VALUES(`RewardFactionValue1`), `LogTitle` = VALUES(`LogTitle`), `LogDescription` = VALUES(`LogDescription`), `QuestDescription` = VALUES(`QuestDescription`), `AreaDescription` = VALUES(`AreaDescription`), `QuestCompletionLog` = VALUES(`QuestCompletionLog`), `RequiredNpcOrGo1` = VALUES(`RequiredNpcOrGo1`), `RequiredNpcOrGoCount1` = VALUES(`RequiredNpcOrGoCount1`), `RequiredItemId1` = VALUES(`RequiredItemId1`), `RequiredItemCount1` = VALUES(`RequiredItemCount1`), `ObjectiveText1` = VALUES(`ObjectiveText1`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

-- 254044 leads to Alenappers!; the delivery hands over the crate recovered there (quest texts).
DELETE FROM `quest_template_addon` WHERE `ID` IN (254044, 254109);
INSERT INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`) VALUES
(254044, 0, 0, 0, 0, 0, 0, 254045, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(254109, 0, 0, 0, 254045, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0);
