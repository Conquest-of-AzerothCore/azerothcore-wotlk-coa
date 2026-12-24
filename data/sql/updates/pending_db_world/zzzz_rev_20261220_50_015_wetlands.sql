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

-- Wetlands - Burndural and Zulumar, map 0. The ranch breadcrumb uses Dorin from rev_20261218_100_wetlands.

-- Helbrek offers Brothers in Ale. Preserve his innkeeper, gossip and vendor services.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 2 WHERE `entry` = 1464 AND `npcflag` = 66177;

DELETE FROM `creature_queststarter` WHERE `quest` IN (255011, 255012, 255013, 255014, 255015, 255016, 255017, 255018, 255019, 255030, 255031, 255032, 255033);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(1464, 255030),
(991508, 255031),
(255247, 255011),
(255245, 255012),
(255246, 255013),
(255293, 255032),
(255294, 255033),
(255245, 255014),
(255245, 255015),
(255248, 255016),
(255248, 255017),
(255248, 255018),
(255248, 255019);

DELETE FROM `creature_questender` WHERE `quest` IN (255011, 255012, 255013, 255014, 255015, 255016, 255017, 255018, 255019, 255030, 255031, 255032, 255033);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(255293, 255030),
(255246, 255031),
(255247, 255011),
(255245, 255012),
(255246, 255013),
(255293, 255032),
(255294, 255033),
(255245, 255014),
(255248, 255015),
(255248, 255016),
(255248, 255017),
(255248, 255018),
(255248, 255019);

-- Three fallen dwarves, one trapped baker and his later appearance in the refuge.
-- The Enslaved Whelps are not tameable while linked to handlers.
INSERT INTO `creature_template` (`entry`, `KillCredit1`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `family`, `type`, `type_flags`, `lootid`, `skinloot`, `mingold`, `maxgold`, `AIName`, `HealthModifier`, `ManaModifier`, `ExperienceModifier`)
VALUES
(255244, 0, 'Burndural Guard', '', 0, 30, 30, 57, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, 0, 'SmartAI', 2.024, 1.0, 0),
(255277, 0, 'Wounded Burndural Guard', '', 0, 30, 30, 55, 0, 0, 1, 2000, 2000, 1, 768, 2048, 0, 7, 0, 0, 0, 0, 0, 'SmartAI', 2.024, 1.0, 0),
(255286, 0, 'Burndural Civillian', '', 58263, 25, 25, 55, 1, 0, 1, 2000, 2000, 1, 768, 2048, 0, 7, 0, 0, 0, 0, 0, '', 2.024, 1.0, 0),
(255245, 0, 'Guard Captain Naimas', '', 58256, 30, 30, 55, 3, 0, 1, 2000, 2000, 1, 512, 2048, 0, 7, 0, 0, 0, 0, 0, '', 2.024, 1.0, 0),
(255247, 0, 'Telle Redtask', 'Field Medic', 58255, 30, 30, 55, 3, 0, 1, 2000, 2000, 2, 512, 2048, 0, 7, 0, 0, 0, 0, 0, 'SmartAI', 2.024, 1.0, 0),
(255246, 0, 'Huntsman Ukourn', '', 58257, 30, 30, 55, 3, 0, 1, 2000, 2000, 1, 512, 2048, 0, 7, 0, 0, 0, 0, 0, '', 2.024, 1.0, 0),
(255293, 0, 'Innkeeper Arnith', 'Innkeeper', 58261, 30, 30, 55, 131, 0, 1, 2000, 2000, 1, 512, 2048, 0, 7, 0, 0, 0, 0, 0, '', 1.072, 1.0, 0),
(255248, 0, 'Aelir', '', 58258, 30, 30, 55, 3, 0, 1, 2000, 2000, 2, 512, 2048, 0, 7, 0, 0, 0, 0, 0, 'SmartAI', 2.024, 1.0, 0),
(255294, 0, 'Urgil Coarsemane', 'Baker', 58262, 25, 25, 55, 131, 0, 1, 2000, 2000, 1, 768, 2048, 0, 7, 134217728, 0, 0, 0, 0, '', 1.66, 1.0, 0),
(255249, 0, 'Manvive Steelforce', 'Blacksmithing Trainer', 58251, 25, 25, 55, 1, 0, 1, 2000, 2000, 1, 768, 2048, 0, 7, 128, 0, 0, 0, 0, 'SmartAI', 1.66, 1.0, 0),
(255250, 0, 'Thynnon Goodpeak', 'General Goods', 58252, 25, 25, 55, 1, 0, 1, 2000, 2000, 1, 768, 2048, 0, 7, 128, 0, 0, 0, 0, 'SmartAI', 1.66, 1.0, 0),
(255251, 0, 'Khogarm Deepbear', 'Cooking Trainer', 58253, 25, 25, 55, 1, 0, 1, 2000, 2000, 1, 768, 2048, 0, 7, 128, 0, 0, 0, 0, 'SmartAI', 1.66, 1.0, 0),
(255252, 0, 'Urgil Coarsemane', 'Baker', 58254, 25, 25, 55, 1, 0, 1, 2000, 2000, 1, 768, 2048, 0, 7, 0, 0, 0, 0, 0, 'SmartAI', 1.66, 1.0, 0),
(255238, 0, 'Dragonmaw Berserker', '', 0, 26, 26, 62, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 255238, 0, 48, 157, 'SmartAI', 1.25, 1.0, 1),
(255289, 255238, 'Dragonmaw Berserker', '', 0, 26, 26, 62, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 255289, 0, 48, 157, 'SmartAI', 1.25, 1.0, 1),
(255239, 255238, 'Dragonmaw Legionnaire', '', 0, 26, 26, 62, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 255239, 0, 48, 157, 'SmartAI', 1.05, 1.0, 1),
(255290, 255238, 'Dragonmaw Legionnaire', '', 0, 26, 26, 62, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 255290, 0, 48, 157, 'SmartAI', 1.05, 1.0, 1),
(255240, 255238, 'Dragonmaw Shadowweaver', '', 0, 27, 27, 62, 0, 0, 0.95, 2000, 2000, 2, 0, 2048, 0, 7, 0, 255240, 0, 48, 157, 'SmartAI', 1.05, 1.2, 1),
(255291, 255238, 'Dragonmaw Shadowweaver', '', 0, 27, 27, 62, 0, 0, 0.95, 2000, 2000, 2, 0, 2048, 0, 7, 0, 255291, 0, 48, 157, 'SmartAI', 1.05, 1.2, 1),
(255241, 0, 'Dragonmaw Deathscryer', '', 0, 28, 28, 62, 0, 0, 1, 2000, 2000, 2, 0, 2048, 0, 7, 0, 255241, 0, 48, 157, 'SmartAI', 1.05, 1.2, 1),
(255243, 0, 'Dragonmaw Handler', '', 0, 27, 27, 62, 0, 0, 0.95, 2000, 2000, 1, 0, 2048, 0, 7, 0, 255243, 0, 48, 157, 'SmartAI', 1.05, 1.0, 1),
(255275, 0, 'Enslaved Whelp', '', 0, 27, 27, 62, 0, 0, 0.7, 2000, 2000, 1, 0, 2048, 450, 2, 0, 0, 0, 0, 0, 'SmartAI', 0.51, 1.0, 0),
(255254, 0, 'Dragonmaw Warlord', '', 0, 29, 29, 62, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 255254, 0, 48, 157, 'SmartAI', 1.35, 1.0, 1),
(255255, 0, 'Dragonmaw Dark Shaman', '', 0, 28, 28, 62, 0, 0, 1, 2000, 2000, 2, 0, 2048, 0, 7, 0, 255255, 0, 48, 157, 'SmartAI', 1.05, 1.2, 1),
(255253, 0, 'Commander Amzust', '', 0, 28, 28, 62, 0, 0, 1.1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 255253, 0, 110, 341, 'SmartAI', 2.1, 1.0, 1),
(255256, 0, 'Dragonbreaker Konym', '', 0, 29, 29, 62, 0, 3, 0.89, 2000, 2000, 1, 0, 2048, 0, 7, 0, 255256, 0, 110, 341, 'SmartAI', 9.0, 1.0, 1),
(255272, 0, 'Lookout Ragtez', '', 0, 28, 28, 62, 0, 0, 1.1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 255272, 0, 110, 341, 'SmartAI', 2.1, 2.2, 1),
(255273, 0, 'Lookout Mosakk', '', 0, 28, 28, 62, 0, 0, 1.1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 255273, 0, 110, 341, 'SmartAI', 2.1, 2.2, 1),
(255274, 0, 'Lookout Grohki', '', 0, 29, 29, 62, 0, 0, 1.1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 255274, 0, 110, 341, 'SmartAI', 2.1, 1.0, 1),
(255278, 0, 'Red Drake', '', 0, 30, 30, 35, 0, 0, 1, 2000, 2000, 2, 33555202, 2048, 0, 7, 0, 0, 0, 0, 0, 'SmartAI', 2.024, 1.0, 0),
(255337, 0, 'Dragonmaw Boar', '', 0, 26, 26, 189, 0, 0, 1, 2000, 2000, 1, 0, 2048, 5, 1, 1, 255337, 100010, 0, 0, '', 1.1, 1.0, 1),
(255276, 0, 'Enslaved Whelp Freed', '', 0, 1, 1, 35, 0, 0, 1, 2000, 2000, 1, 33555202, 2048, 0, 7, 0, 0, 0, 0, 0, '', 1.0, 1.0, 0),
(1842901, 0, 'Fallen Dragonmaw Berserker', '', 0, 26, 26, 35, 0, 0, 1, 2000, 2000, 1, 33555202, 2048, 0, 7, 0, 0, 0, 0, 0, '', 1.25, 1.0, 0),
(1842902, 0, 'Fallen Dragonmaw Legionnaire', '', 0, 26, 26, 35, 0, 0, 1, 2000, 2000, 1, 33555202, 2048, 0, 7, 0, 0, 0, 0, 0, '', 1.05, 1.0, 0)
ON DUPLICATE KEY UPDATE
`KillCredit1` = VALUES(`KillCredit1`), `name` = VALUES(`name`), `subname` = VALUES(`subname`), `gossip_menu_id` = VALUES(`gossip_menu_id`),
`minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`),
`rank` = VALUES(`rank`), `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`),
`unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `family` = VALUES(`family`),
`type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `skinloot` = VALUES(`skinloot`),
`mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`), `AIName` = VALUES(`AIName`), `HealthModifier` = VALUES(`HealthModifier`),
`ManaModifier` = VALUES(`ManaModifier`), `ExperienceModifier` = VALUES(`ExperienceModifier`);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (255238, 255239, 255240, 255241, 255243, 255244, 255245, 255246, 255247, 255248, 255249, 255250, 255251, 255252, 255253, 255254, 255255, 255256, 255272, 255273, 255274, 255275, 255276, 255277, 255278, 255286, 255289, 255290, 255291, 255293, 255294, 255337, 1842901, 1842902);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(255244, 0, 53, 1, 1),
(255277, 0, 53, 1, 1),
(255286, 0, 54, 1, 0.5),
(255286, 1, 53, 1, 0.5),
(255245, 0, 53, 1, 1),
(255247, 0, 54, 1, 1),
(255246, 0, 53, 1, 1),
(255293, 0, 3479, 1, 1),
(255248, 0, 53, 1, 1),
(255294, 0, 53, 1, 1),
(255249, 0, 54, 1, 1),
(255250, 0, 54, 1, 1),
(255251, 0, 53, 1, 1),
(255252, 0, 53, 1, 1),
(255238, 0, 51, 1, 0.5),
(255238, 1, 52, 1, 0.5),
(255289, 0, 51, 1, 0.5),
(255289, 1, 52, 1, 0.5),
(255239, 0, 52, 1, 0.5),
(255239, 1, 51, 1, 0.5),
(255290, 0, 51, 1, 0.5),
(255290, 1, 52, 1, 0.5),
(255240, 0, 51, 1, 0.5),
(255240, 1, 52, 1, 0.5),
(255291, 0, 51, 1, 0.5),
(255291, 1, 52, 1, 0.5),
(255241, 0, 51, 1, 1),
(255243, 0, 51, 1, 1),
(255275, 0, 9583, 1, 1),
(255254, 0, 51, 1, 1),
(255255, 0, 52, 1, 1),
(255253, 0, 51, 1, 1),
(255256, 0, 52, 1, 1),
(255272, 0, 51, 1, 1),
(255273, 0, 51, 1, 1),
(255274, 0, 51, 1, 1),
(255278, 0, 12821, 1, 1),
(255337, 0, 381, 1, 1),
(255276, 0, 11686, 1, 1),
(1842901, 0, 51, 1, 1),
(1842902, 0, 51, 1, 1);

