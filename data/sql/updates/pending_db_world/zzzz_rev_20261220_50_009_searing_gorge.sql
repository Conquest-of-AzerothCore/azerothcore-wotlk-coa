-- Searing Gorge. MatodanDLC dLbbU20iAGo 26:40, 28:19, 29:17, 29:47, 42:30, 42:40 and 43:20.
-- The second iron tower overlooks the lockbox. Both the inn furniture and the Dark Iron camp are map doodads.
-- The Lookouts' equipment belongs to 14622. The thief borrows the dagger of Dark Iron Spy 6123.
-- The thief surrenders alive, so he has no corpse loot.
INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `gossip_menu_id`, `type`, `rank`, `HealthModifier`, `DamageModifier`, `unit_flags`, `dynamicflags`, `type_flags`, `flags_extra`, `CreatureImmunitiesId`, `lootid`, `AIName`, `VerifiedBuild`, `unit_class`, `BaseAttackTime`, `RangeAttackTime`, `unit_flags2`) VALUES
(255236, 'Lookout Kadriur', 'The Thorium Brotherhood', 52, 52, 1475, 2, 0, 7, 0, 1.072, 1, 768, 0, 0, 2, 0, 0, 'SmartAI', 12340, 1, 2000, 2000, 2048),
(255181, 'Kala Fireboot', 'The Thorium Brotherhood', 51, 51, 1475, 65665, 58220, 7, 0, 1.424, 1, 768, 0, 0, 2, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(255235, 'Dark Iron Thief', NULL, 48, 48, 54, 3, 58248, 7, 0, 1.52, 1, 0, 0, 0, 0, 0, 0, 'SmartAI', 12340, 1, 2000, 2000, 2048)
ON DUPLICATE KEY UPDATE
  `name` = VALUES(`name`),
  `subname` = VALUES(`subname`),
  `minlevel` = VALUES(`minlevel`),
  `maxlevel` = VALUES(`maxlevel`),
  `faction` = VALUES(`faction`),
  `npcflag` = VALUES(`npcflag`),
  `gossip_menu_id` = VALUES(`gossip_menu_id`),
  `type` = VALUES(`type`),
  `rank` = VALUES(`rank`),
  `HealthModifier` = VALUES(`HealthModifier`),
  `DamageModifier` = VALUES(`DamageModifier`),
  `unit_flags` = VALUES(`unit_flags`),
  `dynamicflags` = VALUES(`dynamicflags`),
  `type_flags` = VALUES(`type_flags`),
  `flags_extra` = VALUES(`flags_extra`),
  `CreatureImmunitiesId` = VALUES(`CreatureImmunitiesId`),
  `lootid` = VALUES(`lootid`),
  `AIName` = VALUES(`AIName`),
  `VerifiedBuild` = VALUES(`VerifiedBuild`),
  `unit_class` = VALUES(`unit_class`),
  `BaseAttackTime` = VALUES(`BaseAttackTime`),
  `RangeAttackTime` = VALUES(`RangeAttackTime`),
  `unit_flags2` = VALUES(`unit_flags2`);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (255181, 255235, 255236);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(255236, 0, 14670, 1, 1.0),
(255181, 0, 54, 1, 1.0),
(255235, 0, 7799, 1, 1.0);

DELETE FROM `creature_display_preset` WHERE `entry` IN (255181);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(255181, 54, 3, 1, 1, 27, 0, 10, 16, 0, 0, 0, 0, 0, 12947, 0, 19562, 0, 0, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (255235, 255236);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(255236, 1, 3361, 2081, 12523),
(255235, 1, 22215, 0, 0);

DELETE FROM `creature` WHERE `guid` IN (12824000, 12824001, 12824002, 12824003, 12824004);
INSERT INTO `creature` (`guid`, `id`, `map`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `Comment`) VALUES
(12824000, 255236, 0, 1, -6584.7, -1271, 339.3, 3.43, 120, 'Kadriur looking down over the lava'),
(12824001, 255181, 0, 0, -6549.224, -1219.048, 318.644, 3.05, 120, 'Kala behind the food tables in the guard tower'),
(12824002, 255235, 0, 1, -6642.0, -1335.0, 254.009, 4.95, 30, 'Dark Iron Thief on the rise opposite the two tents'),
(12824003, 14622, 0, 1, -6582, -1261.5, 340.337, 2.69, 120, 'Watch at the outer corner of the second tower'),
(12824004, 14622, 0, 1, -6579.55, -1265.75, 339.968, 4.96, 120, 'Lookout beside the turn in the catwalk');

DELETE FROM `npc_text` WHERE `ID` IN (58220, 58248, 58249);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `Probability0`) VALUES
(58220, 'Take it ye never had Dark Iron cookin'' before? Well what are ye waitin'' for, go on, find a seat, promise it''ll be worth yer while, I''ve got the authentic stuff, not whatever that gnome makes.', 'Take it ye never had Dark Iron cookin'' before? Well what are ye waitin'' for, go on, find a seat, promise it''ll be worth yer while, I''ve got the authentic stuff, not whatever that gnome makes.', 1),
(58248, 'Wait, wait, let''s talk this out!', 'Wait, wait, let''s talk this out!', 1),
(58249, '<The box seems to have been opened already.>', '<The box seems to have been opened already.>', 1);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (58220, 58248, 58249);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(58220, 58220),
(58248, 58248),
(58249, 58249);

DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (58220);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`) VALUES
(58220, 0, 5, 'Make this inn your home.', 2822, 8, 65536, 0),
(58220, 1, 1, 'I want to browse your goods.', 3370, 3, 128, 0),
(58220, 2, 0, 'What can I do at an inn?', 4308, 1, 1, 1221);

-- Kala's cache vendor rows (6948, 355075, 772061-772076) and filmed goods.
-- The missing staples are based on Innkeeper Firebrew. All prices come from the local item templates.
DELETE FROM `npc_vendor` WHERE `entry` IN (255181);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(255181, 1, 117, 0, 0, 0),
(255181, 2, 159, 0, 0, 0),
(255181, 3, 1179, 0, 0, 0),
(255181, 4, 1205, 0, 0, 0),
(255181, 5, 1645, 0, 0, 0),
(255181, 6, 1708, 0, 0, 0),
(255181, 7, 2287, 0, 0, 0),
(255181, 8, 2593, 0, 0, 0),
(255181, 9, 2594, 0, 0, 0),
(255181, 10, 2595, 0, 0, 0),
(255181, 11, 2596, 0, 0, 0),
(255181, 12, 2723, 0, 0, 0),
(255181, 13, 3770, 0, 0, 0),
(255181, 14, 3771, 0, 0, 0),
(255181, 15, 4599, 0, 0, 0),
(255181, 16, 8766, 0, 0, 0),
(255181, 17, 8952, 0, 0, 0),
(255181, 18, 27854, 0, 0, 0),
(255181, 19, 28399, 0, 0, 0),
(255181, 20, 35954, 0, 0, 0),
(255181, 21, 38430, 0, 0, 0),
(255181, 22, 355075, 0, 0, 0),
(255181, 23, 772065, 0, 0, 0),
(255181, 24, 772066, 0, 0, 0),
(255181, 25, 772067, 0, 0, 0),
(255181, 26, 772068, 0, 0, 0),
(255181, 27, 772069, 0, 0, 0),
(255181, 28, 772070, 0, 0, 0),
(255181, 29, 772071, 0, 0, 0),
(255181, 30, 772072, 0, 0, 0),
(255181, 31, 17058, 0, 0, 0),
(255181, 32, 772073, 0, 0, 0),
(255181, 33, 772074, 0, 0, 0),
(255181, 34, 772075, 0, 0, 0),
(255181, 35, 772076, 0, 0, 0),
(255181, 36, 772061, 0, 0, 0),
(255181, 37, 772062, 0, 0, 0),
(255181, 38, 772063, 0, 0, 0),
(255181, 39, 772064, 0, 0, 0),
(255181, 40, 6948, 0, 0, 0);

INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `size`, `Data1`, `Data3`, `Data8`, `VerifiedBuild`) VALUES
(255032, 2, 5743, 'Thorium Brotherhood Lockbox', 0.3, 255032, 58249, 1, 12340)
ON DUPLICATE KEY UPDATE
  `type` = VALUES(`type`),
  `displayId` = VALUES(`displayId`),
  `name` = VALUES(`name`),
  `size` = VALUES(`size`),
  `Data1` = VALUES(`Data1`),
  `Data3` = VALUES(`Data3`),
  `Data8` = VALUES(`Data8`),
  `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `gameobject` WHERE `guid` IN (12824000);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(12824000, 255032, 0, -6604.41, -1266.59, 265.938, 4.1, 0.88736237, -0.46107269, 0, 255, 1, 'Kadriur''s open box just off the lava');

DELETE FROM `creature_queststarter` WHERE `quest` IN (254096, 254110);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(255236, 254096),
(255235, 254110);

DELETE FROM `creature_questender` WHERE `quest` IN (254097, 254110);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(255235, 254097),
(255236, 254110);

DELETE FROM `gameobject_queststarter` WHERE `quest` IN (254097);
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
(255032, 254097);

DELETE FROM `gameobject_questender` WHERE `quest` IN (254096);
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(255032, 254096);

DELETE FROM `creature_text` WHERE `CreatureID` IN (255235);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `comment`) VALUES
(255235, 0, 0, 'Wait, wait, let''s talk this out!', 12, 0, 100, 'Dark Iron Thief - Surrender');

