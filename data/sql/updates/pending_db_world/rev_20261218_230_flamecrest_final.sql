-- Wetlands, 51042-51043. See evidence/flamecrest.md for the cross-mode reward difference.
-- A single questgiver on the two turn-in markers. The credit entry has no world spawn.
-- Use the stock Young Wetlands Crocolisk loot and the original Lost Whelp population.
INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `gossip_menu_id`, `type`, `rank`, `HealthModifier`, `DamageModifier`, `unit_flags`, `dynamicflags`, `type_flags`, `flags_extra`, `CreatureImmunitiesId`, `lootid`, `AIName`, `VerifiedBuild`, `unit_class`, `BaseAttackTime`, `RangeAttackTime`, `unit_flags2`) VALUES
(1001042, 'Flamecrest', NULL, 24, 24, 35, 2, 0, 2, 0, 0.51, 1, 768, 0, 0, 0, 0, 0, 'SmartAI', 12340, 1, 2000, 2000, 2048),
(213513, 'Lost Whelp Credit', NULL, 1, 1, 35, 0, 0, 10, 0, 1, 1, 33555200, 0, 0, 128, 0, 0, '', 12340, 1, 2000, 2000, 2048) AS incoming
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

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (213513, 1001042);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(1001042, 0, 9583, 1, 1.0),
(213513, 0, 16480, 1, 0.5),
(213513, 1, 19595, 1, 0.5);

DELETE FROM `creature` WHERE `guid` IN (12846000);
INSERT INTO `creature` (`guid`, `id`, `map`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `Comment`) VALUES
(12846000, 1001042, 0, 0, -3447.76, -2987.135, 24.305, 3.975, 60, 'Flamecrest - Wetlands - Watched by the red whelps');

DELETE FROM `creature_text` WHERE `CreatureID` IN (1001042);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `comment`) VALUES
(1001042, 0, 0, '%s sniffs at your pack.', 16, 0, 100, 0, 'Flamecrest - Scent of a meal'),
(1001042, 1, 0, '%s sears the meat with a little puff of flame.', 16, 0, 100, 51, 'Flamecrest - Prepare the meat for the other whelps');

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (1001042) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `comment`) VALUES
(1001042, 0, 0, 0, 19, 0, 100, 0, 51042, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 'Flamecrest - Look for a meal'),
(1001042, 0, 1, 0, 20, 0, 100, 0, 51042, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 'Flamecrest - Sear the meat');

DELETE FROM `spell_dbc` WHERE `ID` IN (1844600);
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `ImplicitTargetA_1`, `EffectMiscValue_1`, `SchoolMask`, `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1844600, 384, 1, 1, -1, 90, 1, 213513, 1, 'How to Tame a Dragon - Feed one Lost Whelp', 16712190);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0 AND `SourceEntry` = 957388 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(17, 0, 957388, 0, 0, 9, 0, 51043, 0, 0, 0, 'Seared Crocolisk Meat - Feeding quest in progress'),
(17, 0, 957388, 0, 0, 2, 0, 943004, 1, 0, 0, 'Seared Crocolisk Meat - Carry the quest item'),
(17, 0, 957388, 0, 0, 31, 1, 3, 1043, 0, 0, 'Seared Crocolisk Meat - Target a Lost Whelp'),
(17, 0, 957388, 0, 0, 44, 1, 0, 0, 0, 1, 'Seared Crocolisk Meat - Leave charmed whelps alone'),
(17, 0, 957388, 0, 0, 1, 1, 957388, 1, 0, 1, 'Seared Crocolisk Meat - Wait until this whelp is hungry again');

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (1043);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(1043, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3600, 5300, 0, 0, 11, 11839, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Lost Whelp - In Combat CMC - Cast \'Fireball\''),
(1043, 0, 95, 96, 8, 0, 100, 256, 957388, 0, 60000, 60000, 0, 0, 134, 1844600, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Lost Whelp - Seared Crocolisk Meat - Credit the player who fed it'),
(1043, 0, 96, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 92, 0, 11839, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lost Whelp - Stop casting Fireball while eating');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 1043 AND `SourceId` = 0 AND (`SourceGroup` = 96 OR (`SourceGroup` = 1 AND `ConditionTypeOrReference` = 1 AND `ConditionTarget` = 1 AND `ConditionValue1` = 957388));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(22, 96, 1043, 0, 0, 9, 0, 51043, 0, 0, 0, 'Lost Whelp - Recheck the quest at impact'),
(22, 96, 1043, 0, 0, 2, 0, 943004, 1, 0, 0, 'Lost Whelp - Require the food on arrival'),
(22, 1, 1043, 0, 0, 1, 1, 957388, 1, 0, 1, 'Lost Whelp - Resume Fireball when the pacify wears off');

DELETE FROM `creature_queststarter` WHERE `id` = 1001042 AND `quest` IN (51042, 51043);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(1001042, 51042),
(1001042, 51043);

DELETE FROM `creature_questender` WHERE `id` = 1001042 AND `quest` IN (51042, 51043);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(1001042, 51042),
(1001042, 51043);