-- Stock Ironforge and Wetlands Dragonmaw clothing, varied where a custom display is missing.
DELETE FROM `creature_display_preset` WHERE `entry` IN (255238, 255239, 255240, 255241, 255243, 255244, 255245, 255246, 255247, 255248, 255249, 255250, 255251, 255252, 255253, 255254, 255255, 255256, 255272, 255273, 255274, 255277, 255286, 255289, 255290, 255291, 255294, 1842901, 1842902);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(255244, 53, 3, 0, 1, 0, 1, 0, 6, 4, 0, 12031, 6627, 7500, 9927, 3707, 3672, 3709, 0, 5314, 0, 0),
(255277, 53, 3, 0, 1, 0, 1, 1, 7, 5, 0, 0, 6627, 7500, 9927, 3707, 3672, 3709, 0, 5314, 0, 0),
(255286, 54, 3, 1, 1, 0, 3, 2, 2, 0, 0, 0, 0, 7889, 13429, 11208, 10784, 11071, 0, 0, 0, 0),
(255286, 53, 3, 0, 1, 1, 6, 2, 3, 7, 0, 0, 0, 45671, 0, 6647, 6648, 13467, 0, 0, 0, 0),
(255245, 53, 3, 0, 1, 0, 1, 0, 1, 7, 0, 0, 6627, 0, 3516, 5149, 5640, 5641, 0, 5642, 0, 0),
(255247, 54, 3, 1, 2, 0, 3, 3, 16, 0, 0, 0, 6627, 7889, 9927, 3707, 3672, 3709, 3520, 5314, 0, 0),
(255246, 53, 3, 0, 1, 0, 0, 0, 14, 0, 0, 12038, 0, 0, 3516, 3517, 3609, 3519, 3520, 3521, 21952, 0),
(255248, 53, 3, 0, 2, 3, 0, 6, 16, 3, 0, 0, 10558, 0, 9679, 13416, 3333, 2370, 0, 10567, 11916, 0),
(255294, 53, 3, 0, 1, 2, 4, 4, 1, 7, 0, 0, 0, 45677, 0, 11208, 10784, 11071, 0, 0, 0, 0),
(255249, 54, 3, 1, 1, 1, 5, 4, 5, 0, 0, 0, 0, 7889, 24528, 1292, 1037, 4252, 0, 4254, 0, 0),
(255250, 54, 3, 1, 1, 2, 2, 2, 3, 0, 0, 0, 0, 45671, 0, 13289, 10784, 11071, 0, 0, 0, 0),
(255251, 53, 3, 0, 1, 0, 3, 0, 5, 5, 0, 0, 0, 7889, 24528, 13289, 13297, 11015, 0, 0, 0, 0),
(255252, 53, 3, 0, 1, 2, 4, 4, 1, 7, 0, 0, 0, 45677, 0, 11208, 10784, 11071, 0, 0, 0, 0),
(255238, 51, 2, 0, 1, 1, 3, 2, 0, 2, 0, 0, 146029, 0, 10265, 150512, 152493, 154683, 0, 157134, 0, 0),
(255238, 52, 2, 1, 1, 1, 4, 2, 0, 0, 0, 0, 146029, 0, 9272, 150516, 152497, 154687, 0, 157138, 0, 0),
(255289, 51, 2, 0, 1, 2, 0, 0, 5, 1, 0, 0, 146029, 0, 9272, 150516, 152497, 154687, 0, 157138, 0, 0),
(255289, 52, 2, 1, 1, 1, 4, 2, 0, 0, 0, 0, 146029, 0, 9272, 150516, 152497, 154687, 0, 157138, 0, 0),
(255239, 52, 2, 1, 1, 1, 2, 1, 0, 0, 0, 0, 0, 147460, 148762, 0, 152500, 154690, 0, 157140, 0, 0),
(255239, 51, 2, 0, 1, 1, 4, 3, 2, 2, 0, 0, 12412, 147460, 148762, 0, 152500, 154690, 0, 157140, 0, 0),
(255290, 51, 2, 0, 1, 1, 4, 3, 2, 2, 0, 0, 12412, 147460, 148762, 0, 152500, 154690, 0, 157140, 0, 0),
(255290, 52, 2, 1, 1, 1, 2, 1, 0, 0, 0, 0, 0, 147460, 148762, 0, 152500, 154690, 0, 157140, 0, 0),
(255240, 51, 2, 0, 2, 1, 6, 2, 0, 0, 0, 0, 14752, 147462, 148764, 0, 152502, 154692, 0, 157142, 0, 0),
(255240, 52, 2, 1, 2, 1, 3, 4, 3, 0, 0, 0, 0, 147462, 148764, 0, 152502, 154692, 0, 157142, 0, 0),
(255291, 51, 2, 0, 2, 1, 6, 2, 0, 0, 0, 0, 0, 147462, 148764, 0, 152502, 154692, 0, 157142, 0, 0),
(255291, 52, 2, 1, 2, 1, 3, 4, 3, 0, 0, 0, 0, 147462, 148764, 0, 152502, 154692, 0, 157142, 0, 0),
(255241, 51, 2, 0, 2, 2, 0, 5, 1, 3, 0, 0, 14752, 147459, 148761, 150518, 152499, 154689, 0, 0, 0, 0),
(255243, 51, 2, 0, 1, 2, 6, 3, 0, 9, 0, 0, 0, 0, 9272, 150516, 152497, 154687, 0, 157138, 0, 0),
(255254, 51, 2, 0, 1, 2, 4, 0, 1, 3, 0, 0, 14417, 147455, 22143, 150516, 22144, 22959, 0, 13089, 0, 0),
(255255, 52, 2, 1, 2, 1, 2, 4, 1, 0, 0, 0, 23993, 147459, 148761, 150518, 152499, 154689, 0, 0, 0, 0),
(255253, 51, 2, 0, 1, 2, 3, 1, 0, 2, 0, 12414, 14417, 0, 9272, 150516, 152497, 154687, 0, 157138, 0, 0),
(255256, 52, 2, 1, 1, 2, 3, 6, 0, 0, 0, 0, 24469, 0, 24466, 24464, 24468, 24470, 0, 24467, 0, 0),
(255272, 51, 2, 0, 1, 2, 0, 2, 0, 9, 0, 0, 22145, 13764, 148763, 150519, 152501, 154691, 0, 157141, 0, 0),
(255273, 51, 2, 0, 1, 1, 5, 2, 0, 9, 0, 145105, 22145, 13764, 22143, 150519, 152501, 154691, 0, 157141, 0, 0),
(255274, 51, 2, 0, 1, 1, 7, 4, 0, 3, 0, 0, 22145, 13764, 22143, 150519, 22144, 154691, 0, 157141, 0, 0),
(1842901, 51, 2, 0, 1, 3, 4, 1, 0, 3, 0, 0, 146029, 0, 10265, 150512, 152493, 154683, 0, 157134, 0, 0),
(1842902, 51, 2, 0, 1, 4, 2, 1, 0, 1, 0, 0, 0, 147460, 148762, 0, 152500, 154690, 0, 157140, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (255238, 255239, 255240, 255241, 255243, 255244, 255245, 255246, 255247, 255249, 255251, 255253, 255254, 255255, 255256, 255272, 255273, 255274, 255277, 255289, 255290, 255291, 255293);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(255245, 1, 1909, 1909, 0),
(255247, 1, 5286, 0, 0),
(255244, 1, 5286, 1202, 2552),
(255277, 1, 5286, 0, 0),
(255246, 1, 2557, 0, 2552),
(255293, 1, 2705, 0, 0),
(255249, 1, 1903, 0, 0),
(255251, 1, 2827, 0, 0),
(255238, 1, 1909, 1909, 0),
(255289, 1, 1909, 1909, 0),
(255239, 1, 10898, 1985, 0),
(255290, 1, 10898, 1985, 0),
(255240, 1, 1908, 0, 0),
(255291, 1, 1908, 0, 0),
(255243, 1, 1901, 0, 0),
(255241, 1, 1907, 0, 0),
(255254, 1, 6687, 0, 0),
(255255, 1, 1908, 0, 0),
(255253, 1, 6975, 0, 0),
(255256, 1, 7717, 0, 0),
(255272, 1, 2147, 0, 5262),
(255273, 1, 1901, 0, 5262),
(255274, 1, 1896, 0, 5262);

-- Thynnon and two of the attackers lie smoldering beside the powder kegs.
DELETE FROM `creature_template_addon` WHERE `entry` IN (255238, 255239, 255240, 255241, 255243, 255244, 255245, 255246, 255247, 255249, 255250, 255251, 255252, 255253, 255254, 255255, 255256, 255272, 255273, 255274, 255277, 255289, 255290, 255291, 255293, 1842901, 1842902);
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`, `auras`) VALUES
(255238, 0, 1, ''),
(255239, 0, 1, ''),
(255240, 0, 1, ''),
(255241, 0, 1, ''),
(255243, 0, 1, ''),
(255244, 0, 1, ''),
(255245, 0, 1, ''),
(255246, 0, 2, ''),
(255247, 0, 1, ''),
(255249, 7, 1, ''),
(255250, 7, 1, '56118'),
(255251, 7, 1, ''),
(255252, 8, 1, ''),
(255253, 0, 1, ''),
(255254, 0, 1, ''),
(255255, 0, 1, ''),
(255256, 0, 1, ''),
(255272, 0, 1, ''),
(255273, 0, 1, ''),
(255274, 0, 1, ''),
(255277, 1, 1, ''),
(255289, 0, 1, ''),
(255290, 0, 1, ''),
(255291, 0, 1, ''),
(255293, 0, 1, ''),
(1842901, 7, 1, '56118'),
(1842902, 7, 1, '48454');

DELETE FROM `creature` WHERE `guid` BETWEEN 12829000 AND 12829116;
INSERT INTO `creature` (`guid`, `id`, `map`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`) VALUES
(12829000, 255245, 0, 1, -3868.56, -1816.61, 137.434, 1.45, 180, 0, 0),
(12829001, 255246, 0, 1, -3853.1, -1811.4, 143.846, 5.13, 180, 0, 0),
(12829002, 255247, 0, 1, -3877.02, -1805.79, 137.689, 3.83, 180, 0, 0),
(12829003, 255248, 0, 0, -3934.05, -1807.15, 149.062, 5.36158, 180, 0, 0),
(12829004, 255293, 0, 1, -3942.12, -1812.83, 156.562, 1.16, 180, 0, 0),
(12829005, 255294, 0, 0, -3938.04, -1815.68, 149.895, 1.06, 180, 0, 0),
(12829006, 255249, 0, 1, -3798.81, -1835.64, 146.294, 3.27, 180, 0, 0),
(12829007, 255250, 0, 0, -3935.91, -1884.37, 137.199, 5.24, 180, 0, 0),
(12829008, 255251, 0, 1, -3916.63, -1837.46, 134.634, 4.31, 180, 0, 0),
(12829009, 255252, 0, 0, -3905.42, -1915.65, 134.46, 3.9, 30, 0, 0),
(12829010, 255244, 0, 1, -3870.29, -1818.25, 137.364, 4.62, 180, 0, 0),
(12829011, 255244, 0, 1, -3866.88, -1819.42, 137.33, 4.97, 180, 0, 0),
(12829012, 255277, 0, 1, -3878.23, -1806.77, 137.543, 0.32, 180, 0, 0),
(12829013, 255277, 0, 1, -3874.28, -1805.15, 138.084, 3.34, 180, 0, 0),
(12829014, 255286, 0, 0, -3864.39, -1808.55, 138.545, 2.19, 180, 0, 0),
(12829015, 255286, 0, 0, -3863.32, -1806.37, 138.856, 4.17, 180, 0, 0),
(12829016, 255286, 0, 0, -3881.64, -1800.7, 138.068, 5.24, 180, 0, 0),
(12829017, 255244, 0, 1, -3861.964, -1803.796, 139.243, 4.62, 180, 0, 0),
(12829018, 255277, 0, 0, -3932.8125, -1808.7806, 149.813, 3.671, 180, 0, 0),
(12829019, 255253, 0, 1, -3875.25, -2103.07, 167.451, 1.91, 90, 0, 0),
(12829020, 255272, 0, 1, -3533.4, -2201.7, 189.062, 2.36, 90, 0, 0),
(12829021, 255273, 0, 1, -3708.86, -2208.09, 188.191, 1.86, 90, 0, 0),
(12829022, 255274, 0, 1, -3577.6, -2340.49, 224.766, 2.17, 90, 0, 0),
(12829023, 255256, 0, 1, -3939.25, -2278.69, 177.0, 5.29543452, 120, 0, 0),
(12829024, 255238, 0, 1, -3869.54, -1851.95, 137.063, 1.25, 90, 0, 0),
(12829025, 255238, 0, 1, -3842.157, -1867.22, 142.032, 2.38, 90, 2, 1),
(12829026, 255238, 0, 1, -3830.362, -1895.95, 139.858, 4.86, 90, 0, 0),
(12829027, 255238, 0, 1, -3855.18, -1895.17, 136.625, 1.07, 90, 0, 0),
(12829028, 255238, 0, 1, -3876.25, -1886.76, 137.249, 1.28, 90, 0, 0),
(12829029, 255238, 0, 1, -3903.22, -1896.13, 139.044, 4.31, 90, 3, 1),
(12829030, 255238, 0, 1, -3840.838, -1910.723, 139.349, 1.69, 90, 3, 1),
(12829031, 255238, 0, 1, -3861.74, -1941.425, 135.593, 2.83, 90, 4, 1),
(12829032, 255238, 0, 1, -3878.277, -1966.48, 137.389, 0.62, 90, 4, 1),
(12829033, 255238, 0, 1, -3861.42, -1987.38, 138.91, 1.81, 90, 0, 0),
(12829034, 255239, 0, 1, -3863.829, -1837.468, 137.442, 1.76, 90, 0, 0),
(12829035, 255239, 0, 1, -3864.06, -1854.43, 137.198, 1.64, 90, 0, 0),
(12829036, 255239, 0, 1, -3834.75, -1886.99, 138.955, 6.0, 90, 0, 0),
(12829037, 255239, 0, 1, -3844.95, -1892.43, 138.546, 0.48, 90, 0, 0),
(12829038, 255239, 0, 1, -3889.45, -1877.43, 137.703, 1.23, 90, 0, 0),
(12829039, 255239, 0, 1, -3875.15, -1906.88, 136.182, 1.0, 90, 0, 0),
(12829040, 255239, 0, 1, -3898.731, -1922.999, 140.352, 1.35, 90, 0, 0),
(12829041, 255239, 0, 1, -3870.307, -1942.519, 135.451, 1.8, 90, 3, 1),
(12829042, 255239, 0, 1, -3846.781, -1975.148, 138.718, 3.8, 90, 2, 1),
(12829043, 255239, 0, 1, -3865.903, -1982.046, 137.686, 1.31, 90, 0, 0),
(12829044, 255240, 0, 1, -3836.613, -1846.303, 150.394, 2.5, 90, 0, 0),
(12829045, 255240, 0, 1, -3855.48, -1872.589, 139.382, 1.09, 90, 0, 0),
(12829046, 255240, 0, 1, -3893.389, -1907.647, 138.395, 2.55, 90, 0, 0),
(12829047, 255240, 0, 1, -3845.25, -1918.17, 139.334, 1.81, 90, 0, 0),
(12829048, 255240, 0, 1, -3861.73, -1919.859, 136.777, 1.74, 90, 0, 0),
(12829049, 255240, 0, 1, -3875.52, -1955.797, 136.62, 1.17, 90, 2, 1),
(12829050, 255240, 0, 1, -3861.371, -1963.474, 136.644, 1.82, 90, 0, 0),
(12829051, 255240, 0, 1, -3896.512, -1931.297, 145.588, 1.04, 90, 0, 0),
(12829052, 255289, 0, 1, -3855.54, -2063.39, 158.466, 1.55, 90, 3, 1),
(12829053, 255289, 0, 1, -3866.431, -2021.927, 146.105, 0.94, 90, 0, 0),
(12829054, 255289, 0, 1, -3860.06, -2100.17, 167.503, 2.45, 90, 0, 0),
(12829055, 255289, 0, 1, -3666.82, -2254.42, 166.59, 5.22, 90, 2, 1),
(12829056, 255289, 0, 1, -3715.39, -2364.82, 166.93, 2.98, 90, 0, 0),
(12829057, 255290, 0, 1, -3860.114, -2035.677, 150.555, 1.09, 90, 0, 0),
(12829058, 255290, 0, 1, -3881.48, -2078.45, 166.088, 2.2, 90, 0, 0),
(12829059, 255290, 0, 1, -3842.04, -2105.63, 167.068, 5.16, 90, 0, 0),
(12829060, 255290, 0, 1, -3747.12, -2177.82, 166.369, 2.61, 90, 0, 0),
(12829061, 255290, 0, 1, -3612.853, -2174.589, 166.368, 3.75, 90, 0, 0),
(12829062, 255291, 0, 1, -3857.762, -2023.556, 147.212, 1.23, 90, 0, 0),
(12829063, 255291, 0, 1, -3847.909, -2091.694, 166.82, 5.18, 90, 0, 0),
(12829064, 255291, 0, 1, -3888.64, -2098.35, 166.978, 0.17, 90, 0, 0),
(12829065, 255291, 0, 1, -3663.433, -2181.577, 163.946, 1.42, 90, 0, 0),
(12829066, 255291, 0, 1, -3605.9, -2162.939, 166.067, 5.52, 90, 0, 0),
(12829067, 255254, 0, 1, -3709.28, -2238.44, 166.383, 2.85, 90, 2, 1),
(12829068, 255254, 0, 1, -3656.32, -2262.16, 166.573, 0.99, 90, 2, 1),
(12829069, 255254, 0, 1, -3732.869, -2332.564, 169.001, 1.34, 90, 3, 1),
(12829070, 255254, 0, 1, -3702.16, -2394.29, 166.372, 4.43, 90, 0, 0),
(12829071, 255254, 0, 1, -3599.264, -2325.767, 175.057, 5.24, 90, 3, 1),
(12829072, 255255, 0, 1, -3712.26, -2240.95, 166.21, 2.63, 90, 0, 0),
(12829073, 255255, 0, 1, -3638.49, -2253.38, 167.932, 0.87, 90, 0, 0),
(12829074, 255255, 0, 1, -3674.24, -2284.47, 168.78, 1.55, 90, 3, 1),
(12829075, 255255, 0, 1, -3724.41, -2313.24, 168.343, 2.52, 90, 0, 0),
(12829076, 255255, 0, 1, -3717.31, -2346.07, 166.585, 2.12, 90, 0, 0),
(12829077, 255255, 0, 1, -3699.76, -2398.56, 166.372, 4.04, 90, 0, 0),
(12829078, 255255, 0, 1, -3691.579, -2369.617, 167.794, 3.36, 90, 0, 0),
(12829079, 255255, 0, 1, -3641.781, -2352.737, 167.623, 3.95, 90, 0, 0),
(12829080, 255255, 0, 1, -3608.45, -2315.06, 174.873, 2.93, 90, 0, 0),
(12829081, 255255, 0, 1, -3583.608, -2183.886, 166.981, 2.73, 90, 0, 0),
(12829082, 255241, 0, 1, -3691.45, -2228.14, 166.377, 1.43, 90, 0, 0),
(12829083, 255241, 0, 1, -3721.99, -2255.42, 165.805, 5.1, 90, 0, 0),
(12829084, 255241, 0, 1, -3704.68, -2290.38, 166.681, 3.86, 90, 3, 1),
(12829085, 255241, 0, 1, -3736.713, -2305.616, 166.49, 2.05, 90, 0, 0),
(12829086, 255241, 0, 1, -3700.78, -2315.48, 166.372, 0.66, 90, 0, 0),
(12829087, 255241, 0, 1, -3673.12, -2308.489, 166.372, 5.45, 90, 0, 0),
(12829088, 255241, 0, 1, -3727.45, -2374.41, 167.475, 4.65, 90, 3, 1),
(12829089, 255241, 0, 1, -3664.411, -2343.956, 166.372, 3.95, 90, 0, 0),
(12829090, 255241, 0, 1, -3662.669, -2393.523, 168.75, 2.74, 90, 0, 0),
(12829091, 255241, 0, 1, -3621.458, -2266.78, 165.131, 1.58, 90, 0, 0),
(12829092, 255241, 0, 1, -3645.993, -2291.553, 166.68, 0.25, 90, 0, 0),
(12829093, 255241, 0, 1, -3674.0, -2269.0, 168.242, 4.07, 90, 0, 0),
(12829094, 255241, 0, 1, -3592.35, -2292.36, 171.762, 4.05, 90, 0, 0),
(12829095, 255337, 0, 0, -3690.6, -2330.32, 166.372, 2.11, 90, 0, 0),
(12829096, 255337, 0, 0, -3696.19, -2327.51, 166.372, 4.92, 90, 2, 1),
(12829097, 255337, 0, 0, -3700.48, -2336.06, 166.372, 3.49, 90, 0, 0),
(12829098, 255337, 0, 0, -3693.11, -2340.62, 166.372, 0.4, 90, 2, 1),
(12829099, 255243, 0, 1, -3692.82, -2261.47, 166.673, 1.22, 65, 0, 0),
(12829100, 255275, 0, 0, -3695.637, -2260.439, 166.364, 1.56, 60, 0, 0),
(12829101, 255243, 0, 1, -3719.32, -2287.47, 166.856, 2.96, 65, 0, 0),
(12829102, 255275, 0, 0, -3719.862, -2290.421, 166.892, 3.3, 60, 0, 0),
(12829103, 255243, 0, 1, -3668.746, -2237.761, 166.915, 1.19, 65, 0, 0),
(12829104, 255275, 0, 0, -3671.531, -2236.646, 166.866, 1.53, 60, 0, 0),
(12829105, 255243, 0, 1, -3728.38, -2355.17, 168.0, 0.19, 65, 0, 0),
(12829106, 255275, 0, 0, -3728.947, -2352.224, 168.193, 0.53, 60, 0, 0),
(12829107, 255243, 0, 1, -3694.186, -2387.614, 166.372, 4.28, 65, 0, 0),
(12829108, 255275, 0, 0, -3691.462, -2388.871, 166.372, 4.62, 60, 0, 0),
(12829109, 255243, 0, 1, -3651.255, -2321.477, 167.82, 3.63, 65, 0, 0),
(12829110, 255275, 0, 0, -3649.847, -2324.126, 168.569, 3.97, 60, 0, 0),
(12829111, 255243, 0, 1, -3620.93, -2294.23, 170.189, 3.25, 65, 0, 0),
(12829112, 255275, 0, 0, -3620.605, -2297.212, 170.762, 3.59, 60, 0, 0),
(12829113, 255243, 0, 1, -3589.578, -2313.098, 173.911, 1.65, 65, 0, 0),
(12829114, 255275, 0, 0, -3592.569, -2313.335, 173.601, 1.99, 60, 0, 0),
(12829115, 1842901, 0, 0, -3933.67, -1886.28, 137.199, 0.28, 180, 0, 0),
(12829116, 1842902, 0, 0, -3936.88, -1887.24, 137.199, 4.65, 180, 0, 0);

