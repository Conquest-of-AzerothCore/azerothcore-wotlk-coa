-- Wetlands, map 0. Camp Blackwood, the lower chamber of Ironbeard's Tomb and Ram Ranch.

INSERT INTO `creature_template` (`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `family`, `type`, `type_flags`, `lootid`, `mingold`, `maxgold`, `AIName`, `HealthModifier`, `ManaModifier`, `ExperienceModifier`)
VALUES
(764586, 'Krazzle Sparkplug', 'Mercenary Hire', 115693, 24, 24, 35, 3, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, 'SmartAI', 1.02, 1, 0),
(764582, 'Forest Troll', '', 0, 26, 26, 7, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 764582, 39, 125, 'SmartAI', 1.02, 1, 1),
(764583, 'Ogre Mercenary', '', 0, 26, 26, 7, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 764583, 39, 125, 'SmartAI', 1.02, 1, 1),
(764584, 'Gnoll Mercenary', '', 0, 26, 26, 7, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 764584, 39, 125, 'SmartAI', 1.02, 1, 1),
(254998, 'Amalus', 'The Terror of Ironbeard''s Tomb', 0, 28, 28, 16, 0, 1, 1.25, 2000, 2000, 1, 0, 2048, 0, 10, 0, 254998, 0, 0, 'SmartAI', 4.0, 1, 1),
(254989, 'Dead Forest Troll Mercenary', '', 0, 26, 26, 35, 0, 0, 1, 2000, 2000, 1, 33555202, 2048, 0, 7, 0, 0, 0, 0, '', 1.02, 1, 0),
(254990, 'Dead Ogre Mercenary', '', 0, 26, 26, 35, 0, 0, 1, 2000, 2000, 1, 33555202, 2048, 0, 7, 0, 0, 0, 0, '', 1.02, 1, 0),
(254991, 'Dead Gnoll Mercenary', '', 0, 26, 26, 35, 0, 0, 1, 2000, 2000, 1, 33555202, 2048, 0, 7, 0, 0, 0, 0, '', 1.02, 1, 0),
(991508, 'Dorin Embergrip', 'Ram Ranch', 25569, 25, 25, 55, 3, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, 'SmartAI', 1.0, 1, 0),
(991509, 'Jorik Grizzlebeard', 'Ram Ranch', 25570, 25, 25, 55, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.0, 1, 0),
(991510, 'Balgar Rockbender', 'Ram Ranch', 25571, 25, 25, 55, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.0, 1, 0),
(991511, 'Broggen Stonefinger', 'Ram Ranch', 25572, 25, 25, 55, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.0, 1, 0),
(254992, 'Lost Brown Ram', '', 0, 20, 20, 35, 0, 0, 1, 2000, 2000, 1, 512, 2048, 0, 1, 0, 0, 0, 0, 'SmartAI', 0.93, 1, 0),
(254993, 'Lost Gray Ram', '', 0, 20, 20, 35, 0, 0, 1, 2000, 2000, 1, 512, 2048, 0, 1, 0, 0, 0, 0, 'SmartAI', 0.93, 1, 0),
(254994, 'Lost White Riding Ram', '', 0, 20, 20, 35, 0, 0, 1, 2000, 2000, 1, 512, 2048, 0, 1, 0, 0, 0, 0, 'SmartAI', 0.93, 1, 0)
ON DUPLICATE KEY UPDATE
`name` = VALUES(`name`), `subname` = VALUES(`subname`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`),
`maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `rank` = VALUES(`rank`),
`DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`), `unit_class` = VALUES(`unit_class`),
`unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `family` = VALUES(`family`), `type` = VALUES(`type`),
`type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`),
`AIName` = VALUES(`AIName`), `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`), `ExperienceModifier` = VALUES(`ExperienceModifier`);

