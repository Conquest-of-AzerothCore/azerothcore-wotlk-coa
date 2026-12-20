-- The last days of the Fading Light, from Restless Still through In Solemn Remembrance.
-- Dialogue options connect the recovered NPC replies. See evidence/azshara.md for reconstructed parts.
-- During the departure, object visibility applies to fixed spawns only. The personal cast lasts 22.8 s.
DELETE FROM `creature_queststarter` WHERE `quest` IN (85021, 85023, 85024, 85025, 85026, 85028, 85029, 85031);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(916188, 85021),
(916182, 85023),
(916182, 85024),
(916188, 85029),
(916183, 85025),
(916188, 85031),
(916196, 85026),
(916199, 85028);

DELETE FROM `creature_questender` WHERE `quest` IN (85021, 85023, 85024, 85025, 85026, 85029, 85031);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(916182, 85021),
(916182, 85023),
(916188, 85024),
(916188, 85029),
(916188, 85025),
(916196, 85031),
(916196, 85026);

DELETE FROM `gameobject_questender` WHERE `quest` IN (85028);
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(86540, 85028);

INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`, `unit_flags`, `unit_flags2`, `rank`, `type`, `family`, `type_flags`, `HealthModifier`, `ManaModifier`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `flags_extra`, `AIName`, `lootid`, `mingold`, `maxgold`, `speed_run`) VALUES
(916288, 'High Priestess Aerithel Sorrowsong', 'Caretaker of the Fading Light', 184517, 55, 55, 35, 1, 1, 768, 2048, 0, 7, 0, 0, 5.0, 6.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916283, 'Groundskeeper Theladrin', 'Caretaker of the Fading Light', 0, 45, 45, 35, 0, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916282, 'Priestess Ir''lynn', 'Caretaker of the Fading Light', 0, 50, 50, 35, 0, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916281, 'Priestess Filaria', 'Caretaker of the Fading Light', 0, 50, 50, 35, 0, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916277, 'Groundskeeper Dalenian', 'Caretaker of the Fading Light', 0, 50, 50, 35, 0, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916287, 'Acolyte Leniara', 'Caretaker of the Fading Light', 0, 45, 45, 35, 0, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916280, 'Acolyte Thiandris', 'Caretaker of the Fading Light', 0, 45, 45, 35, 0, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916291, 'Acolyte Andriel', 'Caretaker of the Fading Light', 0, 45, 45, 35, 0, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916196, 'High Priestess Ir''lynn', 'Caretaker of the Fading Light', 184518, 50, 50, 35, 3, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, '', 0, 0, 0, 1.14286),
(916199, 'Groundskeeper Theladrin', 'Caretaker of the Fading Light', 184519, 45, 45, 35, 3, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, '', 0, 0, 0, 1.14286),
(916197, 'Groundskeeper Theladrin', 'Caretaker of the Fading Light', 184521, 45, 45, 35, 1, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, '', 0, 0, 0, 1.14286),
(916198, 'Priestess Filaria', 'Caretaker of the Fading Light', 184520, 50, 50, 35, 1, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, '', 0, 0, 0, 1.14286),
(97530, 'Aerithel Sorrowsong', NULL, 0, 54, 54, 21, 0, 8, 0, 2048, 1, 6, 204, 1, 8.0, 6.0, 1.25, 2000, 2000, 0, 'SmartAI', 97530, 85, 402, 1.14286),
(629238, 'Ghost of Aerithel', NULL, 0, 1, 1, 35, 0, 1, 33554944, 2048, 0, 6, 224, 1, 0.9, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 0.6),
(87471, 'Arcanist Drienna', 'Thel''dralor Spirit', 184503, 53, 53, 35, 1, 8, 768, 2048, 1, 6, 0, 0, 0.93, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916176, 'Shimmering Spirit', NULL, 184505, 46, 46, 35, 1, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286) AS incoming
ON DUPLICATE KEY UPDATE
  `name` = incoming.`name`,
  `subname` = incoming.`subname`,
  `gossip_menu_id` = incoming.`gossip_menu_id`,
  `minlevel` = incoming.`minlevel`,
  `maxlevel` = incoming.`maxlevel`,
  `faction` = incoming.`faction`,
  `npcflag` = incoming.`npcflag`,
  `unit_class` = incoming.`unit_class`,
  `unit_flags` = incoming.`unit_flags`,
  `unit_flags2` = incoming.`unit_flags2`,
  `rank` = incoming.`rank`,
  `type` = incoming.`type`,
  `family` = incoming.`family`,
  `type_flags` = incoming.`type_flags`,
  `HealthModifier` = incoming.`HealthModifier`,
  `ManaModifier` = incoming.`ManaModifier`,
  `DamageModifier` = incoming.`DamageModifier`,
  `BaseAttackTime` = incoming.`BaseAttackTime`,
  `RangeAttackTime` = incoming.`RangeAttackTime`,
  `flags_extra` = incoming.`flags_extra`,
  `AIName` = incoming.`AIName`,
  `lootid` = incoming.`lootid`,
  `mingold` = incoming.`mingold`,
  `maxgold` = incoming.`maxgold`,
  `speed_run` = incoming.`speed_run`;

INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `gossip_menu_id`, `type`, `rank`, `HealthModifier`, `DamageModifier`, `unit_flags`, `dynamicflags`, `type_flags`, `flags_extra`, `CreatureImmunitiesId`, `lootid`, `AIName`, `VerifiedBuild`, `unit_class`, `BaseAttackTime`, `RangeAttackTime`, `unit_flags2`) VALUES
(765347, 'Speak with Priestess Filaria', NULL, 1, 1, 35, 0, 0, 10, 0, 1, 1, 33554944, 0, 0, 128, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(765348, 'Give Filaria the focus', NULL, 1, 1, 35, 0, 0, 10, 0, 1, 1, 33554944, 0, 0, 128, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(765349, 'Commune with the Shimmering Spirit', NULL, 1, 1, 35, 0, 0, 10, 0, 1, 1, 33554944, 0, 0, 128, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(765350, 'Speak with Aerithel', NULL, 1, 1, 35, 0, 0, 10, 0, 1, 1, 33554944, 0, 0, 128, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(765351, 'See the caretakers to safety', NULL, 1, 1, 35, 0, 0, 10, 0, 1, 1, 33554944, 0, 0, 128, 0, 0, '', 12340, 1, 2000, 2000, 2048) AS incoming
ON DUPLICATE KEY UPDATE
  `name` = incoming.`name`,
  `subname` = incoming.`subname`,
  `minlevel` = incoming.`minlevel`,
  `maxlevel` = incoming.`maxlevel`,
  `faction` = incoming.`faction`,
  `npcflag` = incoming.`npcflag`,
  `gossip_menu_id` = incoming.`gossip_menu_id`,
  `type` = incoming.`type`,
  `rank` = incoming.`rank`,
  `HealthModifier` = incoming.`HealthModifier`,
  `DamageModifier` = incoming.`DamageModifier`,
  `unit_flags` = incoming.`unit_flags`,
  `dynamicflags` = incoming.`dynamicflags`,
  `type_flags` = incoming.`type_flags`,
  `flags_extra` = incoming.`flags_extra`,
  `CreatureImmunitiesId` = incoming.`CreatureImmunitiesId`,
  `lootid` = incoming.`lootid`,
  `AIName` = incoming.`AIName`,
  `VerifiedBuild` = incoming.`VerifiedBuild`,
  `unit_class` = incoming.`unit_class`,
  `BaseAttackTime` = incoming.`BaseAttackTime`,
  `RangeAttackTime` = incoming.`RangeAttackTime`,
  `unit_flags2` = incoming.`unit_flags2`;

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (87471, 97530, 629238, 765347, 765348, 765349, 765350, 765351, 916176, 916196, 916197, 916198, 916199, 916277, 916280, 916281, 916282, 916283, 916287, 916288, 916291);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(916288, 0, 56, 1, 1.0),
(916283, 0, 55, 1, 1.0),
(916282, 0, 56, 1, 1.0),
(916281, 0, 56, 1, 1.0),
(916277, 0, 55, 1, 1.0),
(916287, 0, 56, 1, 1.0),
(916280, 0, 56, 1, 1.0),
(916291, 0, 56, 1, 1.0),
(916196, 0, 56, 1, 1.0),
(916199, 0, 55, 1, 1.0),
(916197, 0, 55, 1, 1.0),
(916198, 0, 56, 1, 1.0),
(97530, 0, 56, 1, 1.0),
(629238, 0, 56, 1, 1.0),
(87471, 0, 56, 1, 1.0),
(916176, 0, 146, 1, 1.0),
(765347, 0, 11686, 1, 1.0),
(765348, 0, 11686, 1, 1.0),
(765349, 0, 11686, 1, 1.0),
(765350, 0, 11686, 1, 1.0),
(765351, 0, 11686, 1, 1.0);

DELETE FROM `creature_display_preset` WHERE `entry` IN (87471, 97530, 629238, 916196, 916197, 916198, 916199, 916277, 916280, 916281, 916282, 916283, 916287, 916288, 916291);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(916288, 56, 4, 1, 5, 0, 2, 5, 4, 6, 0, 145350, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(916283, 55, 4, 0, 11, 0, 1, 3, 4, 4, 0, 0, 2679, 5260, 165955, 8590, 165961, 11704, 20635, 157891, 0, 0),
(916282, 56, 4, 1, 5, 2, 1, 7, 5, 4, 0, 0, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(916281, 56, 4, 1, 5, 1, 3, 0, 6, 6, 0, 0, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(916277, 55, 4, 0, 11, 2, 3, 4, 6, 3, 0, 0, 0, 5260, 165955, 8590, 165879, 3797, 14382, 157891, 0, 0),
(916287, 56, 4, 1, 5, 0, 5, 2, 0, 3, 0, 0, 2679, 5260, 165939, 165956, 25111, 14895, 20648, 0, 20695, 0),
(916280, 56, 4, 1, 5, 2, 3, 7, 1, 4, 0, 0, 2679, 5260, 165939, 165956, 25111, 14895, 20648, 0, 20695, 0),
(916291, 56, 4, 1, 5, 0, 2, 3, 5, 3, 0, 0, 2679, 5260, 165939, 165956, 25111, 14895, 20648, 0, 20604, 0),
(916196, 56, 4, 1, 5, 2, 1, 7, 5, 4, 0, 0, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(916199, 55, 4, 0, 11, 0, 1, 3, 4, 4, 0, 0, 2679, 5260, 165955, 8590, 165961, 11704, 20635, 157891, 0, 0),
(916197, 55, 4, 0, 11, 0, 1, 3, 4, 4, 0, 0, 2679, 5260, 165955, 8590, 165961, 11704, 20635, 157891, 0, 0),
(916198, 56, 4, 1, 5, 1, 3, 0, 6, 6, 0, 0, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(97530, 56, 4, 1, 5, 0, 2, 5, 4, 6, 0, 145350, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(629238, 56, 4, 1, 5, 0, 2, 5, 4, 6, 0, 145350, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(87471, 56, 4, 1, 8, 6, 4, 4, 0, 7, 0, 20637, 24095, 0, 24090, 24092, 24091, 24096, 24093, 24094, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (97530, 916288);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(916288, 1, 0, 34206, 0),
(97530, 1, 0, 34206, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (87471, 97530, 629238, 916198, 916288);
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`, `emote`, `auras`) VALUES
(916288, 0, 1, 0, NULL),
(916198, 0, 1, 0, NULL),
(97530, 0, 1, 0, '30987'),
(629238, 0, 1, 0, '22650'),
(87471, 0, 1, 0, '30987');