-- Both recorded dwarf displays have random-gender partners. Pin these two actors without changing shared model data.
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (-12824002, -12824000) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `comment`) VALUES
(-12824000, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 3, 0, 14670, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Kadriur - On spawn - Use the recorded lookout model'),
(-12824002, 0, 0, 1, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 3, 0, 7799, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Dark Iron Thief - On spawn - Use the recorded model'),
(-12824002, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 42, 0, 5, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Dark Iron Thief - Prevent a lethal blow from skipping the conversation'),
(-12824002, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 54, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Dark Iron Thief - Return to the Dark Iron faction'),
(-12824002, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 81, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Dark Iron Thief - Hide quest flags before surrender'),
(-12824002, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Dark Iron Thief - Look for intruders'),
(-12824002, 0, 5, 0, 9, 0, 100, 0, 0, 0, 8500, 12000, 0, 5, 11, 12540, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 'Dark Iron Thief - In melee - Gouge like a Thaurissan Agent'),
(-12824002, 0, 6, 7, 2, 0, 100, 1, 0, 15, 0, 0, 0, 0, 33, 255235, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Dark Iron Thief - At 15 percent - Credit the player who tagged him and nearby party'),
(-12824002, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Dark Iron Thief - Stop attacking'),
(-12824002, 0, 8, 9, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Dark Iron Thief - Remove lingering damage'),
(-12824002, 0, 9, 10, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 27, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Dark Iron Thief - Leave combat without an evade reset'),
(-12824002, 0, 10, 11, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 35, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Dark Iron Thief - Become friendly'),
(-12824002, 0, 11, 12, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 81, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Dark Iron Thief - Open the two quest interactions'),
(-12824002, 0, 12, 13, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Dark Iron Thief - Beg for mercy'),
(-12824002, 0, 13, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 120000, 20, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Dark Iron Thief - Leave after two minutes and return twenty seconds later');