-- Aelir's patient lies on the existing inn bed. The two guards with Telle stay seated.
DELETE FROM `creature_addon` WHERE `guid` = 12829018;
INSERT INTO `creature_addon` (`guid`, `bytes1`, `bytes2`, `auras`) VALUES
(12829018, 3, 0, '');

-- Each handler and captive defend one another. No formation movement while guarding the pen.
DELETE FROM `creature_formations` WHERE `leaderGUID` IN (12829099, 12829101, 12829103, 12829105, 12829107, 12829109, 12829111, 12829113);
INSERT INTO `creature_formations` (`leaderGUID`, `memberGUID`, `dist`, `angle`, `groupAI`) VALUES
(12829099, 12829099, 0, 0, 3),
(12829099, 12829100, 0, 0, 3),
(12829101, 12829101, 0, 0, 3),
(12829101, 12829102, 0, 0, 3),
(12829103, 12829103, 0, 0, 3),
(12829103, 12829104, 0, 0, 3),
(12829105, 12829105, 0, 0, 3),
(12829105, 12829106, 0, 0, 3),
(12829107, 12829107, 0, 0, 3),
(12829107, 12829108, 0, 0, 3),
(12829109, 12829109, 0, 0, 3),
(12829109, 12829110, 0, 0, 3),
(12829111, 12829111, 0, 0, 3),
(12829111, 12829112, 0, 0, 3),
(12829113, 12829113, 0, 0, 3),
(12829113, 12829114, 0, 0, 3);