DELETE FROM `spell_dbc` WHERE `ID` IN (1844305, 1844306, 1844307, 1844308, 1844309, 1844310);
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `ImplicitTargetA_1`, `EffectMiscValue_1`, `SchoolMask`, `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1844305, 384, 1, 1, -1, 90, 1, 765347, 1, 'Speak with Priestess Filaria', 16712190),
(1844306, 384, 1, 1, -1, 90, 1, 765348, 1, 'Give Filaria the focus', 16712190),
(1844307, 384, 1, 1, -1, 90, 1, 765349, 1, 'Commune with the Shimmering Spirit', 16712190),
(1844308, 384, 1, 1, -1, 90, 1, 765350, 1, 'Speak with Aerithel', 16712190),
(1844309, 384, 1, 11, -1, 90, 25, 765351, 1, 'See the caretakers to safety', 16712190),
(1844310, 384, 1, 1, -1, 90, 1, 87471, 1, 'Ask Arcanist Drienna', 16712190);

DELETE FROM `spell_dbc` WHERE `ID` IN (1844311, 1844312, 1844313, 1844314, 1844315);
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `DurationIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `ImplicitTargetA_1`, `EffectAura_1`, `EffectMiscValue_1`, `SchoolMask`, `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1844311, 384, 1, 63, 1, -1, 6, 1, 261, 1025, 1, 'A Bitter End - Farewell', 16712190),
(1844312, 384, 1, 22, 1, -1, 6, 1, 4, 0, 1, 'Voices Beyond the Veil - Focus', 16712190),
(1844313, 384, 1, 21, 1, -1, 6, 1, 261, 16385, 1, 'When Light Fades - The altar', 16712190),
(1844314, 384, 1, 21, 1, -1, 6, 1, 261, 1, 1, 'A Bitter End - The gathering', 16712190),
(1844315, 384, 1, 21, 1, -1, 6, 1, 261, 1, 1, 'In Solemn Remembrance - The chest', 16712190);

DELETE FROM `spell_area` WHERE `spell` IN (1844313, 1844314, 1844315);
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(1844313, 16, 85026, 85026, 0, 0, 2, 1, 10, 10),
(1844314, 16, 85031, 85031, 0, 0, 2, 1, 8, 8),
(1844315, 16, 85028, 85028, 0, 0, 2, 1, 10, 10);

DELETE FROM `creature` WHERE `guid` IN (12844000, 12844001, 12844002, 12844003, 12844004, 12844005, 12844100, 12844101, 12844102, 12844103, 12844104, 12844105, 12844106, 12844107);
INSERT INTO `creature` (`guid`, `id`, `map`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `MovementType`, `Comment`) VALUES
(12844000, 87471, 1, 1, 0, 2473.49, -6846.8, 103.028, 1.4, 120, 0, 'Drienna above the Spitelash camp'),
(12844001, 916196, 1, 1, 0, 4654.29, -7052.53, 104.012, 3.71, 120, 0, 'Ir’lynn after the farewell'),
(12844002, 916199, 1, 1, 0, 4659.58, -7058.54, 104.301, 3.52, 120, 2, 'Theladrin retraces the vigil'),
(12844003, 916198, 1, 1, 0, 4656.29, -7049.02, 104.358, 4.12, 120, 0, 'Filaria beside Ir’lynn'),
(12844004, 97530, 1, 16384, 1, 4814.28, -7055.13, 98.619, 1.57, 90, 0, 'Aerithel between the candles'),
(12844005, 916197, 1, 1, 0, 4650.85, -7051.66, 103.966, 0.674, 120, 0, 'Theladrin faces the altar beside the priestesses'),
(12844100, 916288, 1, 1, 1, 4792.24, -6825.4, 90.356, 3.92, 120, 0, 'Farewell at the edge of the Remnants'),
(12844101, 916283, 1, 1, 0, 4793.5, -6828.1, 90.268, 2.04, 120, 0, 'Farewell at the edge of the Remnants'),
(12844102, 916282, 1, 1, 0, 4794.5, -6823.25, 90.314, 3.98, 120, 0, 'Farewell at the edge of the Remnants'),
(12844103, 916281, 1, 1, 0, 4795.4, -6829.4, 90.218, 2.23, 120, 0, 'Farewell at the edge of the Remnants'),
(12844104, 916277, 1, 1, 0, 4796.31, -6826.27, 90.184, 2.92, 120, 0, 'Farewell at the edge of the Remnants'),
(12844105, 916287, 1, 1, 0, 4797.56, -6829.9, 90.166, 2.46, 120, 0, 'Farewell at the edge of the Remnants'),
(12844106, 916280, 1, 1, 0, 4796.9, -6832.1, 90.109, 2.08, 120, 0, 'Farewell at the edge of the Remnants'),
(12844107, 916291, 1, 1, 0, 4792.76, -6821.4, 90.436, 4.49, 120, 0, 'Farewell at the edge of the Remnants');

-- The two visits to the heart share a single vigil. The priestess and widower are never visible together.
UPDATE `creature` SET `MovementType` = 2 WHERE `guid` = 12840011 AND `id` = 916188 AND `map` = 1;

DELETE FROM `waypoint_data` WHERE `id` IN (128400110);
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`) VALUES
(128400110, 1, 4659.58, -7058.54, 104.301, 3.52, 16000, 0),
(128400110, 2, 4654.6, -7059.64, 103.994, NULL, 0, 0),
(128400110, 3, 4651.19, -7057.47, 103.937, NULL, 0, 0),
(128400110, 4, 4649.28, -7057.1, 103.994, NULL, 0, 0),
(128400110, 5, 4647.17, -7057.63, 104.002, NULL, 0, 0),
(128400110, 6, 4642.15, -7059.71, 103.779, NULL, 0, 0),
(128400110, 7, 4637.2, -7059.19, 103.637, NULL, 0, 0),
(128400110, 8, 4633.14, -7055.78, 103.565, NULL, 0, 0),
(128400110, 9, 4631.04, -7051.79, 103.427, NULL, 0, 0),
(128400110, 10, 4630.57, -7046.36, 103.684, NULL, 0, 0),
(128400110, 11, 4631.23, -7042.52, 103.88, NULL, 0, 0),
(128400110, 12, 4632.79, -7040.12, 103.953, NULL, 0, 0),
(128400110, 13, 4635.39, -7038.2, 103.885, NULL, 0, 0),
(128400110, 14, 4638.42, -7037.26, 103.892, NULL, 0, 0),
(128400110, 15, 4640.34, -7035.76, 103.908, NULL, 0, 0),
(128400110, 16, 4640.99, -7034.1, 103.943, 6.237, 5000, 0),
(128400110, 17, 4639.87, -7032.97, 104.003, NULL, 0, 0),
(128400110, 18, 4638.05, -7033.31, 103.908, NULL, 0, 0),
(128400110, 19, 4635.01, -7034.08, 103.82, NULL, 0, 0),
(128400110, 20, 4632.32, -7032.95, 103.924, NULL, 0, 0),
(128400110, 21, 4630.73, -7031.28, 104.037, NULL, 0, 0),
(128400110, 22, 4630.24, -7029.19, 104.223, NULL, 0, 0),
(128400110, 23, 4629.98, -7028.1, 104.073, NULL, 0, 0),
(128400110, 24, 4630.81, -7024.32, 104.158, NULL, 0, 0),
(128400110, 25, 4633.51, -7020.63, 104.053, NULL, 0, 0),
(128400110, 26, 4637.59, -7016.62, 104.177, NULL, 0, 0),
(128400110, 27, 4641.87, -7014.84, 104.919, NULL, 0, 0),
(128400110, 28, 4643.53, -7014.81, 105.106, NULL, 0, 0),
(128400110, 29, 4646.31, -7014.75, 104.996, NULL, 0, 0),
(128400110, 30, 4651.27, -7015.21, 104.424, 5.11, 5000, 0),
(128400110, 31, 4654.07, -7013.99, 104.528, NULL, 0, 0),
(128400110, 32, 4654.93, -7013.61, 104.749, NULL, 0, 0),
(128400110, 33, 4656.01, -7012.48, 105.06, NULL, 0, 0),
(128400110, 34, 4657.2, -7011.24, 105.108, NULL, 0, 0),
(128400110, 35, 4658.28, -7010.75, 105.248, NULL, 0, 0),
(128400110, 36, 4659.14, -7010.36, 105.09, NULL, 0, 0),
(128400110, 37, 4662.13, -7010.34, 105.073, NULL, 0, 0),
(128400110, 38, 4665.63, -7011.34, 104.659, NULL, 0, 0),
(128400110, 39, 4669.2, -7013.5, 104.699, NULL, 0, 0),
(128400110, 40, 4672.68, -7017.37, 104.689, NULL, 0, 0),
(128400110, 41, 4675.12, -7021.98, 104.895, NULL, 0, 0),
(128400110, 42, 4675.95, -7025.07, 105.292, NULL, 0, 0),
(128400110, 43, 4676.66, -7027.48, 104.8, NULL, 0, 0),
(128400110, 44, 4677.15, -7029.14, 104.818, NULL, 0, 0),
(128400110, 45, 4677.6, -7030.64, 104.563, NULL, 0, 0),
(128400110, 46, 4678.91, -7035.65, 104.314, 3.18, 5000, 0),
(128400110, 47, 4678.57, -7039.8, 104.326, NULL, 0, 0),
(128400110, 48, 4676.72, -7045.81, 104.738, NULL, 0, 0),
(128400110, 49, 4673.35, -7050.73, 104.657, NULL, 0, 0),
(128400110, 50, 4668.63, -7055.19, 104.534, NULL, 0, 0),
(128400110, 51, 4665.36, -7058.57, 104.385, NULL, 0, 0),
(128400110, 52, 4662.98, -7061.61, 103.998, NULL, 0, 0),
(128400110, 53, 4661.92, -7062.36, 103.853, NULL, 0, 0),
(128400110, 54, 4660.99, -7062.24, 103.875, NULL, 0, 0),
(128400110, 55, 4660.17, -7061.34, 104.015, NULL, 0, 0);