-- Amalus uses the greater purple slime display.
DELETE FROM `creature_model_info` WHERE `DisplayID` = 39788;
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`) VALUES
(39788, 0.7, 2.25, 2, 0);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (254989, 254990, 254991, 254992, 254993, 254994, 254998, 764582, 764583, 764584, 764586, 991508, 991509, 991510, 991511);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(764586, 0, 26251, 1, 1),
(764582, 0, 22324, 1, 1),
(764583, 0, 11567, 1, 1),
(764584, 0, 10852, 1, 1),
(254998, 0, 39788, 1, 1),
(254989, 0, 22324, 1, 1),
(254990, 0, 11567, 1, 1),
(254991, 0, 10852, 1, 1),
(991508, 0, 53, 1, 1),
(991509, 0, 53, 1, 1),
(991510, 0, 53, 1, 1),
(991511, 0, 53, 1, 1),
(254992, 0, 2785, 1, 1),
(254993, 0, 2736, 1, 1),
(254994, 0, 2786, 1, 1);

DELETE FROM `creature_display_preset` WHERE `entry` IN (991508, 991509, 991510, 991511);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(991508, 53, 3, 0, 1, 0, 3, 3, 2, 0, 0, 39991, 0, 0, 10979, 13258, 13109, 15010, 11002, 0, 0, 0),
(991509, 53, 3, 0, 1, 0, 1, 4, 7, 6, 0, 0, 0, 45678, 0, 6647, 6648, 13467, 0, 0, 0, 0),
(991510, 53, 3, 0, 1, 2, 3, 6, 5, 3, 0, 0, 0, 45671, 0, 13180, 13297, 11015, 11209, 859, 0, 0),
(991511, 53, 3, 0, 1, 0, 4, 1, 1, 2, 0, 12928, 0, 45677, 0, 11208, 10784, 11071, 0, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (764582, 764583, 764584);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(764582, 1, 1907, 0, 0),
(764583, 1, 5301, 0, 0),
(764584, 1, 1897, 0, 0);

-- Krazzle sits in a Waycrest chair. The fallen company in the crypt stays prone.
DELETE FROM `creature_template_addon` WHERE `entry` IN (254989, 254990, 254991, 764582, 764583, 764584, 764586);
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`) VALUES
(764586, 5, 1),
(254989, 7, 1),
(254990, 7, 1),
(254991, 7, 1),
(764582, 0, 1),
(764583, 0, 1),
(764584, 0, 1);

-- The Icon comes from the ledge. Use the local ooze drops on Amalus.
DELETE FROM `creature_loot_template` WHERE `Entry` IN (254998, 764582, 764583, 764584);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(764582, 1, 1000126, 100, 0, 1, 0, 1, 1, 'Forest Troll - World Loot Level 26'),
(764582, 2592, 0, 33, 0, 1, 0, 1, 3, 'Forest Troll - Wool Cloth'),
(764583, 1, 1000126, 100, 0, 1, 0, 1, 1, 'Ogre Mercenary - World Loot Level 26'),
(764583, 2592, 0, 33, 0, 1, 0, 1, 3, 'Ogre Mercenary - Wool Cloth'),
(764584, 1, 1000126, 100, 0, 1, 0, 1, 1, 'Gnoll Mercenary - World Loot Level 26'),
(764584, 2592, 0, 33, 0, 1, 0, 1, 3, 'Gnoll Mercenary - Wool Cloth'),
(254998, 1, 1000028, 100, 0, 1, 0, 1, 1, 'Amalus - World Loot Level 28'),
(254998, 814, 0, 30, 0, 1, 0, 1, 1, 'Amalus - Flask of Oil'),
(254998, 3670, 0, 12, 0, 1, 0, 1, 2, 'Amalus - Large Slimy Bone'),
(254998, 3671, 0, 5, 0, 1, 0, 1, 2, 'Amalus - Lifeless Skull'),
(254998, 3674, 0, 10, 0, 1, 0, 1, 2, 'Amalus - Decomposed Boot'),
(254998, 3676, 0, 10, 0, 1, 0, 1, 2, 'Amalus - Slimy Ichor'),
(254998, 5529, 0, 12, 0, 1, 0, 1, 1, 'Amalus - Tomb Dust'),
(254998, 45005, 45005, 3, 0, 1, 0, 1, 1, 'Amalus - World drops');