-- Ordinary loot stays separate from the rescue and object objectives.
DELETE FROM `creature_loot_template` WHERE `Entry` IN (255238, 255239, 255240, 255241, 255243, 255253, 255254, 255255, 255256, 255272, 255273, 255274, 255289, 255290, 255291, 255337);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(255238, 1, 1000126, 100, 0, 1, 0, 1, 1, 'Dragonmaw Berserker - World Loot Level 26'),
(255238, 2592, 0, 33, 0, 1, 0, 1, 3, 'Dragonmaw Berserker - Wool Cloth'),
(255238, 4306, 0, 14, 0, 1, 0, 1, 2, 'Dragonmaw Berserker - Silk Cloth'),
(255239, 1, 1000126, 100, 0, 1, 0, 1, 1, 'Dragonmaw Legionnaire - World Loot Level 26'),
(255239, 2592, 0, 33, 0, 1, 0, 1, 3, 'Dragonmaw Legionnaire - Wool Cloth'),
(255239, 4306, 0, 14, 0, 1, 0, 1, 2, 'Dragonmaw Legionnaire - Silk Cloth'),
(255240, 1, 1000127, 100, 0, 1, 0, 1, 1, 'Dragonmaw Shadowweaver - World Loot Level 27'),
(255240, 2592, 0, 33, 0, 1, 0, 1, 3, 'Dragonmaw Shadowweaver - Wool Cloth'),
(255240, 4306, 0, 14, 0, 1, 0, 1, 2, 'Dragonmaw Shadowweaver - Silk Cloth'),
(255289, 1, 1000126, 100, 0, 1, 0, 1, 1, 'Dragonmaw Berserker - World Loot Level 26'),
(255289, 2592, 0, 33, 0, 1, 0, 1, 3, 'Dragonmaw Berserker - Wool Cloth'),
(255289, 4306, 0, 14, 0, 1, 0, 1, 2, 'Dragonmaw Berserker - Silk Cloth'),
(255290, 1, 1000126, 100, 0, 1, 0, 1, 1, 'Dragonmaw Legionnaire - World Loot Level 26'),
(255290, 2592, 0, 33, 0, 1, 0, 1, 3, 'Dragonmaw Legionnaire - Wool Cloth'),
(255290, 4306, 0, 14, 0, 1, 0, 1, 2, 'Dragonmaw Legionnaire - Silk Cloth'),
(255291, 1, 1000127, 100, 0, 1, 0, 1, 1, 'Dragonmaw Shadowweaver - World Loot Level 27'),
(255291, 2592, 0, 33, 0, 1, 0, 1, 3, 'Dragonmaw Shadowweaver - Wool Cloth'),
(255291, 4306, 0, 14, 0, 1, 0, 1, 2, 'Dragonmaw Shadowweaver - Silk Cloth'),
(255241, 1, 1000128, 100, 0, 1, 0, 1, 1, 'Dragonmaw Deathscryer - World Loot Level 28'),
(255241, 2592, 0, 33, 0, 1, 0, 1, 3, 'Dragonmaw Deathscryer - Wool Cloth'),
(255241, 4306, 0, 25, 0, 1, 0, 1, 2, 'Dragonmaw Deathscryer - Silk Cloth'),
(255243, 1, 1000127, 100, 0, 1, 0, 1, 1, 'Dragonmaw Handler - World Loot Level 27'),
(255243, 2592, 0, 33, 0, 1, 0, 1, 3, 'Dragonmaw Handler - Wool Cloth'),
(255243, 4306, 0, 14, 0, 1, 0, 1, 2, 'Dragonmaw Handler - Silk Cloth'),
(255254, 1, 1000129, 100, 0, 1, 0, 1, 1, 'Dragonmaw Warlord - World Loot Level 29'),
(255254, 2592, 0, 33, 0, 1, 0, 1, 3, 'Dragonmaw Warlord - Wool Cloth'),
(255254, 4306, 0, 25, 0, 1, 0, 1, 2, 'Dragonmaw Warlord - Silk Cloth'),
(255255, 1, 1000128, 100, 0, 1, 0, 1, 1, 'Dragonmaw Dark Shaman - World Loot Level 28'),
(255255, 2592, 0, 33, 0, 1, 0, 1, 3, 'Dragonmaw Dark Shaman - Wool Cloth'),
(255255, 4306, 0, 25, 0, 1, 0, 1, 2, 'Dragonmaw Dark Shaman - Silk Cloth'),
(255256, 1, 1000129, 100, 0, 1, 0, 1, 1, 'Dragonbreaker Konym - World Loot Level 29'),
(255256, 2592, 0, 33, 0, 1, 0, 1, 3, 'Dragonbreaker Konym - Wool Cloth'),
(255256, 4306, 0, 25, 0, 1, 0, 1, 2, 'Dragonbreaker Konym - Silk Cloth'),
(255253, 1, 1000128, 100, 0, 1, 0, 1, 1, 'Commander Amzust - World Loot Level 28'),
(255253, 2592, 0, 33, 0, 1, 0, 1, 3, 'Commander Amzust - Wool Cloth'),
(255253, 4306, 0, 25, 0, 1, 0, 1, 2, 'Commander Amzust - Silk Cloth'),
(255272, 1, 1000128, 100, 0, 1, 0, 1, 1, 'Lookout Ragtez - World Loot Level 28'),
(255272, 2592, 0, 33, 0, 1, 0, 1, 3, 'Lookout Ragtez - Wool Cloth'),
(255272, 4306, 0, 25, 0, 1, 0, 1, 2, 'Lookout Ragtez - Silk Cloth'),
(255273, 1, 1000128, 100, 0, 1, 0, 1, 1, 'Lookout Mosakk - World Loot Level 28'),
(255273, 2592, 0, 33, 0, 1, 0, 1, 3, 'Lookout Mosakk - Wool Cloth'),
(255273, 4306, 0, 25, 0, 1, 0, 1, 2, 'Lookout Mosakk - Silk Cloth'),
(255274, 1, 1000129, 100, 0, 1, 0, 1, 1, 'Lookout Grohki - World Loot Level 29'),
(255274, 2592, 0, 33, 0, 1, 0, 1, 3, 'Lookout Grohki - Wool Cloth'),
(255274, 4306, 0, 25, 0, 1, 0, 1, 2, 'Lookout Grohki - Silk Cloth'),
(255337, 1, 1000026, 100, 0, 1, 0, 1, 1, 'Dragonmaw Boar - World Loot Level 26'),
(255337, 769, 0, 80, 0, 1, 0, 1, 1, 'Dragonmaw Boar - Chunk of Boar Meat'),
(255337, 771, 0, 30, 0, 1, 0, 1, 1, 'Dragonmaw Boar - Chipped Boar Tusk'),
(255337, 3171, 0, 45, 0, 1, 0, 1, 1, 'Dragonmaw Boar - Broken Boar Tusk');

