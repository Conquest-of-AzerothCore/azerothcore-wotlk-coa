-- Westfall. The Bloodstained Report, The Lost Report and The Crumpled Report.
-- Match the other two militia casualties (455339, 455343). These are permanent
-- prone questgivers. They give the report when the quest is accepted.
INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `detection_range`, `unit_class`, `BaseAttackTime`, `RangeAttackTime`, `unit_flags`, `unit_flags2`, `dynamicflags`, `flags_extra`, `type`, `HealthModifier`, `ManaModifier`, `MovementType`) VALUES
(455340, 'Fallen Protector', 'The People''s Militia', 15, 15, 35, 2, 18, 1, 2000, 2000, 768, 2048, 32, 2, 7, 2.048, 1, 0),
(455342, 'Tortured Protector', 'The People''s Militia', 15, 15, 35, 2, 18, 1, 2000, 2000, 768, 2048, 32, 2, 7, 2.048, 1, 0),
(455341, 'Murdered Protector', 'The People''s Militia', 15, 15, 35, 2, 18, 1, 2000, 2000, 768, 2048, 32, 2, 7, 2.048, 1, 0) AS incoming
ON DUPLICATE KEY UPDATE
  `name` = incoming.`name`,
  `subname` = incoming.`subname`,
  `minlevel` = incoming.`minlevel`,
  `maxlevel` = incoming.`maxlevel`,
  `faction` = incoming.`faction`,
  `npcflag` = incoming.`npcflag`,
  `detection_range` = incoming.`detection_range`,
  `unit_class` = incoming.`unit_class`,
  `BaseAttackTime` = incoming.`BaseAttackTime`,
  `RangeAttackTime` = incoming.`RangeAttackTime`,
  `unit_flags` = incoming.`unit_flags`,
  `unit_flags2` = incoming.`unit_flags2`,
  `dynamicflags` = incoming.`dynamicflags`,
  `flags_extra` = incoming.`flags_extra`,
  `type` = incoming.`type`,
  `HealthModifier` = incoming.`HealthModifier`,
  `ManaModifier` = incoming.`ManaModifier`,
  `MovementType` = incoming.`MovementType`;

-- The client lacks 177253, 177254 and 177255. All three portraits show men
-- in the local militia kit (3OMpHQ0gXfc at 2:38 and 4:00, Vwi6NULHwDE at 4:27:48).
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (455340, 455341, 455342);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(455340, 0, 49, 1, 1),
(455342, 0, 49, 1, 1),
(455341, 0, 49, 1, 1);

DELETE FROM `creature_display_preset` WHERE `entry` IN (455340, 455341, 455342);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(455340, 49, 1, 0, 1, 1, 5, 1, 1, 4, 0, 0, 0, 5921, 0, 5922, 5747, 5675, 0, 7330, 0, 0),
(455342, 49, 1, 0, 1, 1, 0, 6, 2, 4, 0, 0, 0, 5921, 0, 5922, 5747, 5675, 0, 7330, 0, 0),
(455341, 49, 1, 0, 1, 1, 1, 9, 6, 8, 0, 0, 0, 5921, 0, 5922, 5747, 5675, 0, 7330, 0, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (455340, 455341, 455342);
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`, `emote`, `auras`) VALUES
(455340, 7, 1, 0, NULL),
(455342, 7, 1, 0, NULL),
(455341, 7, 1, 0, NULL);

-- The mine body lies just clear of rare Master Digger (90212), beside the same tracks.
DELETE FROM `creature` WHERE (`guid`, `id`) IN ((12849000, 455342), (12849001, 455341), (12849002, 455340));
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `curhealth`, `curmana`, `MovementType`, `Comment`) VALUES
(12849000, 455342, 0, 40, 20, 1, 1, 0, -10965.970, 1568.660, 45.618, 4.36, 300, 0, 0, 0, 0, 'Tortured Protector - Moonbrook schoolhouse, beside the broken benches'),
(12849001, 455341, 0, 40, 40, 1, 1, 0, -10279.100, 1760.650, 35.689, 5.52, 300, 0, 0, 0, 0, 'Murdered Protector - Defias tower, in front of the paired haystacks'),
(12849002, 455340, 0, 40, 111, 1, 1, 0, -9846.310, 1391.020, 38.280, 1.11, 300, 0, 0, 0, 0, 'Fallen Protector - Jangolode Mine, below the lamp by the blocked gallery');

DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN ((455342, 999931), (455340, 999932), (455341, 999934));
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(455342, 999931),
(455340, 999932),
(455341, 999934);

DELETE FROM `creature_questender` WHERE `id` = 776790 AND `quest` IN (999931, 999932, 999934);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(776790, 999931),
(776790, 999932),
(776790, 999934);

-- The published 999914 unlocks all four reports in parallel. Preserve the
-- existing 999913 reward script and the Half-Devoured Protector's handoff.
UPDATE `quest_template_addon`
SET `PrevQuestID` = 999914
WHERE `ID` = 999933 AND `PrevQuestID` = 0 AND `ExclusiveGroup` = 0 AND `NextQuestID` = 0;

-- Archivist Selnor. WDB npc texts 46 and 47. The greeting and question are
-- visible alongside both pending reports at 7:36.5 in 3OMpHQ0gXfc.
DELETE FROM `npc_text` WHERE `ID` IN (184490, 184491);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `Probability0`) VALUES
(184490, 'Oh! Hello - sorry, one moment… no, that goes in tax disputes, not bandit incidents… right.$B$BHow can I help?', 'Oh! Hello - sorry, one moment… no, that goes in tax disputes, not bandit incidents… right.$B$BHow can I help?', 1),
(184491, 'Trying to keep up. Bandit reports are coming in faster than I can file them, not to mention recording all our losses.$B$BCrops, livestock… people.', 'Trying to keep up. Bandit reports are coming in faster than I can file them, not to mention recording all our losses.$B$BCrops, livestock… people.', 1);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (184490, 184491);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(184490, 184490),
(184491, 184491);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 184490 AND `OptionID` = 0;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`) VALUES
(184490, 0, 0, 'What are you doing?', 1, 1, 184491);

UPDATE `creature_template`
SET `npcflag` = `npcflag` | 1, `gossip_menu_id` = 184490
WHERE `entry` = 776790 AND `npcflag` = 2 AND `gossip_menu_id` = 0 AND `AIName` = '' AND `ScriptName` = '';