DELETE FROM `creature_addon` WHERE `guid` IN (12840011, 12844002);
INSERT INTO `creature_addon` (`guid`, `path_id`, `bytes2`) VALUES
(12840011, 128400110, 1),
(12844002, 128400110, 1);

INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `size`, `VerifiedBuild`) VALUES
(86540, 2, 138107, 'Aerithel''s Chest', 1, 12340) AS incoming
ON DUPLICATE KEY UPDATE
  `type` = incoming.`type`,
  `displayId` = incoming.`displayId`,
  `name` = incoming.`name`,
  `size` = incoming.`size`,
  `VerifiedBuild` = incoming.`VerifiedBuild`;

DELETE FROM `gameobject` WHERE `guid` IN (12844000);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(12844000, 86540, 1, 4519.44, -6823.37, 141.562, 2.26, 0.90441219, 0.42665981, 0, 255, 1, 'In Solemn Remembrance - Aerithel’s Chest');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 30 AND ((`SourceGroup` = 0 AND `SourceId` IN (12835501, 12840004, 12840005, 12840006, 12840010, 12840011, 12840013, 12844000, 12844001, 12844002, 12844003, 12844004, 12844005, 12844100, 12844101, 12844102, 12844103, 12844104, 12844105, 12844106, 12844107)) OR (`SourceGroup` = 1 AND `SourceEntry` = 86540 AND `SourceId` = 0) OR (`SourceGroup` = 0 AND `SourceId` = 0 AND `SourceEntry` IN (916176, 916277, 916280, 916281, 916282, 916283, 916287, 916288, 916291)));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(30, 0, 916181, 12840004, 0, 47, 0, 85031, 1, 0, 0, 'At the original station before A Bitter End'),
(30, 0, 916182, 12840005, 0, 47, 0, 85031, 1, 0, 0, 'At the original station before A Bitter End'),
(30, 0, 916183, 12840006, 0, 47, 0, 85031, 1, 0, 0, 'At the original station before A Bitter End'),
(30, 0, 916187, 12840010, 0, 47, 0, 85031, 1, 0, 0, 'At the original station before A Bitter End'),
(30, 0, 916188, 12840011, 0, 47, 0, 85031, 1, 0, 0, 'At the original station before A Bitter End'),
(30, 0, 916190, 12840013, 0, 47, 0, 85031, 1, 0, 0, 'At the original station before A Bitter End'),
(30, 0, 916191, 12835501, 0, 47, 0, 85031, 8, 0, 1, 'Andriel returns to her vigil when the farewell ends'),
(30, 0, 916288, 12844100, 0, 47, 0, 85031, 8, 0, 0, 'Assembled for A Bitter End'),
(30, 0, 916288, 12844100, 0, 1, 0, 1844311, 0, 0, 1, 'Stage gives way to the private farewell'),
(30, 0, 916283, 12844101, 0, 47, 0, 85031, 8, 0, 0, 'Assembled for A Bitter End'),
(30, 0, 916283, 12844101, 0, 1, 0, 1844311, 0, 0, 1, 'Stage gives way to the private farewell'),
(30, 0, 916282, 12844102, 0, 47, 0, 85031, 8, 0, 0, 'Assembled for A Bitter End'),
(30, 0, 916282, 12844102, 0, 1, 0, 1844311, 0, 0, 1, 'Stage gives way to the private farewell'),
(30, 0, 916281, 12844103, 0, 47, 0, 85031, 8, 0, 0, 'Assembled for A Bitter End'),
(30, 0, 916281, 12844103, 0, 1, 0, 1844311, 0, 0, 1, 'Stage gives way to the private farewell'),
(30, 0, 916277, 12844104, 0, 47, 0, 85031, 8, 0, 0, 'Assembled for A Bitter End'),
(30, 0, 916277, 12844104, 0, 1, 0, 1844311, 0, 0, 1, 'Stage gives way to the private farewell'),
(30, 0, 916287, 12844105, 0, 47, 0, 85031, 8, 0, 0, 'Assembled for A Bitter End'),
(30, 0, 916287, 12844105, 0, 1, 0, 1844311, 0, 0, 1, 'Stage gives way to the private farewell'),
(30, 0, 916280, 12844106, 0, 47, 0, 85031, 8, 0, 0, 'Assembled for A Bitter End'),
(30, 0, 916280, 12844106, 0, 1, 0, 1844311, 0, 0, 1, 'Stage gives way to the private farewell'),
(30, 0, 916291, 12844107, 0, 47, 0, 85031, 8, 0, 0, 'Assembled for A Bitter End'),
(30, 0, 916291, 12844107, 0, 1, 0, 1844311, 0, 0, 1, 'Stage gives way to the private farewell'),
(30, 0, 916288, 0, 0, 47, 0, 85031, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916288, 0, 0, 1, 0, 1844311, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 916283, 0, 0, 47, 0, 85031, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916283, 0, 0, 1, 0, 1844311, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 916282, 0, 0, 47, 0, 85031, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916282, 0, 0, 1, 0, 1844311, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 916281, 0, 0, 47, 0, 85031, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916281, 0, 0, 1, 0, 1844311, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 916277, 0, 0, 47, 0, 85031, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916277, 0, 0, 1, 0, 1844311, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 916287, 0, 0, 47, 0, 85031, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916287, 0, 0, 1, 0, 1844311, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 916280, 0, 0, 47, 0, 85031, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916280, 0, 0, 1, 0, 1844311, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 916291, 0, 0, 47, 0, 85031, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916291, 0, 0, 1, 0, 1844311, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 916176, 0, 0, 47, 0, 85024, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916176, 0, 0, 1, 0, 1844312, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 87471, 12844000, 0, 47, 0, 85023, 10, 0, 0, 'The optional conversation at Ravencrest'),
(30, 0, 916196, 12844001, 0, 47, 0, 85031, 66, 0, 0, 'Caretakers who return to the heart'),
(30, 0, 916199, 12844002, 0, 47, 0, 85031, 66, 0, 0, 'Caretakers who return to the heart'),
(30, 0, 916198, 12844003, 0, 47, 0, 85031, 66, 0, 0, 'Caretakers who return to the heart'),
(30, 0, 916197, 12844005, 0, 47, 0, 85031, 66, 0, 0, 'Theladrin returns with the two priestesses after the farewell'),
(30, 0, 916197, 12844005, 0, 47, 0, 85026, 64, 0, 1, 'Theladrin stays by the altar until the news arrives'),
(30, 0, 916199, 12844002, 0, 47, 0, 85026, 64, 0, 0, 'Theladrin takes up the vigil after When Light Fades'),
(30, 0, 97530, 12844004, 0, 47, 0, 85026, 10, 0, 0, 'When Light Fades - find Aerithel among the candles'),
(30, 1, 86540, 0, 0, 47, 0, 85028, 10, 0, 0, 'The chest appears when the widower offers it');