-- Recovered English greetings and the three different death scenes in the player cache.
DELETE FROM `npc_text` WHERE `ID` IN (58251, 58252, 58253, 58254, 58255, 58256, 58257, 58258, 58259, 58261, 58262, 58263);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `lang0`, `Probability0`, `text1_0`, `text1_1`, `lang1`, `Probability1`) VALUES
(58251, '<The dwarf''s body bears numerous wounds, it seems she fought to her last breath defending the armory.>', '<The dwarf''s body bears numerous wounds, it seems she fought to her last breath defending the armory.>', 0, 1, '', '', 0, 0),
(58252, '<The dwarf''s body, as well as those of the orcs around her, are all badly burnt. It seems like she used some of the nearby explosives to go out with a bang.>', '<The dwarf''s body, as well as those of the orcs around her, are all badly burnt. It seems like she used some of the nearby explosives to go out with a bang.>', 0, 1, '', '', 0, 0),
(58253, '<This poor dwarf is lined up next to the table full of meat. You''d rather not think about what the orcs meant to do with him.>', '<This poor dwarf is lined up next to the table full of meat. You''d rather not think about what the orcs meant to do with him.>', 0, 1, '', '', 0, 0),
(58254, 'Ya...ya couldn''t have better timin'', friend. Thought I was a goner!$B$BI managed ta hide down here for a while, but they finally found me right ''fore ya showed up.$B$B...Look, I ain''t a coward, but I''m no fighter either! I just didn''t wanna die!', 'Ya...ya couldn''t have better timin'', friend. Thought I was a goner!$B$BI managed ta hide down here for a while, but they finally found me right ''fore ya showed up.$B$B...Look, I ain''t a coward, but I''m no fighter either! I just didn''t wanna die!', 0, 1, '', '', 0, 0),
(58255, 'Wish I could get out there an'' show these orcs me axe, but turns out there ain''t many o'' us who know first aid, so I''m better off back here.', 'Wish I could get out there an'' show these orcs me axe, but turns out there ain''t many o'' us who know first aid, so I''m better off back here.', 0, 1, '', '', 0, 0),
(58256, 'These orcs ain''t lettin'' up, but neither are we!', 'These orcs ain''t lettin'' up, but neither are we!', 0, 1, '', '', 0, 0),
(58257, 'Huntin'' orcs ain''t that different from huntin'' wild boar. ''Cept the boar tastes much better! ', 'Huntin'' orcs ain''t that different from huntin'' wild boar. ''Cept the boar tastes much better! ', 0, 1, '', '', 0, 0),
(58258, 'The Dragonmaw have caused great suffering to many, and I will aid any who call them an enemy.', 'The Dragonmaw have caused great suffering to many, and I will aid any who call them an enemy.', 0, 1, '', '', 0, 0),
(58259, 'I was a prisoner of them, as was my mother, and many of my brothers and sisters. The rest is a long story for a more peaceful time, so let us leave it at that for now. There is much for us to do.', 'I was a prisoner of them, as was my mother, and many of my brothers and sisters. The rest is a long story for a more peaceful time, so let us leave it at that for now. There is much for us to do.', 0, 1, '', '', 0, 0),
(58261, 'The orcs got to me inn, so ''fraid I don''t have much ta offer right now, but I''m in charge o'' handin'' out rations for now til things go back ta normal.', 'The orcs got to me inn, so ''fraid I don''t have much ta offer right now, but I''m in charge o'' handin'' out rations for now til things go back ta normal.', 7, 1, '', '', 0, 0),
(58262, 'That dwarf in red says I''m alright, just a few cuts, nothin'' a hearty meal won''t fix.$B$B...Kinda glad, seein'' he''s healin'' with fire.', 'That dwarf in red says I''m alright, just a few cuts, nothin'' a hearty meal won''t fix.$B$B...Kinda glad, seein'' he''s healin'' with fire.', 7, 1, '', '', 0, 0),
(58263, 'Used ta be a peaceful farmin'' town here, now the only thing keepin'' me from the battlefield is lack o'' weapons.', 'Used ta be a peaceful farmin'' town here, now the only thing keepin'' me from the battlefield is lack o'' weapons.', 0, 0.5, 'I keep thinkin'' I should pack me bags and run ta Ironforge, but I can''t bring meself ta leave while me brothers and sisters are still fightin''.', 'I keep thinkin'' I should pack me bags and run ta Ironforge, but I can''t bring meself ta leave while me brothers and sisters are still fightin''.', 0, 0.5);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (58251, 58252, 58253, 58254, 58255, 58256, 58257, 58258, 58259, 58261, 58262, 58263);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(58251, 58251),
(58252, 58252),
(58253, 58253),
(58254, 58254),
(58255, 58255),
(58256, 58256),
(58257, 58257),
(58258, 58258),
(58259, 58259),
(58261, 58261),
(58262, 58262),
(58263, 58263);

-- Short prompt connecting the two surviving Aelir replies. Use the Menethil vendor prompt for the rations.
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (58258, 58261, 58262);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`) VALUES
(58258, 0, 0, 'How do you know the Dragonmaw, Aelir?', 0, 1, 1, 58259),
(58261, 0, 1, 'Let me browse your goods.', 8097, 3, 128, 0),
(58262, 0, 1, 'Let me browse your goods.', 8097, 3, 128, 0);

-- Exiles records 17 items for Arnith and two breads for Urgil. Match local food restocking at Helbrek.
DELETE FROM `npc_vendor` WHERE `entry` IN (255293, 255294);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(255293, 0, 6948, 0, 0, 0),
(255293, 1, 772061, 10, 3600, 0),
(255293, 2, 772062, 10, 3600, 0),
(255293, 3, 772063, 10, 3600, 0),
(255293, 4, 772064, 10, 3600, 0),
(255293, 5, 772065, 10, 3600, 0),
(255293, 6, 772066, 10, 3600, 0),
(255293, 7, 772067, 10, 3600, 0),
(255293, 8, 772068, 10, 3600, 0),
(255293, 9, 772069, 10, 3600, 0),
(255293, 10, 772070, 10, 3600, 0),
(255293, 11, 772071, 10, 3600, 0),
(255293, 12, 772072, 10, 3600, 0),
(255293, 13, 772073, 10, 3600, 0),
(255293, 14, 772074, 10, 3600, 0),
(255293, 15, 772075, 10, 3600, 0),
(255293, 16, 772076, 10, 3600, 0),
(255294, 1, 772065, 10, 3600, 0),
(255294, 2, 772074, 10, 3600, 0);

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` IN (255249, 255250, 255251, 255252) AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 30 AND `SourceGroup` = 0 AND `SourceEntry` IN (255252, 255294) AND `SourceId` = 0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES
(22, 1, 255249, 0, 0, 9, 0, 255011, 0, 'Manvive Steelforce - Award discovery during Evacuation'),
(22, 1, 255250, 0, 0, 9, 0, 255011, 0, 'Thynnon Goodpeak - Award discovery during Evacuation'),
(22, 1, 255251, 0, 0, 9, 0, 255011, 0, 'Khogarm Deepbear - Award discovery during Evacuation'),
(22, 1, 255252, 0, 0, 9, 0, 255011, 0, 'Urgil Coarsemane - Award discovery during Evacuation'),
(30, 0, 255252, 0, 0, 8, 0, 255011, 1, 'Urgil hides until the rescue is rewarded'),
(30, 0, 255294, 0, 0, 8, 0, 255011, 0, 'Urgil recovers in the refuge after Evacuation');

-- Visible clickable models replace invisible proxy cubes. Each axe is one armament.
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `castBarCaption`, `size`, `Data0`, `Data1`, `Data3`, `Data8`)
VALUES
(255033, 3, 8494, 'Dwarven Arms', 'Collecting', 1, 43, 255033, 1, 255013),
(255035, 3, 7415, 'Kegs of Ale', 'Collecting', 0.55, 43, 255035, 1, 255032),
(255036, 3, 2890, 'Bags of Grains', 'Collecting', 1.36, 43, 255036, 1, 255032),
(255037, 3, 14, 'Pile of Meat', 'Collecting', 0.43, 43, 255037, 1, 255032),
(255038, 3, 6153, 'Dwarven Mug', 'Collecting', 0.5, 43, 255038, 1, 255033)
ON DUPLICATE KEY UPDATE
`type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `castBarCaption` = VALUES(`castBarCaption`),
`size` = VALUES(`size`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`), `Data3` = VALUES(`Data3`),
`Data8` = VALUES(`Data8`);

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (255033, 255035, 255036, 255037, 255038);
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(255033, 355076, 0, 100, 1, 1, 0, 1, 1, 'Dwarven Arms - Dwarven Armaments'),
(255035, 355086, 0, 100, 1, 1, 0, 1, 1, 'Kegs of Ale - Keg of Ale'),
(255036, 355087, 0, 100, 1, 1, 0, 1, 1, 'Bags of Grains - Bags of Grains'),
(255037, 355084, 0, 100, 1, 1, 0, 1, 1, 'Pile of Meat - Assorted Meats'),
(255038, 355088, 0, 100, 1, 1, 0, 1, 1, 'Dwarven Mug - Urgil''s Mug');

-- Recover the silver axes in pairs near the racks, target, crates, barrels and siege equipment.
-- The three food stores use different levels of the Burnt Barrel. The mug is in a troll burrow.
DELETE FROM `gameobject` WHERE `guid` BETWEEN 12829000 AND 12829025;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(12829000, 255033, 0, -3894.78, -1855.431, 136.658, 1.334, 0.7854453, 0.61844607, 0.01515496, 0.01924726, 70, 255, 1),
(12829001, 255033, 0, -3893.837, -1855.45, 136.654, 4.9076, -0.77190139, 0.63421881, 0.02792365, -0.0339856, 70, 255, 1),
(12829002, 255033, 0, -3873.836, -1844.725, 138.524, 2.984, 0.07855617, 0.99488798, 0.06326044, 0.00499503, 70, 255, 1),
(12829003, 255033, 0, -3873.891, -1843.783, 138.534, 0.2744, 0.99030554, 0.13672892, 0.00335053, 0.02426734, 70, 255, 1),
(12829004, 255033, 0, -3874.193, -1863.728, 138.553, 6.1772, -0.99762973, 0.05291659, 0.00232983, -0.04392406, 70, 255, 1),
(12829005, 255033, 0, -3874.09, -1864.666, 138.558, 3.4676, -0.16195572, 0.98475556, 0.06261616, -0.01029803, 70, 255, 1),
(12829006, 255033, 0, -3906.101, -1886.052, 140.607, 6.1972, -0.99877613, 0.04296651, 0.00105289, -0.02447491, 70, 255, 1),
(12829007, 255033, 0, -3905.979, -1886.988, 140.557, 3.4876, -0.17197535, 0.98411876, 0.04332919, -0.0075718, 70, 255, 1),
(12829008, 255033, 0, -3897.789, -1914.219, 141.063, 1.504, 0.7288522, 0.68172402, 0.04334775, 0.04634442, 70, 255, 1),
(12829009, 255033, 0, -3896.855, -1914.079, 140.899, 5.0776, -0.82350833, 0.566775, 0.01388877, -0.02017999, 70, 255, 1),
(12829010, 255033, 0, -3871.795, -1898.199, 137.163, 0.894, 0.90087519, 0.43184388, 0.0190134, 0.03966411, 70, 255, 1),
(12829011, 255033, 0, -3870.868, -1898.659, 137.148, 4.4676, -0.61424648, 0.7865586, 0.05001371, -0.03905716, 70, 255, 1),
(12829012, 255033, 0, -3858.742, -1887.932, 138.033, 0.024, 0.99962791, 0.01199611, 0.00029396, 0.02449579, 70, 255, 1),
(12829013, 255033, 0, -3858.518, -1888.848, 138.004, 3.5976, -0.22581455, 0.97317678, 0.04284743, -0.00994226, 70, 255, 1),
(12829014, 255033, 0, -3846.679, -1899.816, 139.981, 2.904, 0.11827824, 0.99095077, 0.06301009, 0.00752078, 70, 255, 1),
(12829015, 255033, 0, -3846.658, -1898.872, 139.986, 0.1944, 0.9949811, 0.09701789, 0.00237741, 0.02438192, 70, 255, 1),
(12829016, 255033, 0, -3810.769, -1825.643, 147.76, 4.554, -0.64832201, 0.76009461, 0.03346576, -0.02854459, 70, 255, 1),
(12829017, 255033, 0, -3811.801, -1825.702, 147.754, 1.8444, 0.6028509, 0.79532632, 0.05057121, 0.03833257, 70, 255, 1),
(12829018, 255033, 0, -3807.278, -1848.312, 147.764, 1.464, 0.74361594, 0.66815807, 0.01637315, 0.01822224, 70, 255, 1),
(12829019, 255033, 0, -3806.339, -1848.209, 147.76, 5.0376, -0.81146652, 0.58274122, 0.02565717, -0.03572759, 70, 255, 1),
(12829020, 255033, 0, -3871.805, -1945.766, 137.045, 6.2472, -0.99782302, 0.01795542, 0.0011417, -0.06344706, 70, 255, 1),
(12829021, 255033, 0, -3871.635, -1946.694, 137.063, 3.5376, -0.19665337, 0.98016699, 0.0240189, -0.00481897, 70, 255, 1),
(12829022, 255037, 0, -3916.58, -1843.03, 135.638, 0.96, 0.0, 0.0, 0.46177918, 0.88699492, 30, 255, 1),
(12829023, 255035, 0, -3892.05, -1841.84, 135.677, 3.23, -0.0, 0.0, 0.99902318, -0.04418928, 30, 255, 1),
(12829024, 255036, 0, -3918, -1837.66, 127.967, 1.3, 0.0, 0.0, 0.60518641, 0.7960838, 30, 255, 1),
(12829025, 255038, 0, -3560.41, -2104.59, 165.235, 2.16, 0.0, 0.0, 0.88195781, 0.47132836, 30, 255, 1);