DELETE FROM `creature` WHERE `guid` BETWEEN 12828000 AND 12828025;
INSERT INTO `creature` (`guid`, `id`, `map`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`) VALUES
(12828000, 764586, 0, 0, -2857.13, -2379.79, 37.324, 1.44, 180, 0, 0),
(12828001, 764582, 0, 1, -2857.4, -2373.22, 37.338, 3.93, 180, 0, 0),
(12828002, 764584, 0, 1, -2858.1, -2365.31, 37.364, 4.41, 180, 0, 0),
(12828003, 764584, 0, 1, -2863.65, -2358.1, 36.661, 3.31, 180, 0, 0),
(12828004, 764582, 0, 1, -2870.45, -2361.12, 36.218, 3.65, 180, 0, 0),
(12828005, 764583, 0, 1, -2867.29, -2380.27, 36.937, 1.95, 180, 0, 0),
(12828006, 764583, 0, 1, -2879.12, -2370.11, 36.168, 3.02, 180, 0, 0),
(12828007, 254998, 0, 0, -2817.57, -2236.15, -0.928, 3.2, 120, 0, 0),
(12828008, 254989, 0, 0, -2817.04, -2232.31, -0.928, 0.98, 180, 0, 0),
(12828009, 254990, 0, 0, -2822.13, -2227.05, -0.928, 2.43, 180, 0, 0),
(12828010, 254991, 0, 0, -2824.25, -2240.32, -0.928, 6.04, 180, 0, 0),
(12828011, 991508, 0, 0, -3627.659, -2749.037, 19.327, 2.1, 180, 0, 0),
(12828012, 991509, 0, 0, -3611.811, -2753.136, 19.335, 5.25, 180, 0, 0),
(12828013, 991510, 0, 0, -3637.841, -2766.074, 19.281, 4.35, 180, 0, 0),
(12828014, 991511, 0, 0, -3604.077, -2768.308, 19.28, 1.87, 180, 0, 0),
(12828015, 12373, 0, 0, -3624.792, -2747.994, 19.329, 2.52, 180, 0, 0),
(12828016, 12374, 0, 0, -3609.788, -2756.586, 19.325, 2.05, 180, 0, 0),
(12828017, 12373, 0, 0, -3606.397, -2760.395, 19.298, 2.45, 180, 0, 0),
(12828018, 12372, 0, 0, -3639.181, -2779.609, 19.169, 0.27, 180, 0, 0),
(12828019, 12374, 0, 0, -3641.858, -2773.065, 19.211, 5.64, 180, 0, 0),
(12828020, 12372, 0, 0, -3635.284, -2784.28, 19.178, 2.2, 180, 0, 0),
(12828021, 12372, 0, 0, -3618.475, -2767.474, 19.789, 3.71, 180, 0, 0),
(12828022, 12373, 0, 0, -3627.103, -2772.53, 19.789, 0.49, 180, 0, 0),
(12828023, 254992, 0, 0, -3804.79, -2940.36, 11.913, 1.2, 45, 3, 1),
(12828024, 254993, 0, 0, -3726.818, -2936.938, 12.088, 5.72, 45, 3, 1),
(12828025, 254994, 0, 0, -3759.567, -2873.67, 11.812, 3.98, 45, 3, 1);

DELETE FROM `creature_queststarter` WHERE `quest` IN (254074, 254075, 254076, 254077);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(764586, 254074),
(764586, 254075),
(991508, 254076),
(991508, 254077);

DELETE FROM `creature_questender` WHERE `quest` IN (254074, 254075, 254076, 254077);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(764586, 254074),
(764586, 254075),
(991508, 254076),
(991508, 254077);

-- Greetings from the player cache.
DELETE FROM `npc_text` WHERE `ID` IN (25569, 25570, 25571, 25572, 115693);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `lang0`, `Probability0`) VALUES
(25569, 'Aye, welcome tae Ram Ranch! We’ve got a right fine bunch o'' big, hearty rams ready tae carry ye all the way tae Menethil, back tae Loch Modan, or wherever yer heart takes ye!$B$BThese ain''t yer usual rams—strong, dependable, an’ built tae last. Whether ye’re after top-tier breedin’ stock or just need some extra muscle fer yer herd, they’ve got plenty o’ spirit. Come on down an’ have a look, ye’ll nae find a better catch anywhere else!', 'Aye, welcome tae Ram Ranch! We’ve got a right fine bunch o'' big, hearty rams ready tae carry ye all the way tae Menethil, back tae Loch Modan, or wherever yer heart takes ye!$B$BThese ain''t yer usual rams—strong, dependable, an’ built tae last. Whether ye’re after top-tier breedin’ stock or just need some extra muscle fer yer herd, they’ve got plenty o’ spirit. Come on down an’ have a look, ye’ll nae find a better catch anywhere else!', 0, 1),
(25570, 'Ey der laddie, I know it don''t look it, but this ''ere be some HARD work!', 'Ey der lassie, I know it don''t look it, but this ''ere be some HARD work!', 0, 1),
(25571, 'Ram Ranch really rocks!', 'Ram Ranch really rocks!', 0, 1),
(25572, 'Ranchers love big h- hrm... what was I sayin'' again?', 'Ranchers love big h- hrm... what was I sayin'' again?', 0, 1),
(115693, 'Listen up, ya meatbag! Krazzle''s Mercenary Emporium has the finest hired muscle this side of Azeroth! Need some brutes to bash heads? Got gold? Then we got a deal!$B$BThese boys ain''t cheap, but they''re worth every copper when you need someone''s face rearranged. Just don''t ask where they came from... company policy, ya know?$B$B<He snickers>$B$BTime is money, friend!', 'Listen up, ya meatbag! Krazzle''s Mercenary Emporium has the finest hired muscle this side of Azeroth! Need some brutes to bash heads? Got gold? Then we got a deal!$B$BThese boys ain''t cheap, but they''re worth every copper when you need someone''s face rearranged. Just don''t ask where they came from... company policy, ya know?$B$B<He snickers>$B$BTime is money, friend!', 0, 1);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (25569, 25570, 25571, 25572, 115693);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(25569, 25569),
(25570, 25570),
(25571, 25571),
(25572, 25572),
(115693, 115693);

DELETE FROM `creature_text` WHERE `CreatureID` IN (764586, 991508);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(764586, 0, 0, 'Gold solves everything... especially when it''s in my hands!', 12, 0, 100, 0, 0, 0, 0, 0, 'Krazzle Sparkplug'),
(991508, 0, 0, 'Oi there! Want to go fer a ride?', 12, 0, 100, 3, 0, 0, 0, 0, 'Dorin Embergrip');

INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `castBarCaption`, `size`, `Data0`, `Data1`, `Data8`)
VALUES
(518350, 5, 1048296, '', '', 1.0, 0, 0, 0),
(254687, 3, 1034276, 'Icon of Ironbeard', 'Looting', 2.0, 1689, 254687, 254074)
ON DUPLICATE KEY UPDATE
`type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `castBarCaption` = VALUES(`castBarCaption`),
`size` = VALUES(`size`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`), `Data8` = VALUES(`Data8`);

DELETE FROM `gameobject_template_addon` WHERE `entry` = 518350;
INSERT INTO `gameobject_template_addon` (`entry`, `flags`) VALUES
(518350, 16);

DELETE FROM `gameobject_loot_template` WHERE `Entry` = 254687;
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(254687, 354662, 0, 100, 1, 1, 0, 1, 1, 'Icon of Ironbeard');

DELETE FROM `gameobject` WHERE `guid` BETWEEN 12828000 AND 12828001;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(12828000, 518350, 0, -2857.11, -2379.64, 37.324, 1.44, 0, 0, 0.65938467, 0.75180573, 180, 255, 1),
(12828001, 254687, 0, -2813.88, -2234.01, -0.274, 3.02, 0, 0, 0.99815247, 0.06075888, 45, 255, 1);

-- The quest rope can only be used on a free ram.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0 AND `SourceEntry` = 355221 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `NegativeCondition`, `Comment`) VALUES
(17, 0, 355221, 0, 0, 9, 0, 254077, 0, 0, 'Lost Brown Ram - Rope Ram - quest is active'),
(17, 0, 355221, 0, 0, 31, 1, 3, 254992, 0, 'Lost Brown Ram - Rope Ram - target is a lost ram'),
(17, 0, 355221, 0, 0, 21, 1, 512, 0, 1, 'Lost Brown Ram - Rope Ram - ram has no wrangler'),
(17, 0, 355221, 0, 1, 9, 0, 254077, 0, 0, 'Lost Gray Ram - Rope Ram - quest is active'),
(17, 0, 355221, 0, 1, 31, 1, 3, 254993, 0, 'Lost Gray Ram - Rope Ram - target is a lost ram'),
(17, 0, 355221, 0, 1, 21, 1, 512, 0, 1, 'Lost Gray Ram - Rope Ram - ram has no wrangler'),
(17, 0, 355221, 0, 2, 9, 0, 254077, 0, 0, 'Lost White Riding Ram - Rope Ram - quest is active'),
(17, 0, 355221, 0, 2, 31, 1, 3, 254994, 0, 'Lost White Riding Ram - Rope Ram - target is a lost ram'),
(17, 0, 355221, 0, 2, 21, 1, 512, 0, 1, 'Lost White Riding Ram - Rope Ram - ram has no wrangler');

DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 355221 AND `spell_effect` = -355221 AND `type` = 1;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(355221, -355221, 1, 'Rope Ram - Remove the permanent dummy aura from the caster');

-- The ranch hand takes the reins on arrival. SmartAI handles group credit and despawn.
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` IN (254992, 254993, 254994, 254998, 764582, 764583, 764584, 764586, 991508));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(764586, 0, 0, 0, 10, 0, 100, 256, 1, 6, 120000, 120000, 1, 1, 0, 0, 0, 6500, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Krazzle Sparkplug - Welcome nearby players after a short delay'),
(991508, 0, 0, 0, 64, 0, 100, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dorin Embergrip - On gossip hello - Greet the player'),
(764584, 0, 0, 0, 0, 0, 100, 0, 600, 1400, 38000, 45000, 0, 11, 9128, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Gnoll Mercenary - In combat - Cast Battle Shout'),
(764582, 0, 0, 0, 0, 0, 100, 0, 2800, 4800, 17600, 22300, 0, 11, 6533, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Forest Troll - In combat - Cast Net'),
(764583, 0, 0, 0, 0, 0, 100, 0, 1700, 3600, 7400, 10400, 0, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Ogre Mercenary - In combat - Cast Strike'),
(254998, 0, 0, 0, 0, 0, 100, 0, 900, 2700, 11100, 14400, 0, 11, 15653, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Amalus - In combat - Cast Acid Spit'),
(254998, 0, 1, 0, 0, 0, 100, 0, 4800, 6100, 7200, 9000, 0, 11, 3322, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Amalus - In combat - Cast Rancid Blood'),
(254998, 0, 2, 0, 2, 0, 100, 1, 0, 50, 0, 0, 0, 11, 3335, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Amalus - At half health - Cast Dark Sludge'),
(254992, 0, 0, 0, 8, 0, 100, 1, 355221, 0, 0, 0, 0, 29, 1, 130, 991508, 254992, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Lost Brown Ram - On Rope Ram - Follow the wrangler and credit on reaching Dorin'),
(254993, 0, 0, 0, 8, 0, 100, 1, 355221, 0, 0, 0, 0, 29, 1, 180, 991508, 254993, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Lost Gray Ram - On Rope Ram - Follow the wrangler and credit on reaching Dorin'),
(254994, 0, 0, 0, 8, 0, 100, 1, 355221, 0, 0, 0, 0, 29, 1, 230, 991508, 254994, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Lost White Riding Ram - On Rope Ram - Follow the wrangler and credit on reaching Dorin');
