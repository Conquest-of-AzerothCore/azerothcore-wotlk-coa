-- CoA Teldrassil and Darnassus: the missing Eyrie, Dolanaar, Shadowglen and crater NPCs (Withered Treants,
-- second Carrion Disciples, the Dolanaar class trainers, Dracise, townsfolk, Highborne Vaelthir and his guards,
-- Grimaxe Ironbough), three Darnassus trade templates and the Shadowglen props. Builds on rev_20261123_51.
-- Sources and grades: .agents/plans/ascenss-dialogue-gaps/zones/teldrassil-darnassus/v3/build/NOTES.md.
-- Creature guids 9007710-9007741, gameobject guids 9007710-9007713, gossip menus 85180, 85210 and 930652.

-- Templates: names, subnames, types, type flags and health from the realm creature cache.
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `detection_range`, `rank`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `family`, `type`, `type_flags`, `lootid`, `AIName`, `MovementType`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `RegenHealth`, `flags_extra`, `ScriptName`)
VALUES
(4928, 'Grimaxe Ironbough', 'Woodcutting Trainer', 0, 20, 20, 0, 80, 80, 1, 1.14286, 20, 0, 2000, 2000, 1, 768, 2048, 0, 7, 0, 0, '', 0, 1, 1, 1, 1, 1, 0, ''),
(46327, 'Rayni Oaksmelter', 'Blacksmithing Supplies', 0, 30, 30, 0, 80, 4224, 1, 1.14286, 20, 0, 2000, 2000, 1, 512, 2048, 0, 7, 16777216, 0, '', 0, 1.28625, 1.2, 1, 1, 1, 2, ''),
(46331, 'Shanther', 'Engineering Trainer & Supplies', 0, 30, 30, 0, 80, 209, 1, 1.14286, 20, 0, 2000, 2000, 1, 512, 2048, 0, 7, 16777216, 0, '', 0, 1.28625, 1.2, 1, 1, 1, 2, ''),
(47038, 'Wullian Oaksmelter', 'Mining Supplies', 0, 30, 30, 0, 80, 128, 1, 1.14286, 20, 0, 2000, 2000, 1, 512, 2048, 0, 7, 0, 0, '', 0, 1.28625, 1.2, 1, 1, 1, 2, ''),
(50243, 'Alasha''anir Vilebite', 'Venomancer Trainer', 930029, 5, 5, 0, 80, 49, 1, 1.14286, 20, 0, 2000, 2000, 1, 768, 2048, 0, 7, 134217728, 0, '', 0, 1.5, 1, 1, 1, 1, 2, ''),
(50248, 'Mydira', 'Pyromancer Trainer', 930024, 5, 5, 0, 80, 49, 1, 1.14286, 20, 0, 2000, 2000, 8, 768, 2048, 0, 7, 134217728, 0, '', 0, 1.5, 1, 1, 1, 1, 2, ''),
(50348, 'Dracise', 'Pyromancer Trainer', 930024, 10, 10, 0, 80, 51, 1, 1.14286, 20, 0, 2000, 2000, 8, 768, 2048, 0, 7, 134217728, 0, '', 0, 1.5, 1, 1, 1, 1, 2, ''),
(161788, 'Carrion Disciple', 'Vulture Cult', 0, 6, 6, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, '', 0, 0.93, 1, 1, 1, 1, 0, ''),
(161808, 'Withered Treant', NULL, 0, 5, 6, 0, 7, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 4, 0, 0, '', 0, 0.93, 1, 1, 1, 1, 0, ''),
(162866, 'Elandor', NULL, 0, 9, 9, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, '', 0, 0.96, 1, 1, 1, 1, 0, ''),
(162867, 'Myrthas', NULL, 0, 9, 9, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, '', 0, 0.96, 1, 1, 1, 1, 0, ''),
(162868, 'Aelyndra', NULL, 0, 9, 9, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, '', 0, 0.96, 1, 1, 1, 1, 0, ''),
(162869, 'Nymira', NULL, 0, 9, 9, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, '', 0, 0.98, 1, 1, 1, 1, 0, ''),
(162878, 'Larethion', NULL, 0, 9, 9, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, '', 0, 0.96, 1, 1, 1, 1, 0, ''),
(162930, 'Highborne Vaelthir', NULL, 85180, 10, 10, 0, 80, 1, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, '', 0, 1, 1, 1, 1, 1, 0, ''),
(162938, 'Teldrassil Sentinel', NULL, 0, 20, 20, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, '', 0, 1, 1, 1, 1, 1, 0, ''),
(162939, 'Teldrassil Sentinel', NULL, 0, 20, 20, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, '', 0, 1, 1, 1, 1, 1, 0, ''),
(162944, 'Teldrassil Sentinel', NULL, 0, 20, 20, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, '', 0, 1, 1, 1, 1, 1, 0, ''),
(162945, 'Teldrassil Sentinel', NULL, 0, 20, 20, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, '', 0, 1, 1, 1, 1, 1, 0, ''),
(162946, 'Teldrassil Sentinel', NULL, 0, 20, 20, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, '', 0, 1, 1, 1, 1, 1, 0, ''),
(162947, 'Teldrassil Sentinel', NULL, 0, 20, 20, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, '', 0, 1, 1, 1, 1, 1, 0, ''),
(162952, 'Fynoril', NULL, 0, 9, 9, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 0, 0, 0, '', 0, 0.96, 1, 1, 1, 1, 0, ''),
(162953, 'Olyndoril', NULL, 0, 9, 9, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 0, 0, 0, '', 0, 0.96, 1, 1, 1, 1, 0, ''),
(162954, 'Velasira', NULL, 0, 9, 9, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 0, 0, 0, '', 0, 0.96, 1, 1, 1, 1, 0, ''),
(162955, 'Shandrisar', NULL, 0, 9, 9, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 0, 0, 0, '', 0, 0.96, 1, 1, 1, 1, 0, ''),
(162964, 'Araathul', NULL, 85210, 6, 6, 0, 1638, 1, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 0, 0, 0, '', 0, 0.96, 1, 1, 1, 1, 0, ''),
(503140, 'Aemos Leafshield', 'Guardian Trainer', 930018, 5, 5, 0, 80, 49, 1, 1.14286, 20, 0, 2000, 2000, 1, 768, 2048, 0, 7, 134217728, 0, '', 0, 1.5, 1, 1, 1, 1, 2, ''),
(603420, 'Ysildora', 'Primalist Trainer', 930652, 5, 5, 0, 80, 49, 1, 1.14286, 20, 0, 2000, 2000, 8, 768, 2048, 0, 7, 134217728, 0, '', 0, 1.5, 1, 1, 1, 1, 2, '')
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `subname` = VALUES(`subname`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `exp` = VALUES(`exp`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`), `detection_range` = VALUES(`detection_range`), `rank` = VALUES(`rank`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `family` = VALUES(`family`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `AIName` = VALUES(`AIName`), `MovementType` = VALUES(`MovementType`), `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`), `ArmorModifier` = VALUES(`ArmorModifier`), `DamageModifier` = VALUES(`DamageModifier`), `RegenHealth` = VALUES(`RegenHealth`), `flags_extra` = VALUES(`flags_extra`), `ScriptName` = VALUES(`ScriptName`);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (4928, 46327, 46331, 47038, 50243, 50248, 50348, 161788, 161808, 162866, 162867, 162868, 162869, 162878, 162930, 162938, 162939, 162944, 162945, 162946, 162947, 162952, 162953, 162954, 162955, 162964, 503140, 603420);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(4928, 0, 53, 1, 1),
(46327, 0, 56, 1, 1),
(46331, 0, 56, 1, 1),
(47038, 0, 55, 1, 1),
(50243, 0, 55, 1, 1),
(50248, 0, 56, 1, 1),
(50348, 0, 56, 1, 1),
(161788, 0, 56, 1, 1),
(161808, 0, 9592, 0.5, 1),
(162866, 0, 55, 1, 1),
(162867, 0, 55, 1, 1),
(162868, 0, 56, 1, 1),
(162869, 0, 56, 1, 1),
(162878, 0, 55, 1, 1),
(162930, 0, 55, 1, 1),
(162938, 0, 4849, 1, 1),
(162939, 0, 4850, 1, 1),
(162944, 0, 4849, 1, 1),
(162945, 0, 4850, 1, 1),
(162946, 0, 4851, 1, 1),
(162947, 0, 4852, 1, 1),
(162952, 0, 55, 1, 1),
(162953, 0, 55, 1, 1),
(162954, 0, 56, 1, 1),
(162955, 0, 55, 1, 1),
(162964, 0, 16125, 1, 1),
(503140, 0, 55, 1, 1),
(603420, 0, 56, 1, 1);

-- Looks: rebuilds from footage or new designs (build/NOTES.md); the realm displays are not in the client.
DELETE FROM `creature_display_preset` WHERE `entry` IN (4928, 46327, 46331, 47038, 50243, 50248, 50348, 161788, 162866, 162867, 162868, 162869, 162878, 162930, 162952, 162953, 162954, 162955, 162964, 503140, 603420);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(4928, 53, 3, 0, 1, 2, 2, 3, 16, 4, 0, 0, 0, 0, 66199, 0, 66202, 66191, 66206, 66181, 0, 0),
(46327, 56, 4, 1, 1, 21, 3, 4, 16, 0, 0, 0, 0, 0, 142392, 142390, 142394, 142391, 142396, 142393, 0, 0),
(46331, 56, 4, 1, 1, 21, 3, 4, 16, 0, 0, 0, 0, 0, 142392, 142390, 142394, 142391, 142396, 142393, 0, 0),
(47038, 55, 4, 0, 1, 3, 2, 2, 18, 3, 0, 0, 0, 0, 142376, 142374, 142378, 142375, 142380, 142377, 0, 0),
(50243, 55, 4, 0, 1, 21, 0, 1, 0, 0, 0, 0, 22811, 0, 548, 13524, 13778, 0, 7300, 0, 0, 0),
(50248, 56, 4, 1, 8, 5, 0, 11, 27, 0, 0, 0, 4209, 0, 9676, 0, 0, 0, 0, 0, 0, 0),
(50348, 56, 4, 1, 8, 10, 3, 7, 4, 0, 0, 0, 10558, 0, 9679, 13416, 10565, 20533, 0, 10567, 11916, 0),
(161788, 56, 4, 1, 1, 14, 2, 4, 24, 0, 0, 71841, 71842, 0, 16459, 9472, 0, 6663, 0, 10735, 0, 0),
(162866, 55, 4, 0, 1, 1, 1, 3, 4, 0, 0, 0, 0, 0, 16896, 0, 0, 0, 0, 0, 0, 0),
(162867, 55, 4, 0, 1, 35, 1, 9, 4, 0, 0, 0, 0, 0, 9411, 11159, 13109, 11160, 0, 0, 0, 0),
(162868, 56, 4, 1, 1, 28, 6, 0, 19, 0, 0, 0, 0, 0, 127698, 0, 127693, 0, 0, 0, 0, 0),
(162869, 56, 4, 1, 1, 8, 0, 9, 3, 0, 0, 0, 0, 0, 5978, 11062, 11192, 11072, 0, 11063, 0, 0),
(162878, 55, 4, 0, 1, 2, 1, 3, 1, 0, 0, 0, 5424, 9863, 10910, 13289, 13298, 11160, 0, 670, 0, 0),
(162930, 55, 4, 0, 1, 4, 1, 0, 4, 3, 0, 0, 0, 0, 20624, 20636, 0, 20638, 20635, 14451, 0, 0),
(162952, 55, 4, 0, 1, 1, 3, 2, 5, 0, 0, 0, 0, 7900, 12990, 13518, 0, 1246, 0, 0, 0, 0),
(162953, 55, 4, 0, 1, 3, 2, 2, 1, 2, 0, 0, 0, 8551, 9404, 3026, 0, 11071, 0, 0, 0, 0),
(162954, 56, 4, 1, 1, 18, 4, 5, 19, 0, 0, 0, 0, 0, 166029, 166026, 166028, 166027, 166033, 0, 0, 0),
(162955, 55, 4, 0, 1, 5, 3, 5, 16, 2, 0, 0, 0, 0, 34544, 0, 66165, 66150, 0, 0, 0, 0),
(162964, 16125, 11, 0, 2, 29, 1, 4, 4, 0, 0, 0, 14070, 0, 24918, 24785, 0, 0, 24922, 0, 0, 0),
(503140, 55, 4, 0, 1, 1, 0, 1, 3, 0, 0, 0, 146140, 0, 29662, 29663, 29664, 29665, 0, 29666, 0, 0),
(603420, 56, 4, 1, 1, 2, 3, 2, 3, 0, 0, 0, 106201, 0, 106196, 106195, 106194, 106197, 106192, 106193, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (4928, 46327, 46331, 47038, 50243, 50248, 50348, 161788, 162938, 162939, 162944, 162945, 162946, 162947, 503140, 603420);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(4928, 1, 2075766, 0, 0),
(46327, 1, 5956, 0, 0),
(46331, 1, 6219, 0, 0),
(47038, 1, 2901, 0, 0),
(50243, 1, 899, 0, 0),
(50248, 1, 1728, 0, 0),
(50348, 1, 5201, 0, 0),
(161788, 1, 937, 0, 0),
(162938, 1, 5598, 0, 2550),
(162939, 1, 5598, 0, 2550),
(162944, 1, 5598, 0, 2550),
(162945, 1, 5598, 0, 2550),
(162946, 1, 5598, 0, 2550),
(162947, 1, 5598, 0, 2550),
(503140, 1, 923, 2222, 0),
(603420, 1, 5393, 0, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (4928, 50243, 50248, 162938, 162939, 162944, 162945, 162946, 162947, 503140, 603420);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(4928, 0, 0, 0, 0, 0, 0, ''),
(50243, 0, 0, 0, 0, 0, 0, ''),
(50248, 0, 0, 0, 1, 0, 0, ''),
(162938, 0, 0, 0, 1, 0, 0, ''),
(162939, 0, 0, 0, 1, 0, 0, ''),
(162944, 0, 0, 0, 1, 0, 0, ''),
(162945, 0, 0, 0, 1, 0, 0, ''),
(162946, 0, 0, 0, 1, 0, 0, ''),
(162947, 0, 0, 0, 1, 0, 0, ''),
(503140, 0, 0, 0, 0, 0, 0, ''),
(603420, 0, 0, 0, 0, 0, 0, '');

DELETE FROM `creature_default_trainer` WHERE `CreatureId` IN (4928, 46331, 50243, 50248, 50348, 503140, 603420);
INSERT INTO `creature_default_trainer` (`CreatureId`, `TrainerId`) VALUES
(4928, 900033),
(46331, 92),
(50243, 900029),
(50248, 900024),
(50348, 900024),
(503140, 900018),
(603420, 900031);

-- Trade lists copied from the stock Darnassus / Exodar analogues 6298, 6300 and 17222 (ESTIMATE).
DELETE FROM `npc_vendor` WHERE `entry` IN (46327, 46331, 47038);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(46327, 0, 2880, 0, 0, 0, 0),
(46327, 0, 2901, 0, 0, 0, 0),
(46327, 0, 3466, 0, 0, 0, 0),
(46327, 0, 3857, 0, 0, 0, 0),
(46327, 0, 5956, 0, 0, 0, 0),
(46327, 0, 18567, 0, 0, 0, 0),
(46331, 0, 2880, 0, 0, 0, 0),
(46331, 0, 2901, 0, 0, 0, 0),
(46331, 0, 3466, 0, 0, 0, 0),
(46331, 0, 4357, 4, 10800, 0, 0),
(46331, 0, 4361, 2, 10800, 0, 0),
(46331, 0, 4363, 1, 10800, 0, 0),
(46331, 0, 4364, 4, 10800, 0, 0),
(46331, 0, 4371, 2, 10800, 0, 0),
(46331, 0, 4382, 1, 10800, 0, 0),
(46331, 0, 4389, 1, 3600, 0, 0),
(46331, 0, 4399, 0, 0, 0, 0),
(46331, 0, 4400, 0, 0, 0, 0),
(46331, 0, 4404, 2, 10800, 0, 0),
(46331, 0, 5956, 0, 0, 0, 0),
(46331, 0, 10647, 0, 0, 0, 0),
(46331, 0, 10648, 0, 0, 0, 0),
(46331, 0, 39684, 0, 0, 0, 0),
(46331, 0, 40533, 0, 0, 0, 0),
(47038, 0, 2880, 0, 0, 0, 0),
(47038, 0, 2901, 0, 0, 0, 0),
(47038, 0, 3466, 0, 0, 0, 0),
(47038, 0, 3857, 0, 0, 0, 0),
(47038, 0, 20815, 0, 0, 0, 0),
(47038, 0, 20824, 0, 0, 0, 0);

-- Gossip texts from the realm npc cache.
DELETE FROM `npc_text` WHERE `ID` IN (85180, 85210, 205915, 305915);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`, `em0_0`, `em0_1`, `VerifiedBuild`) VALUES
(85180, 'The worst crime you can imagine: a spell of arcane magic!$b$b<The thaumaturge’s sarcasm is obvious despite his nerves. The Sentinels guarding him keep their brows knit in furious scowls.>$b$bAfter the “accident” at the Well of Eternity and Azshara’s betrayal with her Highborne, arcane magic was cast out; its practitioners were hunted down and exiled. Many took to the seas and vanished far to the east. Others stayed behind and renounced their convictions. But a few of us feigned submission while continuing our practices in secret.$b$bA knife is only as good or as evil as the one who wields it! Why condemn an entire school of magic for the crimes of a few fools?$b$bAnyway, what can I say; curiosity got the better of me. Or ambition. The last ritual I attempted went wrong. Terribly wrong: someone died because of the arcane energies I unleashed. I turned myself in to the Sentinels, you know?$b$b', 'The worst crime you can imagine: a spell of arcane magic!$b$b<The thaumaturge’s sarcasm is obvious despite his nerves. The Sentinels guarding him keep their brows knit in furious scowls.>$b$bAfter the “accident” at the Well of Eternity and Azshara’s betrayal with her Highborne, arcane magic was cast out; its practitioners were hunted down and exiled. Many took to the seas and vanished far to the east. Others stayed behind and renounced their convictions. But a few of us feigned submission while continuing our practices in secret.$b$bA knife is only as good or as evil as the one who wields it! Why condemn an entire school of magic for the crimes of a few fools?$b$bAnyway, what can I say; curiosity got the better of me. Or ambition. The last ritual I attempted went wrong. Terribly wrong: someone died because of the arcane energies I unleashed. I turned myself in to the Sentinels, you know?$b$b', 0, 0, 1, 0, 0, 0),
(85210, 'Greetings, $C. This place has a unique charm, wouldn’t you agree?$b$bIt is my first time setting foot in Teldrassil, and I can scarcely keep my breath with every step I take. The kaldorei people display not only wisdom, but also ingenuity and tenacity. This tree is a monument to their resilience.$b$bPerhaps, once I have earned the trust of their folk, I may dare to delve deeper into the worship of Elune, and the nature of the goddess. We draenei follow the Light and its emissaries, the Naaru, with blind devotion. But Elune… there is something about her that fascinates me. She is tied to the Light, of that I have little doubt, yet hers is a Light that is gentle and soft, rather than commanding and fierce.$b$bOn the world from which I hail, Draenor, there were civilizations that also paid homage to the moons. And it always seemed to me that there was a feminine energy woven into them.$b$bI do not believe that is coincidence.$b$b', 'Greetings, $C. This place has a unique charm, wouldn’t you agree?$b$bIt is my first time setting foot in Teldrassil, and I can scarcely keep my breath with every step I take. The kaldorei people display not only wisdom, but also ingenuity and tenacity. This tree is a monument to their resilience.$b$bPerhaps, once I have earned the trust of their folk, I may dare to delve deeper into the worship of Elune, and the nature of the goddess. We draenei follow the Light and its emissaries, the Naaru, with blind devotion. But Elune… there is something about her that fascinates me. She is tied to the Light, of that I have little doubt, yet hers is a Light that is gentle and soft, rather than commanding and fierce.$b$bOn the world from which I hail, Draenor, there were civilizations that also paid homage to the moons. And it always seemed to me that there was a feminine energy woven into them.$b$bI do not believe that is coincidence.$b$b', 0, 0, 1, 0, 0, 0),
(205915, 'Teldrassil is in pain, $N.  A seething corruption leaks into the earths here, tainting the soils and spoiling the foliage. As Primalists, we are deeply attuned to this feeling.   I shudder to think of what will become of our home if it persists, but I also know that we can''t stand idly by and allow it to take root.  Let us commune with the earth, $N. I can help you.', 'Teldrassil is in pain, $N.  A seething corruption leaks into the earths here, tainting the soils and spoiling the foliage. As Primalists, we are deeply attuned to this feeling.   I shudder to think of what will become of our home if it persists, but I also know that we can''t stand idly by and allow it to take root.  Let us commune with the earth, $N. I can help you.', 0, 0, 1, 1, 1, 0),
(305915, 'Teldrassil''s pain is felt only by Primalists, $C. You cannot commune with the corrupted earth as we can.', 'Teldrassil''s pain is felt only by Primalists, $C. You cannot commune with the corrupted earth as we can.', 0, 0, 1, 0, 0, 0);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (85180, 85210, 930652);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(85180, 85180),
(85210, 85210),
(930652, 205915),
(930652, 305915);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 930652;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`) VALUES
(930652, 0, 3, 'I seek training as a Primalist.', 0, 5, 16, 0, 0, 0, 0, '', 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (14, 15) AND `SourceGroup` = 930652;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(14, 930652, 205915, 0, 0, 15, 0, 1073741824, 0, 0, 0, 0, 0, '', 'Ysildora: show gossip text if player is a Primalist'),
(14, 930652, 305915, 0, 0, 15, 0, 1073741824, 0, 0, 1, 0, 0, '', 'Ysildora: show gossip text if player is not a Primalist'),
(15, 930652, 0, 0, 0, 15, 0, 1073741824, 0, 0, 0, 0, 0, '', 'Ysildora: show gossip option if player is a Primalist'),
(15, 930652, 0, 0, 10, 15, 0, 512, 0, 0, 0, 0, 0, '', 'Wildcard Hero: training option at every class trainer');

-- Spawns. Positions from CoA live and beta footage (ROUGH) or chosen by analogy (ESTIMATE).
DELETE FROM `creature` WHERE `guid` BETWEEN 9007710 AND 9007741;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(9007710, 161808, 1, 0, 0, 1, 1, 0, 10738, 548, 1394.9, 2.1, 300, 5, 0, 1, 0, 1, 0, 0, 0, '', NULL, 0, 'CoA Withered Treant: VLGbdNvP5O8 0:14:52 (ROUGH)'),
(9007711, 161808, 1, 0, 0, 1, 1, 0, 10755, 545, 1395.96, 4.4, 300, 5, 0, 1, 0, 1, 0, 0, 0, '', NULL, 0, 'CoA Withered Treant: ynaseoH-ToQ 0:52:16, beta (ROUGH)'),
(9007712, 161808, 1, 0, 0, 1, 1, 0, 10770, 508, 1403.84, 0.9, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Withered Treant: outpost hall, fGNEWbBTCIk 0:24:40 (ROUGH)'),
(9007713, 161808, 1, 0, 0, 1, 1, 0, 10827, 513, 1396.18, 3.6, 300, 5, 0, 1, 0, 1, 0, 0, 0, '', NULL, 0, 'CoA Withered Treant: fGNEWbBTCIk 0:21:54 (ROUGH)'),
(9007714, 161808, 1, 0, 0, 1, 1, 0, 10815, 482, 1394.75, 5.3, 300, 5, 0, 1, 0, 1, 0, 0, 0, '', NULL, 0, 'CoA Withered Treant: fGNEWbBTCIk 0:22:44 (ROUGH)'),
(9007715, 161808, 1, 0, 0, 1, 1, 0, 10834, 484, 1396.14, 1.7, 300, 3, 0, 1, 0, 1, 0, 0, 0, '', NULL, 0, 'CoA Withered Treant: fGNEWbBTCIk 0:22:48 (ROUGH)'),
(9007716, 161808, 1, 0, 0, 1, 1, 0, 10752.8, 472.8, 1396.19, 0.3, 300, 3, 0, 1, 0, 1, 0, 0, 0, '', NULL, 0, 'CoA Withered Treant: fGNEWbBTCIk 0:24:34 (ROUGH)'),
(9007717, 161808, 1, 0, 0, 1, 1, 0, 10720, 452, 1410.41, 4.9, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Withered Treant: ynaseoH-ToQ 0:54:16, beta (ROUGH)'),
(9007718, 161788, 1, 0, 0, 1, 1, 1, 10775.7, 494.4, 1403.84, 1.35, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Carrion Disciple: outpost hall, fGNEWbBTCIk 0:24:40 (ROUGH)'),
(9007719, 161788, 1, 0, 0, 1, 1, 1, 10773.8, 494.6, 1403.84, 1.35, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Carrion Disciple: outpost hall, fGNEWbBTCIk 0:24:40 (ROUGH)'),
(9007720, 161788, 1, 0, 0, 1, 1, 1, 10818, 503, 1396.14, 4, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Carrion Disciple: Gilgaen camp, fGNEWbBTCIk 0:22:44 (ROUGH)'),
(9007721, 161788, 1, 0, 0, 1, 1, 1, 10814, 498, 1396.12, 0.9, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Carrion Disciple: Gilgaen camp, fGNEWbBTCIk 0:22:44 (ROUGH)'),
(9007722, 50248, 1, 0, 0, 1, 1, 1, 9952, 889, 1316.62, 2.1, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Mydira: druid tower pool, j1IALEURrI8 1:40:44 (ROUGH)'),
(9007723, 50243, 1, 0, 0, 1, 1, 1, 9962.5, 902, 1316.62, 3.14, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Alasha''anir Vilebite: druid tower, j1IALEURrI8 1:40:36 (PROBABLE)'),
(9007724, 503140, 1, 0, 0, 1, 1, 1, 9787, 963, 1306.76, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Aemos Leafshield: house ramp, j1IALEURrI8 1:48:09 (ROUGH)'),
(9007725, 603420, 1, 0, 0, 1, 1, 1, 9895, 884, 1306.19, 2.63, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Ysildora: Dolanaar (ESTIMATE, never seen)'),
(9007726, 162964, 1, 0, 0, 1, 1, 0, 9882, 885.5, 1306.6, 5.2, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Araathul: moonwell rim, y-vVgqrsw4M 1:02:29, j1IALEURrI8 1:45:45 (ROUGH)'),
(9007727, 162867, 1, 0, 0, 1, 1, 0, 9830.9, 944.2, 1306.58, 4.44, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Myrthas: seated, j1IALEURrI8 4:26:48 (ROUGH)'),
(9007728, 162869, 1, 0, 0, 1, 1, 0, 9802, 960, 1306.13, 5.5, 300, 2, 0, 1, 0, 1, 0, 0, 0, '', NULL, 0, 'CoA Nymira: y-vVgqrsw4M 0:42:11, beta (ROUGH)'),
(9007729, 162866, 1, 0, 0, 1, 1, 0, 9837, 938, 1306.56, 2.06, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Elandor: j1IALEURrI8 4:26:47 orange-robed figure (ROUGH)'),
(9007730, 162868, 1, 0, 0, 1, 1, 0, 9794.2, 963.7, 1306.15, 5.36, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Aelyndra: Dolanaar (ESTIMATE)'),
(9007731, 162952, 1, 0, 0, 1, 1, 0, 9862, 912.5, 1306.02, 0.79, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Fynoril: Dolanaar (ESTIMATE)'),
(9007732, 162953, 1, 0, 0, 1, 1, 0, 9863.8, 914.3, 1306.03, 3.93, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Olyndoril: Dolanaar (ESTIMATE)'),
(9007733, 162954, 1, 0, 0, 1, 1, 0, 9878, 952, 1307.53, 3.3, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Velasira: Dolanaar (ESTIMATE)'),
(9007734, 162955, 1, 0, 0, 1, 1, 0, 9851, 822, 1308.92, 4.88, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Shandrisar: Dolanaar (ESTIMATE)'),
(9007735, 162878, 1, 0, 0, 1, 1, 0, 9808, 936, 1306.6, 2.55, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Larethion: Dolanaar (ESTIMATE)'),
(9007736, 162930, 1, 0, 0, 1, 1, 0, 9885, 980, 1312.28, 4.71, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Highborne Vaelthir: Dolanaar guard tower (ESTIMATE)'),
(9007737, 162938, 1, 0, 0, 1, 1, 1, 9888, 976.5, 1312.28, 2.28, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Teldrassil Sentinel: guards Vaelthir (ESTIMATE)'),
(9007738, 162939, 1, 0, 0, 1, 1, 1, 9882, 976.5, 1312.28, 0.86, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Teldrassil Sentinel: guards Vaelthir (ESTIMATE)'),
(9007739, 4928, 1, 0, 0, 1, 1, 1, 9797.5, 1001, 1305.88, 3.9, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Grimaxe Ironbough: j1IALEURrI8 1:48:09 nameplate (ROUGH)'),
(9007740, 162947, 1, 0, 0, 1, 1, 1, 9672, 1036, 1276.24, 5.9, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Teldrassil Sentinel: crater barricades, y-vVgqrsw4M 0:42:46 (ESTIMATE)'),
(9007741, 50348, 1, 0, 0, 1, 1, 1, 10452, 792, 1322.69, 3.6, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Dracise: Shadowglen, Aldrassil ground floor (ESTIMATE, never seen)');

DELETE FROM `creature_addon` WHERE `guid` IN (9007727);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9007727, 0, 0, 5, 0, 0, 0, '');

-- Shadowglen props beside Conservator Ilthalaine (realm gameobject cache; atlas positions).
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `AIName`, `ScriptName`)
VALUES
(600526, 5, 8616, 'Nelf Banner Prop', '', '', '', 1, '', ''),
(600527, 5, 85148, 'Bush Prop', '', '', '', 1, '', ''),
(600531, 5, 257, 'Vase Prop', '', '', '', 1, '', ''),
(600532, 5, 256, 'Vase Prop 2', '', '', '', 1, '', '')
ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `IconName` = VALUES(`IconName`), `castBarCaption` = VALUES(`castBarCaption`), `unk1` = VALUES(`unk1`), `size` = VALUES(`size`), `AIName` = VALUES(`AIName`), `ScriptName` = VALUES(`ScriptName`);

DELETE FROM `gameobject` WHERE `guid` BETWEEN 9007710 AND 9007713;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(9007710, 600526, 1, 0, 0, 1, 1, 10311.2, 819.8, 1326.52, 0, 0, 0, 0, 1, 300, 100, 1, '', NULL, 'CoA Nelf Banner Prop: Shadowglen, atlas position (PROBABLE)'),
(9007711, 600527, 1, 0, 0, 1, 1, 10309.3, 818.7, 1326.69, 0, 0, 0, 0, 1, 300, 100, 1, '', NULL, 'CoA Bush Prop: Shadowglen, atlas position (PROBABLE)'),
(9007712, 600531, 1, 0, 0, 1, 1, 10309, 820.4, 1326.58, 0, 0, 0, 0, 1, 300, 100, 1, '', NULL, 'CoA Vase Prop: Shadowglen, atlas position (PROBABLE)'),
(9007713, 600532, 1, 0, 0, 1, 1, 10309.9, 820.5, 1326.54, 0, 0, 0, 0, 1, 300, 100, 1, '', NULL, 'CoA Vase Prop 2: Shadowglen, atlas position (PROBABLE)');