-- The Red Drake approaches over the bridge.
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 255278;
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`) VALUES
(255278, 0, 0, 1, 0);

-- Gossip discovery, first aid, Dragonmaw combat and individual whelp rescues.
-- The Red Drake uses its own spells on Konym and on units engaged in her fight.
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` IN (-12829113, -12829111, -12829109, -12829107, -12829105, -12829103, -12829101, -12829099, 255238, 255239, 255240, 255241, 255244, 255247, 255248, 255249, 255250, 255251, 255252, 255253, 255254, 255255, 255256, 255272, 255273, 255274, 255275, 255277, 255278, 255289, 255290, 255291)) OR (`source_type` = 9 AND `entryorguid` IN (1842905));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(255249, 0, 0, 0, 64, 0, 100, 0, 1, 0, 0, 0, 33, 255249, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Manvive Steelforce - On inspection - Credit Evacuation'),
(255250, 0, 0, 0, 64, 0, 100, 0, 1, 0, 0, 0, 33, 255250, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Thynnon Goodpeak - On inspection - Credit Evacuation'),
(255251, 0, 0, 0, 64, 0, 100, 0, 1, 0, 0, 0, 33, 255251, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Khogarm Deepbear - On inspection - Credit Evacuation'),
(255252, 0, 0, 1, 64, 0, 100, 0, 1, 0, 0, 0, 33, 255252, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Urgil Coarsemane - On inspection - Credit Evacuation'),
(255252, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Urgil Coarsemane - On rescue - Stop gossip while leaving'),
(255252, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 91, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Urgil Coarsemane - On rescue - Stand'),
(255252, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Urgil Coarsemane - On rescue - Run'),
(255252, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, -3915.2, -1914.8, 141.959, 4.9, 'Urgil Coarsemane - On rescue - Leave the hiding place by the stairs'),
(255252, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 12000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Urgil Coarsemane - On rescue - Leave the storehouse'),
(255252, 0, 6, 0, 11, 0, 100, 0, 0, 0, 0, 0, 82, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Urgil Coarsemane - On respawn - Enable discovery'),
(255277, 0, 0, 1, 11, 0, 100, 0, 0, 0, 0, 0, 102, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wounded Burndural Guard - On respawn - Await treatment'),
(255277, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 142, 38, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wounded Burndural Guard - On respawn - Wounded'),
(255247, 0, 0, 0, 1, 0, 100, 0, 2500, 5500, 18000, 24000, 11, 2061, 0, 0, 0, 0, 0, 10, 12829012, 255277, 0, 0, 0, 0, 0, 'Telle Redtask - In the field hospital - Treat the wounded guard'),
(255247, 0, 1, 0, 1, 0, 100, 0, 9200, 10400, 21000, 25000, 11, 2061, 0, 0, 0, 0, 0, 10, 12829013, 255277, 0, 0, 0, 0, 0, 'Telle Redtask - In the field hospital - Treat the second patient'),
(255248, 0, 0, 0, 1, 0, 100, 0, 5900, 9300, 24000, 30000, 11, 355568, 0, 0, 0, 0, 0, 10, 12829018, 255277, 0, 0, 0, 0, 0, 'Aelir - In the refuge - Cauterize the wounded guard'),
(255244, 0, 0, 0, 0, 0, 100, 0, 2000, 4800, 7800, 13900, 11, 8242, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Burndural Guard - In combat - Cast Shield Slam'),
(255238, 0, 0, 0, 0, 0, 100, 0, 1300, 3200, 6300, 8700, 11, 355557, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Berserker - In combat - Cast Barbaric Strike'),
(255238, 0, 1, 0, 2, 0, 100, 1, 0, 37, 0, 0, 11, 355556, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Berserker - Below 37 percent health - Cast Reckless Fury'),
(255289, 0, 0, 0, 0, 0, 100, 0, 1300, 3200, 6300, 8700, 11, 355557, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Berserker - In combat - Cast Barbaric Strike'),
(255289, 0, 1, 0, 2, 0, 100, 1, 0, 37, 0, 0, 11, 355556, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Berserker - Below 37 percent health - Cast Reckless Fury'),
(255239, 0, 0, 0, 0, 0, 100, 0, 1700, 3200, 8000, 12300, 11, 8242, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Legionnaire - In combat - Cast Shield Slam'),
(255239, 0, 1, 0, 0, 0, 100, 0, 4300, 5700, 9000, 11700, 11, 355554, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Legionnaire - In combat - Cast Cleave'),
(255290, 0, 0, 0, 0, 0, 100, 0, 1700, 3200, 8000, 12300, 11, 8242, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Legionnaire - In combat - Cast Shield Slam'),
(255290, 0, 1, 0, 0, 0, 100, 0, 4300, 5700, 9000, 11700, 11, 355554, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Legionnaire - In combat - Cast Cleave'),
(255240, 0, 0, 0, 0, 0, 100, 0, 200, 650, 3200, 4750, 11, 20807, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Shadowweaver - In combat - Cast Shadow Bolt'),
(255240, 0, 1, 0, 0, 0, 100, 0, 2800, 3800, 13500, 16500, 11, 6223, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Shadowweaver - In combat - Cast Corruption'),
(255291, 0, 0, 0, 0, 0, 100, 0, 200, 650, 3200, 4750, 11, 20807, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Shadowweaver - In combat - Cast Shadow Bolt'),
(255291, 0, 1, 0, 0, 0, 100, 0, 2800, 3800, 13500, 16500, 11, 6223, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Shadowweaver - In combat - Cast Corruption'),
(255253, 0, 0, 0, 0, 0, 100, 0, 2100, 3600, 8100, 11300, 11, 355554, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Commander Amzust - In combat - Cast Cleave'),
(255253, 0, 1, 0, 0, 0, 100, 0, 4800, 6700, 11900, 14500, 11, 355553, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Commander Amzust - In combat - Cast Mortal Strike'),
(255253, 0, 2, 0, 2, 0, 100, 1, 0, 42, 0, 0, 11, 355556, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Commander Amzust - Below 42 percent health - Cast Reckless Fury'),
(255254, 0, 0, 0, 0, 0, 100, 0, 1600, 3100, 7200, 9900, 11, 355555, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Warlord - In combat - Cast Brutal Swing'),
(255254, 0, 1, 0, 0, 0, 100, 0, 5200, 6400, 11500, 14300, 11, 355561, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Warlord - In combat - Cast Disembowel'),
(255255, 0, 0, 0, 0, 0, 100, 0, 250, 750, 3950, 4900, 11, 355586, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Dark Shaman - In combat - Cast Lightning Bolt'),
(255255, 0, 1, 0, 0, 0, 100, 0, 4100, 6200, 10300, 14300, 11, 355587, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Dark Shaman - In combat - Cast Earth Shock'),
(255241, 0, 0, 0, 0, 0, 100, 0, 250, 700, 3450, 4650, 11, 20807, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Deathscryer - In combat - Cast Shadow Bolt'),
(255241, 0, 1, 0, 0, 0, 100, 0, 4000, 5300, 8800, 10200, 11, 355580, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Deathscryer - In combat - Cast Shadow Shock'),
(255272, 0, 0, 0, 0, 0, 100, 0, 300, 760, 2200, 3300, 11, 6660, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Lookout Ragtez - In combat - Cast Shoot'),
(255272, 0, 1, 0, 0, 0, 100, 0, 1200, 2800, 15600, 19500, 11, 6533, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Lookout Ragtez - In combat - Cast Net'),
(255272, 0, 2, 0, 0, 0, 100, 0, 5100, 7200, 8100, 9500, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Lookout Ragtez - In combat - Cast Strike'),
(255273, 0, 0, 0, 0, 0, 100, 0, 300, 760, 2200, 3300, 11, 6660, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Lookout Mosakk - In combat - Cast Shoot'),
(255273, 0, 1, 0, 0, 0, 100, 0, 1200, 2800, 15600, 19500, 11, 6533, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Lookout Mosakk - In combat - Cast Net'),
(255273, 0, 2, 0, 0, 0, 100, 0, 5100, 7200, 8100, 9500, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Lookout Mosakk - In combat - Cast Strike'),
(255274, 0, 0, 0, 0, 0, 100, 0, 300, 760, 2200, 3300, 11, 6660, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Lookout Grohki - In combat - Cast Shoot'),
(255274, 0, 1, 0, 0, 0, 100, 0, 1200, 2800, 15600, 19500, 11, 6533, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Lookout Grohki - In combat - Cast Net'),
(255274, 0, 2, 0, 0, 0, 100, 0, 5100, 7200, 8100, 9500, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Lookout Grohki - In combat - Cast Strike'),
(-12829099, 0, 0, 0, 0, 0, 100, 0, 1700, 3300, 10000, 13700, 11, 355575, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Handler - In combat - Cast Chainwhip'),
(-12829099, 0, 1, 2, 6, 0, 100, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Remember who broke the chains'),
(-12829099, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 10, 12829100, 255275, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Pass rescuer to paired whelp'),
(-12829099, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 10, 12829100, 255275, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Release paired whelp'),
(-12829101, 0, 0, 0, 0, 0, 100, 0, 1700, 3300, 10000, 13700, 11, 355575, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Handler - In combat - Cast Chainwhip'),
(-12829101, 0, 1, 2, 6, 0, 100, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Remember who broke the chains'),
(-12829101, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 10, 12829102, 255275, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Pass rescuer to paired whelp'),
(-12829101, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 10, 12829102, 255275, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Release paired whelp'),
(-12829103, 0, 0, 0, 0, 0, 100, 0, 1700, 3300, 10000, 13700, 11, 355575, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Handler - In combat - Cast Chainwhip'),
(-12829103, 0, 1, 2, 6, 0, 100, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Remember who broke the chains'),
(-12829103, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 10, 12829104, 255275, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Pass rescuer to paired whelp'),
(-12829103, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 10, 12829104, 255275, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Release paired whelp'),
(-12829105, 0, 0, 0, 0, 0, 100, 0, 1700, 3300, 10000, 13700, 11, 355575, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Handler - In combat - Cast Chainwhip'),
(-12829105, 0, 1, 2, 6, 0, 100, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Remember who broke the chains'),
(-12829105, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 10, 12829106, 255275, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Pass rescuer to paired whelp'),
(-12829105, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 10, 12829106, 255275, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Release paired whelp'),
(-12829107, 0, 0, 0, 0, 0, 100, 0, 1700, 3300, 10000, 13700, 11, 355575, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Handler - In combat - Cast Chainwhip'),
(-12829107, 0, 1, 2, 6, 0, 100, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Remember who broke the chains'),
(-12829107, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 10, 12829108, 255275, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Pass rescuer to paired whelp'),
(-12829107, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 10, 12829108, 255275, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Release paired whelp'),
(-12829109, 0, 0, 0, 0, 0, 100, 0, 1700, 3300, 10000, 13700, 11, 355575, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Handler - In combat - Cast Chainwhip'),
(-12829109, 0, 1, 2, 6, 0, 100, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Remember who broke the chains'),
(-12829109, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 10, 12829110, 255275, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Pass rescuer to paired whelp'),
(-12829109, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 10, 12829110, 255275, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Release paired whelp'),
(-12829111, 0, 0, 0, 0, 0, 100, 0, 1700, 3300, 10000, 13700, 11, 355575, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Handler - In combat - Cast Chainwhip'),
(-12829111, 0, 1, 2, 6, 0, 100, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Remember who broke the chains'),
(-12829111, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 10, 12829112, 255275, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Pass rescuer to paired whelp'),
(-12829111, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 10, 12829112, 255275, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Release paired whelp'),
(-12829113, 0, 0, 0, 0, 0, 100, 0, 1700, 3300, 10000, 13700, 11, 355575, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Handler - In combat - Cast Chainwhip'),
(-12829113, 0, 1, 2, 6, 0, 100, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Remember who broke the chains'),
(-12829113, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 10, 12829114, 255275, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Pass rescuer to paired whelp'),
(-12829113, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 10, 12829114, 255275, 0, 0, 0, 0, 0, 'Dragonmaw Handler - On death - Release paired whelp'),
(255275, 0, 0, 1, 11, 0, 100, 0, 0, 0, 0, 0, 42, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Enslaved Whelp - On respawn - Survive until released'),
(255275, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Enslaved Whelp - On respawn - Defend the handler'),
(255275, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Enslaved Whelp - On respawn - Restore captivity'),
(255275, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 19, 33555202, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Enslaved Whelp - On respawn - Clear flight protection'),
(255275, 0, 4, 0, 0, 0, 100, 0, 2400, 3900, 8300, 11000, 11, 3356, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Enslaved Whelp - In combat - Cast Flame Lash'),
(255275, 0, 5, 6, 38, 0, 100, 1, 1, 1, 0, 0, 33, 255276, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 'Enslaved Whelp - Handler slain - Reward the rescuer and group'),
(255275, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Enslaved Whelp - Handler slain - Turn passive'),
(255275, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 27, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Enslaved Whelp - Handler slain - Leave combat'),
(255275, 0, 8, 9, 61, 0, 100, 0, 0, 0, 0, 0, 2, 35, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Enslaved Whelp - Handler slain - Turn friendly'),
(255275, 0, 9, 10, 61, 0, 100, 0, 0, 0, 0, 0, 18, 33555202, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Enslaved Whelp - Handler slain - Protect the escaping whelp'),
(255275, 0, 10, 11, 61, 0, 100, 0, 0, 0, 0, 0, 60, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Enslaved Whelp - Handler slain - Spread wings'),
(255275, 0, 11, 12, 61, 0, 100, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Enslaved Whelp - Handler slain - Fly at speed'),
(255275, 0, 12, 13, 61, 0, 100, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, -5, 3, 19, 0, 'Enslaved Whelp - Handler slain - Rise above the stockade'),
(255275, 0, 13, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 3800, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Enslaved Whelp - Handler slain - Leave the battle'),
(255278, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Red Drake - On summon - Aid the attackers from the air'),
(255278, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 60, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Red Drake - On summon - Remain airborne'),
(255256, 0, 0, 0, 0, 0, 100, 0, 2500, 4200, 9000, 12000, 11, 355555, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonbreaker Konym - In combat - Cast Brutal Swing'),
(255256, 0, 1, 0, 0, 0, 100, 0, 10800, 12300, 17600, 22800, 11, 355562, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonbreaker Konym - In combat - Cast Storm of Steel'),
(255256, 0, 2, 0, 0, 0, 100, 0, 4900, 6300, 11200, 14700, 11, 355553, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonbreaker Konym - In combat - Cast Mortal Strike'),
(255256, 0, 3, 4, 2, 0, 100, 1, 0, 74, 0, 0, 12, 255278, 3, 28500, 0, 0, 0, 8, 0, 0, 0, -3941.62, -2287.93, 187.8, 1.33, 'Dragonbreaker Konym - Below 74 percent - The Red Drake arrives above the pass'),
(255256, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 80, 1842905, 2, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dragonbreaker Konym - On drake arrival - Begin the intervention'),
(255256, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 11, 355565, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonbreaker Konym - On drake arrival - Cast Spine Break'),
(255256, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 11, 355564, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Dragonbreaker Konym - On drake arrival - Wind up Slaughter'),
(255256, 0, 7, 0, 7, 0, 100, 0, 0, 0, 0, 0, 41, 1, 0, 0, 0, 0, 0, 204, 255278, 0, 0, 0, 0, 0, 0, 'Dragonbreaker Konym - On evade - Dismiss the Red Drake'),
(255256, 0, 8, 0, 6, 0, 100, 0, 0, 0, 0, 0, 41, 3200, 0, 0, 0, 0, 0, 204, 255278, 0, 0, 0, 0, 0, 0, 'Dragonbreaker Konym - On death - Dismiss the Red Drake'),
(1842905, 9, 0, 0, 0, 0, 100, 0, 1350, 1350, 0, 0, 92, 1, 355564, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dragonbreaker Konym - Drake intervention - Interrupt Slaughter'),
(1842905, 9, 1, 0, 0, 0, 100, 0, 25, 25, 0, 0, 86, 355567, 2, 204, 255278, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dragonbreaker Konym - Drake intervention - Crimson Fire Blast stuns Konym'),
(1842905, 9, 2, 0, 0, 0, 100, 0, 350, 350, 0, 0, 86, 355568, 2, 204, 255278, 0, 0, 24, 55, 0, 0, 0, 0, 0, 0, 'Dragonbreaker Konym - Drake intervention - Cauterize the combatants'),
(1842905, 9, 3, 0, 0, 0, 100, 0, 1100, 1100, 0, 0, 86, 355566, 2, 204, 255278, 0, 0, 24, 55, 0, 0, 0, 0, 0, 0, 'Dragonbreaker Konym - Drake intervention - Ruby Dragonfire empowers the combatants'),
(1842905, 9, 4, 0, 0, 0, 100, 0, 11600, 11600, 0, 0, 86, 355568, 2, 204, 255278, 0, 0, 24, 55, 0, 0, 0, 0, 0, 0, 'Dragonbreaker Konym - Drake intervention - Cauterize again'),
(1842905, 9, 5, 0, 0, 0, 100, 0, 9300, 9300, 0, 0, 201, 1, 0, 0, 0, 0, 0, 204, 255278, 0, 0, -3954.7, -2294.2, 208.4, 3.61, 'Dragonbreaker Konym - Drake intervention - Climb above the bridge');

-- Displays 22324 and its alternate 22325 scale the male Forest Troll mesh by 1.5.
-- Cancel that multiplier only on the Blackwood guards and their fallen mercenary.
UPDATE `creature_template_model` AS `m`
INNER JOIN `creature_template` AS `t` ON `t`.`entry` = `m`.`CreatureID`
SET `m`.`DisplayScale` = 0.666667
WHERE ((`t`.`entry` = 764582 AND `t`.`name` = 'Forest Troll')
    OR (`t`.`entry` = 254989 AND `t`.`name` = 'Dead Forest Troll Mercenary'))
  AND `m`.`Idx` = 0 AND `m`.`CreatureDisplayID` = 22324 AND `m`.`DisplayScale` = 1;

-- Fine Dwarven Arms. Rest the handles against solid supports or lay the axes flat on the local surface.
START TRANSACTION;

-- Tavern paving.
UPDATE `gameobject`
SET `position_x` = -3894.9686072393, `position_y` = -1856.0864623194, `position_z` = 135.2453713848, `orientation` = 0.1750650541,
    `rotation0` = -0.5809239541, `rotation1` = -0.4220486823, `rotation2` = -0.5331506682, `rotation3` = 0.4473842134
WHERE `guid` = 12829000 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3894.7800292969) < 0.001 AND ABS(`position_y` + 1855.4310302734) < 0.001 AND ABS(`position_z` - 136.6580047607) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3893.6680405035, `position_y` = -1856.1800219559, `position_z` = 135.2453713848, `orientation` = 6.0208537904,
    `rotation0` = -0.5619615382, `rotation1` = 0.4469865325, `rotation2` = 0.5131286015, `rotation3` = 0.4702141083
WHERE `guid` = 12829001 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3893.8369140625) < 0.001 AND ABS(`position_y` + 1855.4499511719) < 0.001 AND ABS(`position_z` - 136.654006958) < 0.001;

-- Rail by the lamp.
UPDATE `gameobject`
SET `position_x` = -3872.9845565581, `position_y` = -1845.1864959086, `position_z` = 137.0278062526, `orientation` = 3.0950491199,
    `rotation0` = 0.2085231269, `rotation1` = 0.0292925271, `rotation2` = 0.9774558877, `rotation3` = 0.0154932542
WHERE `guid` = 12829002 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3873.8359375) < 0.001 AND ABS(`position_y` + 1844.7249755859) < 0.001 AND ABS(`position_z` - 138.5240020752) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3872.7121762944, `position_y` = -1843.9046409524, `position_z` = 137.0311332742, `orientation` = 6.2366417734,
    `rotation0` = 0.0483261774, `rotation1` = 0.2743247565, `rotation2` = -0.0343668264, `rotation3` = 0.9598069753
WHERE `guid` = 12829003 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3873.8911132812) < 0.001 AND ABS(`position_y` + 1843.7829589844) < 0.001 AND ABS(`position_z` - 138.533996582) < 0.001;

-- Crate stack.
UPDATE `gameobject`
SET `position_x` = -3873.8388014609, `position_y` = -1862.5318244367, `position_z` = 137.0357447273, `orientation` = 6.2366433713,
    `rotation0` = 0.012687885, `rotation1` = -0.1911269159, `rotation2` = -0.0195086996, `rotation3` = 0.9812894223
WHERE `guid` = 12829004 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3874.1931152344) < 0.001 AND ABS(`position_y` + 1863.7280273438) < 0.001 AND ABS(`position_z` - 138.5529937744) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3873.3450893487, `position_y` = -1864.844074662, `position_z` = 137.1375811411, `orientation` = 0.748762048,
    `rotation0` = -0.6957673999, `rotation1` = 0.1523992904, `rotation2` = 0.6791081331, `rotation3` = 0.1774664056
WHERE `guid` = 12829005 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3874.0900878906) < 0.001 AND ABS(`position_y` + 1864.666015625) < 0.001 AND ABS(`position_z` - 138.5579986572) < 0.001;

-- Artillery supplies.
UPDATE `gameobject`
SET `position_x` = -3905.4670310126, `position_y` = -1886.1817574321, `position_z` = 139.1540174833, `orientation` = 1.6429871866,
    `rotation0` = -0.6924548617, `rotation1` = 0.05627815, `rotation2` = 0.707551349, `rotation3` = 0.1292676407
WHERE `guid` = 12829006 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3906.1010742188) < 0.001 AND ABS(`position_y` + 1886.0520019531) < 0.001 AND ABS(`position_z` - 140.6069946289) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3905.2800031047, `position_y` = -1886.9045408915, `position_z` = 139.1235104737, `orientation` = 4.9898018196,
    `rotation0` = 0.1180633016, `rotation1` = -0.6951835236, `rotation2` = 0.0415755171, `rotation3` = 0.7078505504
WHERE `guid` = 12829007 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3905.9790039062) < 0.001 AND ABS(`position_y` + 1886.9880371094) < 0.001 AND ABS(`position_z` - 140.5570068359) < 0.001;

-- Beside the steps.
UPDATE `gameobject`
SET `position_x` = -3897.7520005265, `position_y` = -1913.2159752963, `position_z` = 139.5683307669, `orientation` = 0.9920759762,
    `rotation0` = 0.4241028539, `rotation1` = -0.5264232111, `rotation2` = 0.4449526773, `rotation3` = 0.5873946604
WHERE `guid` = 12829008 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3897.7890625) < 0.001 AND ABS(`position_y` + 1914.2189941406) < 0.001 AND ABS(`position_z` - 141.06300354) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3897.1049721973, `position_y` = -1913.3345138434, `position_z` = 139.4961637174, `orientation` = 3.3569426317,
    `rotation0` = 0.2603931485, `rotation1` = 0.6957751109, `rotation2` = -0.3789743223, `rotation3` = 0.5517887877
WHERE `guid` = 12829009 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3896.8549804688) < 0.001 AND ABS(`position_y` + 1914.0789794922) < 0.001 AND ABS(`position_z` - 140.8990020752) < 0.001;

-- Broken casks.
UPDATE `gameobject`
SET `position_x` = -3872.577469934, `position_y` = -1898.5763612531, `position_z` = 135.7861010309, `orientation` = 4.5529382068,
    `rotation0` = -0.2438733169, `rotation1` = 0.6887725339, `rotation2` = 0.182479968, `rotation3` = 0.6578900084
WHERE `guid` = 12829010 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3871.794921875) < 0.001 AND ABS(`position_y` + 1898.1989746094) < 0.001 AND ABS(`position_z` - 137.1629943848) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3871.1614075075, `position_y` = -1899.4399891242, `position_z` = 135.771683959, `orientation` = 0.7700929304,
    `rotation0` = -0.6198110084, `rotation1` = -0.3787500276, `rotation2` = -0.5791992619, `rotation3` = 0.3700147908
WHERE `guid` = 12829011 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3870.8679199219) < 0.001 AND ABS(`position_y` + 1898.6590576172) < 0.001 AND ABS(`position_z` - 137.1479949951) < 0.001;

-- Fence by the road.
UPDATE `gameobject`
SET `position_x` = -3859.3971942435, `position_y` = -1887.4846702502, `position_z` = 136.5165644222, `orientation` = 3.2463113434,
    `rotation0` = 0.281167339, `rotation1` = 0.0566157297, `rotation2` = -0.9559460378, `rotation3` = 0.0625040748
WHERE `guid` = 12829012 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3858.7419433594) < 0.001 AND ABS(`position_y` + 1887.9320068359) < 0.001 AND ABS(`position_z` - 138.0330047607) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3859.1625504776, `position_y` = -1888.7746135593, `position_z` = 136.4537899152, `orientation` = 0.1047186899,
    `rotation0` = -0.0418647608, `rotation1` = -0.1844295372, `rotation2` = 0.04186414, `rotation3` = 0.9810608959
WHERE `guid` = 12829013 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3858.5180664062) < 0.001 AND ABS(`position_y` + 1888.8480224609) < 0.001 AND ABS(`position_z` - 138.0039978027) < 0.001;

-- Catapult wheels.
UPDATE `gameobject`
SET `position_x` = -3846.3544280724, `position_y` = -1900.1218295999, `position_z` = 138.6609244937, `orientation` = 2.8029773905,
    `rotation0` = -0.1197813731, `rotation1` = -0.7756517056, `rotation2` = -0.0886143394, `rotation3` = 0.6133223892
WHERE `guid` = 12829014 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3846.6789550781) < 0.001 AND ABS(`position_y` + 1899.8160400391) < 0.001 AND ABS(`position_z` - 139.9810028076) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3846.0399414511, `position_y` = -1898.6905701338, `position_z` = 138.6649301132, `orientation` = 0.3691534572,
    `rotation0` = 0.7636373688, `rotation1` = 0.0916620502, `rotation2` = -0.6365203108, `rotation3` = 0.0574276185
WHERE `guid` = 12829015 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3846.6579589844) < 0.001 AND ABS(`position_y` + 1898.8719482422) < 0.001 AND ABS(`position_z` - 139.9859924316) < 0.001;

-- Smithy weapon rack.
UPDATE `gameobject`
SET `position_x` = -3810.6213927607, `position_y` = -1826.3264623194, `position_z` = 146.3513713848, `orientation` = 0.6637572447,
    `rotation0` = -0.4615652126, `rotation1` = -0.5500502569, `rotation2` = -0.4090817778, `rotation3` = 0.5630758106
WHERE `guid` = 12829016 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3810.7690429688) < 0.001 AND ABS(`position_y` + 1825.6429443359) < 0.001 AND ABS(`position_z` - 147.7599945068) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3811.877948393, `position_y` = -1826.5666536856, `position_z` = 146.3513713848, `orientation` = 0.3321446868,
    `rotation0` = -0.5460196014, `rotation1` = -0.4663264152, `rotation2` = -0.4964057817, `rotation3` = 0.4878355965
WHERE `guid` = 12829017 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3811.8010253906) < 0.001 AND ABS(`position_y` + 1825.7020263672) < 0.001 AND ABS(`position_z` - 147.7539978027) < 0.001;

-- Practice targets.
UPDATE `gameobject`
SET `position_x` = -3807.7493909557, `position_y` = -1847.6021616764, `position_z` = 146.3513713848, `orientation` = 3.0887006471,
    `rotation0` = 0.3857969175, `rotation1` = 0.6056058694, `rotation2` = -0.414001682, `rotation3` = 0.5594683875
WHERE `guid` = 12829018 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3807.2780761719) < 0.001 AND ABS(`position_y` + 1848.3120117188) < 0.001 AND ABS(`position_z` - 147.7640075684) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3806.3719594965, `position_y` = -1847.4599780441, `position_z` = 146.3513713848, `orientation` = 2.8792611368,
    `rotation0` = 0.4469865325, `rotation1` = 0.5619615382, `rotation2` = -0.4702141083, `rotation3` = 0.5131286015
WHERE `guid` = 12829019 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3806.3391113281) < 0.001 AND ABS(`position_y` + 1848.208984375) < 0.001 AND ABS(`position_z` - 147.7599945068) < 0.001;

-- Southern fence.
UPDATE `gameobject`
SET `position_x` = -3872.9468357007, `position_y` = -1944.7177831729, `position_z` = 135.5767960448, `orientation` = 3.0950491199,
    `rotation0` = -0.2511482123, `rotation1` = -0.0448369382, `rotation2` = 0.9668639593, `rotation3` = 0.0093972694
WHERE `guid` = 12829020 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3871.8049316406) < 0.001 AND ABS(`position_y` + 1945.7659912109) < 0.001 AND ABS(`position_z` - 137.044998169) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3872.9874276182, `position_y` = -1946.1328744126, `position_z` = 135.6644832005, `orientation` = 6.2366417734,
    `rotation0` = -0.0487306421, `rotation1` = -0.3159542595, `rotation2` = -0.035883059, `rotation3` = 0.946842456
WHERE `guid` = 12829021 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3871.6350097656) < 0.001 AND ABS(`position_y` + 1946.6939697266) < 0.001 AND ABS(`position_z` - 137.06300354) < 0.001;

COMMIT;

-- Two missing map doodads (1112431 and 1112432) under Amzust's tent in Azeroth_35_39.
-- Enclose their origins with closed decoration crates tilted to the hillside.
START TRANSACTION;

DELETE FROM `gameobject`
WHERE `map` = 0 AND `Comment` = 'Burndural - Commander Amzust supplies'
  AND (`guid`, `id`) IN ((12829026, 193694), (12829027, 193682));
INSERT INTO `gameobject`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `position_x`, `position_y`, `position_z`, `orientation`,
 `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(12829026, 193694, 0, 11, 0, -3873.980000000, -2107.960000000, 167.955269668, 0.163721628, -0.062385241, 0.048664346, 0.084631530, 0.993266010, 300, 255, 1, 'Burndural - Commander Amzust supplies'),
(12829027, 193682, 0, 11, 0, -3876.170000000, -2107.700000000, 167.875237733, 6.055486414, -0.074339229, -0.007267973, -0.114426147, 0.990619762, 300, 255, 1, 'Burndural - Commander Amzust supplies');

COMMIT;

-- Battle at the Bridge. The HD replacement for display 12821 has storm effects.
-- Display 31463 uses the red Northrend drake. Compensate for its 1.0 vs 1.5 DBC scale.
-- The helper keeps the original effective radius (2.25) and combat reach (4.5).
START TRANSACTION;

-- On replay, refresh only the model record owned by this helper.
DELETE FROM `creature_model_info`
WHERE `DisplayID` = 31463 AND `BoundingRadius` = 1.5 AND `CombatReach` = 3
  AND `Gender` = 2 AND `DisplayID_Other_Gender` = 0 AND `VerifiedBuild` = 0
  AND EXISTS (SELECT 1 FROM `creature_template_model`
              WHERE `CreatureID` = 255278 AND `Idx` = 0 AND `CreatureDisplayID` = 31463 AND `DisplayScale` = 1.5);
INSERT INTO `creature_model_info`
(`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`, `VerifiedBuild`)
SELECT 31463, 1.5, 3, 2, 0, 0
FROM `creature_template_model`
WHERE `CreatureID` = 255278 AND `Idx` = 0
  AND ((`CreatureDisplayID` = 12821 AND `DisplayScale` = 1) OR (`CreatureDisplayID` = 31463 AND `DisplayScale` = 1.5))
ON DUPLICATE KEY UPDATE `DisplayID` = 31463;

UPDATE `creature_template_model`
SET `CreatureDisplayID` = 31463, `DisplayScale` = 1.5
WHERE `CreatureID` = 255278 AND `Idx` = 0 AND `CreatureDisplayID` = 12821 AND `DisplayScale` = 1;

COMMIT;