DELETE FROM `creature_questitem` WHERE (`CreatureEntry` = 7886 AND `Idx` = 2) OR (`CreatureEntry` = 97530 AND `Idx` = 0);
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`) VALUES
(7886, 2, 916017),
(97530, 0, 355003);

DELETE FROM `creature_loot_template` WHERE `Entry` IN (7886, 97530) AND `Item` IN (355003, 916017);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `MinCount`, `MaxCount`, `Comment`) VALUES
(7886, 916017, 100, 1, 1, 1, 1, 'Spitelash Enchantress - Eldara''s Magical Focus'),
(97530, 355003, 100, 1, 1, 1, 1, 'Aerithel Sorrowsong - Sigil of Thel''dralor');

-- The source satchel has the same container dummy as the native server's other bags.
-- Retain it, enable container handling on this one template and supply the inferred single keepsake.
UPDATE `item_template` SET `Flags` = `Flags` | 4
WHERE `entry` = 541295 AND `displayid` = 71243 AND `spellid_1` = 93461 AND (`Flags` & 4) = 0;

DELETE FROM `item_loot_template` WHERE `Entry` IN (541295);
INSERT INTO `item_loot_template` (`Entry`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `MinCount`, `MaxCount`, `Comment`) VALUES
(541295, 541628, 100, 0, 1, 1, 1, 'Aerithel’s Satchel - Wedding Ring');

-- Inventory already reapplies the native on-obtain spell. Start its minute timer afresh on login.
INSERT IGNORE INTO `spell_custom_attr` (`spell_id`, `attributes`) VALUES
(355454, 16777216);

UPDATE `spell_custom_attr` SET `attributes` = `attributes` | 16777216
WHERE `spell_id` = 355454 AND (`attributes` & 16777216) = 0;

DELETE FROM `npc_text` WHERE `ID` IN (23204, 23220, 23225, 55679, 55680, 55686, 55689, 57862, 59099, 59100, 59101, 59102, 59103, 59104, 60163, 61415, 61416, 184501, 184505, 184506, 556840);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `Probability0`) VALUES
(23204, 'By Elune’s grace, I lay her light upon you.$B$BMay it steel your spirit against despair, and bind your heart to the sorrow of those who came before.$B$BRemember always: the living endure not for themselves alone, but for the voices that can no longer speak, for the hands that can no longer build, for the dreams left unfinished.$B$BCarry their memory, wanderer, and be strengthened.', 'By Elune’s grace, I lay her light upon you.$B$BMay it steel your spirit against despair, and bind your heart to the sorrow of those who came before.$B$BRemember always: the living endure not for themselves alone, but for the voices that can no longer speak, for the hands that can no longer build, for the dreams left unfinished.$B$BCarry their memory, wanderer, and be strengthened.', 1),
(23220, 'You, I do not recognize you…', 'You, I do not recognize you…', 1),
(23225, 'Ah… you’re here. I’m not sure what awaits the spirits once we leave, or what awaits us outside these ruins. I must admit…I do not recognize these cliffs. It has been so long…$B$BIf we are to leave Thel’dralor behind… I will need your guidance, your steadiness.$B$BWill you continue your journey beside me, my friend?', 'Ah… you’re here. I’m not sure what awaits the spirits once we leave, or what awaits us outside these ruins. I must admit…I do not recognize these cliffs. It has been so long…$B$BIf we are to leave Thel’dralor behind… I will need your guidance, your steadiness.$B$BWill you continue your journey beside me, my friend?', 1),
(55679, '<The priestess blinks in surprise at your appearance, breaking concentration for just a moment.>$B$BOh, hello again.$B$BDid you need something...?', '<The priestess blinks in surprise at your appearance, breaking concentration for just a moment.>$B$BOh, hello again.$B$BDid you need something...?', 1),
(55680, '<The Priestess looks as if she is about to burst into tears.>', '<The Priestess looks as if she is about to burst into tears.>', 1),
(55686, '…She walked this path, day and night. Endlessly, tirelessly… as though each step alone kept the ruins alive, kept our past from fading away.$B$BNow, without her… it all feels hollow. What good is memory, when the one who cherished it most is gone?$B$BSo I shall walk where she once did. Step for step. If nothing else, her vigil will not die while I still draw breath.', '…She walked this path, day and night. Endlessly, tirelessly… as though each step alone kept the ruins alive, kept our past from fading away.$B$BNow, without her… it all feels hollow. What good is memory, when the one who cherished it most is gone?$B$BSo I shall walk where she once did. Step for step. If nothing else, her vigil will not die while I still draw breath.', 1),
(55689, 'You know, I once thought being second to Aerithel meant I could always hide behind her strength.$B$BNow I’ve inherited her place, her burdens, and her mistakes. Lucky me, hm?$B$B…Ah, don’t look so grim, my little delivery helper. If I don’t laugh, I’ll surely drown in my tears.', 'You know, I once thought being second to Aerithel meant I could always hide behind her strength.$B$BNow I’ve inherited her place, her burdens, and her mistakes. Lucky me, hm?$B$B…Ah, don’t look so grim, my little delivery helper. If I don’t laugh, I’ll surely drown in my tears.', 1),
(57862, 'No. Far from it…$B$BI should have seen this... Every restless spirit, every echo of pain… it has been her care, her love for our people… holding them close, unwilling to let them go. The spirits rise because of her, because of her ceaseless heart and the weight she carries. And now… now that I see it, I fear what this means.$B$BOh Aerithel… my Aerithel… how did it come to this?', 'No. Far from it…$B$BI should have seen this... Every restless spirit, every echo of pain… it has been her care, her love for our people… holding them close, unwilling to let them go. The spirits rise because of her, because of her ceaseless heart and the weight she carries. And now… now that I see it, I fear what this means.$B$BOh Aerithel… my Aerithel… how did it come to this?', 1),
(59099, 'Leave…?$B$BYou would have me abandon the fallen? Betray my vows? Forsake my own blood?$B$BYou do not understand what you ask.', 'Leave…?$B$BYou would have me abandon the fallen? Betray my vows? Forsake my own blood?$B$BYou do not understand what you ask.', 1),
(59100, '…Do not speak his name so lightly. He thinks my grief is a curse.$B$BBut if love, if sorrow, binds them… is that truly wrong? Is it not devotion?', '…Do not speak his name so lightly. He thinks my grief is a curse.$B$BBut if love, if sorrow, binds them… is that truly wrong? Is it not devotion?', 1),
(59101, '…Chains…?$B$BNo… no, I wanted only to honor them, to keep them close… not to bind them in torment.', '…Chains…?$B$BNo… no, I wanted only to honor them, to keep them close… not to bind them in torment.', 1),
(59102, '…Peace… They have known only unrest since the fall.$B$BAnd if it is my hand that denies them release…', '…Peace… They have known only unrest since the fall.$B$BAnd if it is my hand that denies them release…', 1),
(59103, '…To let go… after so long clinging to their memory…?$B$BTo walk away, knowing I may never hear their voices again… it is more than I know how to bear.', '…To let go… after so long clinging to their memory…?$B$BTo walk away, knowing I may never hear their voices again… it is more than I know how to bear.', 1),
(59104, '…Theladrin… long ago I gave him my heart, I gave him my trust...I have made many mistakes, but marrying him was never one…nor was welcoming you to our order.$B$B…Very well. If this is the only way, then I owe it to those I have damned… to those I have tormented…$B$BTo let them go. To grant them peace, even if it means… abandoning them to this fate once more. Moving on, when I swore I never would.$B$BI am… afraid, my friend. Will you walk with me?', '…Theladrin… long ago I gave him my heart, I gave him my trust...I have made many mistakes, but marrying him was never one…nor was welcoming you to our order.$B$B…Very well. If this is the only way, then I owe it to those I have damned… to those I have tormented…$B$BTo let them go. To grant them peace, even if it means… abandoning them to this fate once more. Moving on, when I swore I never would.$B$BI am… afraid, my friend. Will you walk with me?', 1),
(60163, 'Should I?$B$BThey feel the same, heartbroken and…and horrible… as they always have. Perhaps I’m not attuned enough to this one here, but as a whole I only feel the fog of negativity.$B$BI’ve always been sensitive to such things, and Priestess Ir’lynn usually helps me dull the weight of it. But perhaps she could try the opposite? Not to shield me from the spirits, but to strengthen the connection instead. If she can…I think I’d be willing to try…$B$BBut I must stay focused, this spell demands all of my concentration and I cannot let it slip now, not when the High Priestess herself calls.$B$BCould you speak with Priestess Ir’lynn for me?', 'Should I?$B$BThey feel the same, heartbroken and…and horrible… as they always have. Perhaps I’m not attuned enough to this one here, but as a whole I only feel the fog of negativity.$B$BI’ve always been sensitive to such things, and Priestess Ir’lynn usually helps me dull the weight of it. But perhaps she could try the opposite? Not to shield me from the spirits, but to strengthen the connection instead. If she can…I think I’d be willing to try…$B$BBut I must stay focused, this spell demands all of my concentration and I cannot let it slip now, not when the High Priestess herself calls.$B$BCould you speak with Priestess Ir’lynn for me?', 1),
(61415, 'You believe I''ll help you search for an artifact like that? You''re even more foolish than you look, mortal.$B$B<Drienna pauses to reconsider.>$B$BThe only one to have the power you seek is my Mistress, Eldara herself. All other enchanted objects would have perished after all these years if it was not imbued by the great magus herself.$B$BI despise the thought of my Mistress'' trinkets in the hands of those traitorous naga moreso than I cringe at the thought of them in yours. Very well, I shall assist you.', 'You believe I''ll help you search for an artifact like that? You''re even more foolish than you look, mortal.$B$B<Drienna pauses to reconsider.>$B$BThe only one to have the power you seek is my Mistress, Eldara herself. All other enchanted objects would have perished after all these years if it was not imbued by the great magus herself.$B$BI despise the thought of my Mistress'' trinkets in the hands of those traitorous naga moreso than I cringe at the thought of them in yours. Very well, I shall assist you.', 1),
(61416, 'Have you found everything you needed yet? I despise this place, almost as much as I despise you.', 'Have you found everything you needed yet? I despise this place, almost as much as I despise you.', 1),
(556840, '<Theladrin stares at the remnants of the spirits in shock.>', '<Theladrin stares at the remnants of the spirits in shock.>', 1),
(184501, '<Filaria cups the focus in both hands.>$B$BWait. There, by the water. Can you see her?$B$BGo on. I’m afraid to move.', '<Filaria cups the focus in both hands.>$B$BWait. There, by the water. Can you see her?$B$BGo on. I’m afraid to move.', 1),
(184505, '<A woman’s face takes shape in the light. Her lips move, but you hear only the water.>', '<A woman’s face takes shape in the light. Her lips move, but you hear only the water.>', 1),
(184506, 'I was nearly home. I could hear my little boy calling me.$B$BThen the light shone again, and here I was. Back among the stones.$B$BPlease. Tell her to stop calling us back.', 'I was nearly home. I could hear my little boy calling me.$B$BThen the light shone again, and here I was. Back among the stones.$B$BPlease. Tell her to stop calling us back.', 1);

DELETE FROM `gossip_menu` WHERE (`MenuID`,`TextID`) IN ((184404, 55679), (184503, 23220), (184503, 61416), (184517, 23225), (184518, 55689), (184519, 55686), (184520, 55680), (184521, 556840), (184522, 23204), (184500, 60163), (184504, 61415), (184507, 57862), (184501, 184501), (184505, 184505), (184506, 184506), (184510, 59099), (184511, 59100), (184512, 59101), (184513, 59102), (184514, 59103), (184515, 59104));
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(184404, 55679),
(184503, 23220),
(184503, 61416),
(184517, 23225),
(184518, 55689),
(184519, 55686),
(184520, 55680),
(184521, 556840),
(184522, 23204),
(184500, 60163),
(184504, 61415),
(184507, 57862),
(184501, 184501),
(184505, 184505),
(184506, 184506),
(184510, 59099),
(184511, 59100),
(184512, 59101),
(184513, 59102),
(184514, 59103),
(184515, 59104);

DELETE FROM `gossip_menu_option` WHERE (`MenuID`,`OptionID`) IN ((184404, 1), (184404, 2), (184503, 1), (184505, 1), (184406, 1), (184411, 2), (184411, 1), (184510, 1), (184511, 1), (184512, 1), (184513, 1), (184514, 1), (184517, 1));
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`) VALUES
(184404, 1, 0, 'Do you feel any change in the spirits, Priestess?', 1, 1, 184500),
(184404, 2, 0, 'Ir’lynn sent this. Can you use it to reach the spirits?', 1, 1, 184501),
(184503, 1, 0, 'I need a focus powerful enough to speak to the dead. Where should I look?', 1, 1, 184504),
(184505, 1, 0, 'Can you hear me? What keeps you here?', 1, 1, 184506),
(184406, 1, 0, 'The dead spoke of a shining light. Could it be Elune?', 1, 1, 184507),
(184411, 2, 0, 'May I have your blessing, High Priestess?', 1, 1, 184522),
(184411, 1, 0, 'Aerithel, it’s time to leave Thel’dralor.', 1, 1, 184510),
(184510, 1, 0, 'Theladrin knows what you’ve given them. He’s afraid of what it costs them.', 1, 1, 184511),
(184511, 1, 0, 'You hear their prayers. What if they’re prayers to be free of their chains?', 1, 1, 184512),
(184512, 1, 0, 'You came here to give them peace.', 1, 1, 184513),
(184513, 1, 0, 'Then let them go.', 1, 1, 184514),
(184514, 1, 0, 'Theladrin’s still here. Take his hand. You needn’t walk away alone.', 1, 1, 184515),
(184517, 1, 0, 'I’ll walk with you. Tell the others we’re ready.', 1, 1, 0);

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`) IN ((14, 184404, 55679), (14, 184503, 61416), (15, 184404, 1), (15, 184404, 2), (15, 184406, 1), (15, 184411, 1), (15, 184411, 2), (15, 184503, 1), (15, 184505, 1), (15, 184510, 1), (15, 184511, 1), (15, 184512, 1), (15, 184513, 1), (15, 184514, 1), (15, 184517, 1));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(14, 184404, 55679, 0, 0, 8, 0, 85004, 0, 0, 0, 'Remember this visitor'),
(14, 184503, 61416, 0, 0, 48, 0, 85023, 0, 1, 0, 'Remember this visitor'),
(15, 184404, 1, 0, 0, 9, 0, 85021, 0, 0, 0, 'Conversation for quest 85021'),
(15, 184404, 2, 0, 0, 9, 0, 85024, 0, 0, 0, 'Conversation for quest 85024'),
(15, 184404, 2, 0, 0, 2, 0, 916017, 1, 0, 0, 'Conversation for quest 85024'),
(15, 184404, 2, 0, 0, 1, 0, 1844312, 0, 0, 1, 'Conversation for quest 85024'),
(15, 184503, 1, 0, 0, 9, 0, 85023, 0, 0, 0, 'Conversation for quest 85023'),
(15, 184503, 1, 0, 0, 48, 0, 85023, 0, 1, 1, 'Conversation for quest 85023'),
(15, 184505, 1, 0, 0, 9, 0, 85024, 0, 0, 0, 'Conversation for quest 85024'),
(15, 184505, 1, 0, 0, 48, 0, 85024, 0, 1, 0, 'Conversation for quest 85024'),
(15, 184505, 1, 0, 0, 2, 0, 916017, 1, 0, 0, 'Conversation for quest 85024'),
(15, 184505, 1, 0, 0, 1, 0, 1844312, 0, 0, 0, 'Conversation for quest 85024'),
(15, 184406, 1, 0, 0, 9, 0, 85029, 0, 0, 0, 'Conversation for quest 85029'),
(15, 184411, 2, 0, 0, 8, 0, 85011, 0, 0, 0, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 8, 0, 85024, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 914752, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 14752, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 14818, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 14819, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 25312, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 27681, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 27841, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 32999, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 39234, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 48073, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 48074, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 614752, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1114752, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1114818, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1114819, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1125312, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1127681, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1127841, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1132999, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1139234, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1148073, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1148074, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 1, 0, 0, 9, 0, 85025, 0, 0, 0, 'Conversation for quest 85025'),
(15, 184510, 1, 0, 0, 9, 0, 85025, 0, 0, 0, 'Conversation for quest 85025'),
(15, 184511, 1, 0, 0, 9, 0, 85025, 0, 0, 0, 'Conversation for quest 85025'),
(15, 184512, 1, 0, 0, 9, 0, 85025, 0, 0, 0, 'Conversation for quest 85025'),
(15, 184513, 1, 0, 0, 9, 0, 85025, 0, 0, 0, 'Conversation for quest 85025'),
(15, 184514, 1, 0, 0, 9, 0, 85025, 0, 0, 0, 'Conversation for quest 85025'),
(15, 184517, 1, 0, 0, 9, 0, 85031, 0, 0, 0, 'Conversation for quest 85031'),
(15, 184517, 1, 0, 0, 1, 0, 1844311, 0, 0, 1, 'Conversation for quest 85031');

DELETE FROM `creature_text` WHERE `CreatureID` IN (97530, 916281, 916282, 916283, 916288);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `comment`) VALUES
(916288, 0, 0, 'I’ve said every name on those stones a thousand times. I never once said goodbye.', 15, 0, 100, 1, 'Thel''dralor - reconstructed event dialogue'),
(916288, 1, 0, 'Goodbye, my dears.', 15, 0, 100, 0, 'Thel''dralor - reconstructed event dialogue'),
(916288, 2, 0, 'Theladrin… I can’t feel your hand.', 15, 0, 100, 20, 'Thel''dralor - reconstructed event dialogue'),
(916283, 0, 0, 'I’m here, love. I’m right here.', 15, 0, 100, 0, 'Thel''dralor - reconstructed event dialogue'),
(916283, 1, 0, 'Aerithel?', 15, 0, 100, 0, 'Thel''dralor - reconstructed event dialogue'),
(916282, 0, 0, 'Filaria, get them clear! Let me through!', 15, 0, 100, 5, 'Thel''dralor - reconstructed event dialogue'),
(916281, 0, 0, 'Take my arm, Thiandris. This way.', 15, 0, 100, 0, 'Thel''dralor - reconstructed event dialogue'),
(97530, 0, 0, 'I said goodbye. Why can I still hear you?', 12, 0, 100, 0, 'Thel''dralor - reconstructed event dialogue');

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (87471, 97530, 629238, 916176, 916182, 916277, 916280, 916281, 916282, 916283, 916287, 916288, 916291);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(87471, 0, 0, 0, 62, 0, 100, 0, 184503, 1, 0, 0, 0, 0, 134, 1844310, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Drienna - Give the optional lead on Eldara'),
(97530, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - A voice from the altar'),
(97530, 0, 1, 0, 0, 0, 100, 0, 1800, 3000, 14500, 18000, 0, 0, 11, 355451, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Holy Barrage on the attacker'),
(97530, 0, 2, 0, 0, 0, 100, 0, 9000, 11000, 18000, 22000, 0, 0, 11, 355432, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Discordant Wail among the candles'),
(97530, 0, 3, 0, 2, 0, 100, 1, 1, 35, 0, 0, 0, 0, 11, 355460, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - One final volley below 35 percent'),
(629238, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghost of Aerithel - Follow the ring bearer until the spell expires'),
(629238, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 29, 2, 180, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghost of Aerithel - Follow the ring bearer until the spell expires'),
(916176, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 4.4, 'Shimmering Spirit - Turn to Filaria'),
(916176, 0, 1, 2, 62, 0, 100, 0, 184505, 1, 0, 0, 0, 0, 134, 1844307, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Shimmering Spirit - Tell the bearer why the dead return'),
(916176, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 10000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Shimmering Spirit - Tell the bearer why the dead return'),
(916182, 0, 10, 0, 20, 0, 100, 0, 85021, 0, 0, 0, 0, 0, 5, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - Shock at the proposed ritual'),
(916277, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 1844404, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Caretaker - Flee the sudden collapse'),
(916280, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 1844406, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Caretaker - Flee the sudden collapse'),
(916281, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 1844403, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Filaria - Lead the acolytes away'),
(916282, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 1844402, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - Turn back for Aerithel'),
(916283, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 1844401, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theladrin - Stay by his wife'),
(916287, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 1844405, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Caretaker - Flee the sudden collapse'),
(916288, 0, 0, 1, 62, 0, 100, 0, 184517, 1, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1844308, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1844311, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916288, 3, 73000, 0, 0, 3, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916283, 3, 73000, 0, 0, 3, 1, 0, 0, 0, 0, -2, 0, 0.191, 1.52, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916282, 3, 73000, 0, 0, 3, 1, 0, 0, 0, 0, 0.3, -2.34, -0.021, -2.19, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916281, 3, 73000, 0, 0, 3, 1, 0, 0, 0, 0, -2.27, -2.41, 0.174, -2.42, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916277, 3, 73000, 0, 0, 3, 1, 0, 0, 0, 0, 0.58, -4.72, -0.108, -2.3, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 8, 9, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916287, 3, 73000, 0, 0, 3, 1, 0, 0, 0, 0, -2.43, -4.58, -0.092, -2.66, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 9, 10, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916280, 3, 73000, 0, 0, 3, 1, 0, 0, 0, 0, -2.4, -6.86, -0.104, -2.38, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 10, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916291, 3, 73000, 0, 0, 3, 1, 0, 0, 0, 0, 0.24, -6.98, -0.193, -2.08, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 11, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 1844400, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - The last vigil'),
(916291, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 1844407, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Caretaker - Flee the sudden collapse');
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` IN (1844400, 1844401, 1844402, 1844403, 1844404, 1844405, 1844406, 1844407);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(1844400, 9, 0, 0, 0, 0, 100, 0, 50, 50, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 3.9, 'Aerithel - 0.05s - Gather at the inner end of the path'),
(1844400, 9, 1, 0, 0, 0, 100, 0, 70, 70, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - 0.12s - Close gossip'),
(1844400, 9, 2, 0, 0, 0, 100, 0, 80, 80, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - 0.20s - Walk'),
(1844400, 9, 3, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 136, 0, 0, 72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - 0.35s - Set pace to 1.8 yards per second'),
(1844400, 9, 4, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 116, 120, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - 0.50s - Retain the body through the scene'),
(1844400, 9, 5, 0, 0, 0, 100, 0, 800, 800, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - 1.30s - Remember their names'),
(1844400, 9, 6, 0, 0, 0, 100, 0, 6800, 6800, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - 8.10s - Say goodbye'),
(1844400, 9, 7, 0, 0, 0, 100, 0, 1100, 1100, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.571, 'Aerithel - 9.20s - Turn to the arch'),
(1844400, 9, 8, 0, 0, 0, 100, 0, 1300, 1300, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4788.15, -6803.34, 90.213, 0, 'Aerithel - 10.50s - Walk through the pillars and halt'),
(1844400, 9, 9, 0, 0, 0, 100, 0, 12800, 12800, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 3.142, 'Aerithel - 23.30s - Turn to her husband'),
(1844400, 9, 10, 0, 0, 0, 100, 0, 1100, 1100, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - 24.40s - Lose feeling in her hand'),
(1844400, 9, 11, 0, 0, 0, 100, 0, 5800, 5800, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - 30.20s - Fall dead on the path'),
(1844401, 9, 0, 0, 0, 0, 100, 0, 50, 50, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 5.42, 'Theladrin - 0.05s - Gather at the inner end of the path'),
(1844401, 9, 1, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theladrin - 0.20s - Walk'),
(1844401, 9, 2, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 136, 0, 0, 72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theladrin - 0.35s - Set pace to 1.8 yards per second'),
(1844401, 9, 3, 0, 0, 0, 100, 0, 8850, 8850, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.571, 'Theladrin - 9.20s - Turn to the arch'),
(1844401, 9, 4, 0, 0, 0, 100, 0, 1300, 1300, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4786.15, -6803.34, 90.582, 0, 'Theladrin - 10.50s - Walk through the pillars and halt'),
(1844401, 9, 5, 0, 0, 0, 100, 0, 13300, 13300, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0.001, 'Theladrin - 23.80s - Look at Aerithel'),
(1844401, 9, 6, 0, 0, 0, 100, 0, 4400, 4400, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theladrin - 28.20s - Reassure her'),
(1844401, 9, 7, 0, 0, 0, 100, 0, 2700, 2700, 0, 0, 0, 0, 90, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theladrin - 30.90s - Kneel beside her'),
(1844401, 9, 8, 0, 0, 0, 100, 0, 1200, 1200, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theladrin - 32.10s - Call her name'),
(1844402, 9, 0, 0, 0, 0, 100, 0, 50, 50, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.71, 'Ir\'lynn - 0.05s - Gather at the inner end of the path'),
(1844402, 9, 1, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - 0.20s - Walk'),
(1844402, 9, 2, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 136, 0, 0, 72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - 0.35s - Set pace to 1.8 yards per second'),
(1844402, 9, 3, 0, 0, 0, 100, 0, 8850, 8850, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.571, 'Ir\'lynn - 9.20s - Turn to the arch'),
(1844402, 9, 4, 0, 0, 0, 100, 0, 1420, 1420, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4788.45, -6805.68, 90.106, 0, 'Ir\'lynn - 10.62s - Walk through the pillars and halt'),
(1844402, 9, 5, 0, 0, 0, 100, 0, 13280, 13280, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.698, 'Ir\'lynn - 23.90s - Watch Aerithel'),
(1844402, 9, 6, 0, 0, 0, 100, 0, 6700, 6700, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4789.57, -6804.1, 90.53, 0, 'Ir\'lynn - 30.60s - Step to her side'),
(1844402, 9, 7, 0, 0, 0, 100, 0, 1600, 1600, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 2.65, 'Ir\'lynn - 32.20s - Face Aerithel'),
(1844402, 9, 8, 0, 0, 0, 100, 0, 600, 600, 0, 0, 0, 0, 90, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - 32.80s - Kneel to examine her'),
(1844402, 9, 9, 0, 0, 0, 100, 0, 3700, 3700, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - 36.50s - Speak to her husband'),
(1844402, 9, 10, 0, 0, 0, 100, 0, 4900, 4900, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - 41.40s - Send the others ahead'),
(1844402, 9, 11, 0, 0, 0, 100, 0, 9300, 9300, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - 50.70s - Sense her spirit'),
(1844402, 9, 12, 0, 0, 0, 100, 0, 4300, 4300, 0, 0, 0, 0, 11, 1844309, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - 55.00s - Credit the nearby owner after the last line'),
(1844403, 9, 0, 0, 0, 0, 100, 0, 50, 50, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.48, 'Filaria - 0.05s - Gather at the inner end of the path'),
(1844403, 9, 1, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Filaria - 0.20s - Walk'),
(1844403, 9, 2, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 136, 0, 0, 72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Filaria - 0.35s - Set pace to 1.8 yards per second'),
(1844403, 9, 3, 0, 0, 0, 100, 0, 8850, 8850, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.571, 'Filaria - 9.20s - Turn to the arch'),
(1844403, 9, 4, 0, 0, 0, 100, 0, 1420, 1420, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4785.88, -6805.75, 90.602, 0, 'Filaria - 10.62s - Walk through the pillars and halt'),
(1844403, 9, 5, 0, 0, 0, 100, 0, 13220, 13220, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0.815, 'Filaria - 23.84s - Watch Aerithel'),
(1844403, 9, 6, 0, 0, 0, 100, 0, 19460, 19460, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 4.683, 'Filaria - 43.30s - Turn to Thiandris'),
(1844403, 9, 7, 0, 0, 0, 100, 0, 2200, 2200, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Filaria - 45.50s - Guide Thiandris'),
(1844403, 9, 8, 0, 0, 0, 100, 0, 700, 700, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4784.55, -6804.6, 91.059, 0, 'Filaria - 46.20s - Step to the side of the road'),
(1844403, 9, 9, 0, 0, 0, 100, 0, 1209, 1209, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4784.55, -6761.04, 95.75, 0, 'Filaria - 47.41s - Walk on past the couple'),
(1844404, 9, 0, 0, 0, 0, 100, 0, 50, 50, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.6, 'Dalenian - 0.05s - Gather at the inner end of the path'),
(1844404, 9, 1, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Dalenian - 0.20s - Walk'),
(1844404, 9, 2, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 136, 0, 0, 72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Dalenian - 0.35s - Set pace to 1.8 yards per second'),
(1844404, 9, 3, 0, 0, 0, 100, 0, 8850, 8850, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.571, 'Dalenian - 9.20s - Turn to the arch'),
(1844404, 9, 4, 0, 0, 0, 100, 0, 1420, 1420, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4788.73, -6808.06, 90.141, 0, 'Dalenian - 10.62s - Walk through the pillars and halt'),
(1844404, 9, 5, 0, 0, 0, 100, 0, 13300, 13300, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.693, 'Dalenian - 23.92s - Watch Aerithel'),
(1844404, 9, 6, 0, 0, 0, 100, 0, 22780, 22780, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4790.98, -6806.91, 90.574, 0, 'Dalenian - 46.70s - Step to the side of the road'),
(1844404, 9, 7, 0, 0, 0, 100, 0, 1624, 1624, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4790.98, -6762.44, 95.828, 0, 'Dalenian - 48.32s - Walk on past the couple'),
(1844405, 9, 0, 0, 0, 0, 100, 0, 50, 50, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.24, 'Leniara - 0.05s - Gather at the inner end of the path'),
(1844405, 9, 1, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Leniara - 0.20s - Walk'),
(1844405, 9, 2, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 136, 0, 0, 72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Leniara - 0.35s - Set pace to 1.8 yards per second'),
(1844405, 9, 3, 0, 0, 0, 100, 0, 8850, 8850, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.571, 'Leniara - 9.20s - Turn to the arch'),
(1844405, 9, 4, 0, 0, 0, 100, 0, 1420, 1420, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4785.72, -6807.92, 90.392, 0, 'Leniara - 10.62s - Walk through the pillars and halt'),
(1844405, 9, 5, 0, 0, 0, 100, 0, 13380, 13380, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.083, 'Leniara - 24.00s - Watch Aerithel'),
(1844405, 9, 6, 0, 0, 0, 100, 0, 23300, 23300, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4784.75, -6806.77, 90.803, 0, 'Leniara - 47.30s - Step to the side of the road'),
(1844405, 9, 7, 0, 0, 0, 100, 0, 1066, 1066, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4784.75, -6764.2, 95.46, 0, 'Leniara - 48.37s - Walk on past the couple'),
(1844406, 9, 0, 0, 0, 0, 100, 0, 50, 50, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.52, 'Thiandris - 0.05s - Gather at the inner end of the path'),
(1844406, 9, 1, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Thiandris - 0.20s - Walk'),
(1844406, 9, 2, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 136, 0, 0, 72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Thiandris - 0.35s - Set pace to 1.8 yards per second'),
(1844406, 9, 3, 0, 0, 0, 100, 0, 8850, 8850, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.571, 'Thiandris - 9.20s - Turn to the arch'),
(1844406, 9, 4, 0, 0, 0, 100, 0, 1420, 1420, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4785.75, -6810.2, 90.448, 0, 'Thiandris - 10.62s - Walk through the pillars and halt'),
(1844406, 9, 5, 0, 0, 0, 100, 0, 13460, 13460, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.234, 'Thiandris - 24.08s - Watch Aerithel'),
(1844406, 9, 6, 0, 0, 0, 100, 0, 23720, 23720, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4784.5, -6809.05, 90.632, 0, 'Thiandris - 47.80s - Step to the side of the road'),
(1844406, 9, 7, 0, 0, 0, 100, 0, 1149, 1149, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4784.5, -6766.75, 95.157, 0, 'Thiandris - 48.95s - Walk on past the couple'),
(1844407, 9, 0, 0, 0, 0, 100, 0, 50, 50, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.82, 'Andriel - 0.05s - Gather at the inner end of the path'),
(1844407, 9, 1, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Andriel - 0.20s - Walk'),
(1844407, 9, 2, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 136, 0, 0, 72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Andriel - 0.35s - Set pace to 1.8 yards per second'),
(1844407, 9, 3, 0, 0, 0, 100, 0, 8850, 8850, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.571, 'Andriel - 9.20s - Turn to the arch'),
(1844407, 9, 4, 0, 0, 0, 100, 0, 1420, 1420, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4788.39, -6810.32, 90.037, 0, 'Andriel - 10.62s - Walk through the pillars and halt'),
(1844407, 9, 5, 0, 0, 0, 100, 0, 13540, 13540, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.605, 'Andriel - 24.16s - Watch Aerithel'),
(1844407, 9, 6, 0, 0, 0, 100, 0, 23940, 23940, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4790.83, -6809.17, 90.462, 0, 'Andriel - 48.10s - Step to the side of the road'),
(1844407, 9, 7, 0, 0, 0, 100, 0, 1717, 1717, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4790.83, -6765.32, 95.263, 0, 'Andriel - 49.82s - Walk on past the couple');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceEntry` IN (87471, 916176, 916181, 916183, 916188, 916288) AND (`SourceGroup` > 10 OR `SourceEntry` NOT IN (916181, 916182, 916183, 916188, 916190));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(22, 11, 916181, 0, 0, 9, 0, 85021, 0, 0, 0, 'Filaria - Tell the visitor what to ask of Ir''lynn'),
(22, 1, 87471, 0, 0, 9, 0, 85023, 0, 0, 0, 'Drienna - Give the optional lead on Eldara'),
(22, 1, 87471, 0, 0, 48, 0, 85023, 0, 1, 1, 'Drienna - Give the optional lead on Eldara'),
(22, 12, 916181, 0, 0, 9, 0, 85024, 0, 0, 0, 'Filaria - Borrow the focus and reveal the spirit'),
(22, 12, 916181, 0, 0, 2, 0, 916017, 1, 0, 0, 'Filaria - Borrow the focus and reveal the spirit'),
(22, 12, 916181, 0, 0, 1, 0, 1844312, 0, 0, 1, 'Filaria - Borrow the focus and reveal the spirit'),
(22, 2, 916176, 0, 0, 9, 0, 85024, 0, 0, 0, 'Shimmering Spirit - Tell the bearer why the dead return'),
(22, 2, 916176, 0, 0, 48, 0, 85024, 0, 1, 0, 'Shimmering Spirit - Tell the bearer why the dead return'),
(22, 2, 916176, 0, 0, 2, 0, 916017, 1, 0, 0, 'Shimmering Spirit - Tell the bearer why the dead return'),
(22, 2, 916176, 0, 0, 1, 0, 1844312, 0, 0, 0, 'Shimmering Spirit - Tell the bearer why the dead return'),
(22, 11, 916183, 0, 0, 9, 0, 85029, 0, 0, 0, 'Theladrin - Name the light in the ruins'),
(22, 11, 916188, 0, 0, 8, 0, 85011, 0, 0, 0, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 8, 0, 85024, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 914752, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 14752, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 14818, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 14819, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 25312, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 27681, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 27841, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 32999, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 39234, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 48073, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 48074, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 614752, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1114752, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1114818, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1114819, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1125312, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1127681, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1127841, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1132999, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1139234, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1148073, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1148074, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 12, 916188, 0, 0, 9, 0, 85025, 0, 0, 0, 'Aerithel - Agree to leave at the sixth reply'),
(22, 1, 916288, 0, 0, 9, 0, 85031, 0, 0, 0, 'Aerithel - Gather the caretakers for a private farewell'),
(22, 1, 916288, 0, 0, 1, 0, 1844311, 0, 0, 1, 'Aerithel - Gather the caretakers for a private farewell');
