-- The existing 918530 trial kill remains the only Construct Surgeon. Move the estimated
-- November placement to the room from 50bg9zXU15Q at 2:09:16, under SuperTrack 8590.
-- Preserve the trial's health adjustment, level, rank, loot, respawn and GUID.
-- Display 30881 is 3.9x before the template scale. Match the doorway height in the recording.
UPDATE `creature`
SET `position_x` = 3296.71, `position_y` = -3623.73, `position_z` = 147.819, `orientation` = 4.503
WHERE `guid` = 9185300 AND `id` = 918530 AND `map` = 0 AND `MovementType` = 0
  AND `position_x` BETWEEN 3190.13 AND 3190.23 AND `position_y` BETWEEN -3622.94 AND -3622.84
  AND `position_z` BETWEEN 164.33 AND 164.43;
UPDATE `creature_template_model` SET `DisplayScale` = 0.36
WHERE `CreatureID` = 918530 AND `Idx` = 0 AND `CreatureDisplayID` = 30881 AND `DisplayScale` = 1;
UPDATE `creature_template` SET `AIName` = 'SmartAI'
WHERE `entry` = 918530 AND `name` = 'Construct Surgeon' AND `AIName` = '' AND `ScriptName` = '';

DELETE FROM `creature_text` WHERE `CreatureID` IN (918530);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(918530, 0, 0, 'Oh! Look at that marrow density. The Plague never touched this one.', 12, 0, 100, 0, 0, 0, 0, 0, 'Construct Surgeon - Say on aggro, 50bg9zXU15Q 2:10:00');

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (918530) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `comment`) VALUES
(918530, 0, 0, 0, 4, 0, 100, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Construct Surgeon - Aggro - Inspect the new arrival'),
(918530, 0, 1, 0, 0, 0, 100, 0, 5300, 6500, 9500, 12500, 0, 11, 975011, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 'Construct Surgeon - Fierce Blow (MobSpells)'),
(918530, 0, 2, 0, 0, 0, 100, 0, 9400, 11300, 20500, 24000, 0, 11, 18270, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 'Construct Surgeon - Dark Plague (regional, inferred)'),
(918530, 0, 3, 0, 2, 0, 100, 1, 0, 40, 0, 0, 0, 11, 16588, 3, 4, 0, 0, 0, 1, 0, 0, 0, 0, 'Construct Surgeon - Dark Mending once below 40 percent (inferred)');

-- The four crusaders share the camp. Only Spengler offers the field assignment.
DELETE FROM `npc_text` WHERE `ID` IN (24200, 24201, 25700, 25701);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `Probability0`) VALUES
(24200, 'Personally, I liked the Cathedral. They gave us armor, weapons, and plenty of holy water—didn’t need to worry about the plague!$B$BYou may have battled your way over to our little camp, but you''ve never truly been in the war. I''ve been there. With the Scourge... they don''t care about your faith or your morals, it''s all about power.', 'Personally, I liked the Cathedral. They gave us armor, weapons, and plenty of holy water—didn’t need to worry about the plague!$B$BYou may have battled your way over to our little camp, but you''ve never truly been in the war. I''ve been there. With the Scourge... they don''t care about your faith or your morals, it''s all about power.', 1),
(24201, 'Just once I wouldn''t mind running with all those fools AWAY from the trouble!', 'Just once I wouldn''t mind running with all those fools AWAY from the trouble!', 1),
(25700, 'Back off man, I''m a Crusader.', 'Back off man, I''m a Crusader.', 1),
(25701, 'I would say the Plaguelands aren''t so bad to be honest.$B$BWhat? Are you fuzzy on the whole good/bad thing? You don''t know what I mean by "bad"?$B$BTry to imagine all life as you know it stopping instantaneously and every molecule in your body exploding at the speed of light.$B$BEngineering accidents - that''s what I would call bad. At least up here I get a chance to pray to the Light for protection before something tries to kill me.', 'I would say the Plaguelands aren''t so bad to be honest.$B$BWhat? Are you fuzzy on the whole good/bad thing? You don''t know what I mean by "bad"?$B$BTry to imagine all life as you know it stopping instantaneously and every molecule in your body exploding at the speed of light.$B$BEngineering accidents - that''s what I would call bad. At least up here I get a chance to pray to the Light for protection before something tries to kill me.', 1);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (24200, 24201, 25700, 25701);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(24200, 24200),
(24201, 24201),
(25700, 25700),
(25701, 25701);

INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `gossip_menu_id`, `type`, `rank`, `HealthModifier`, `DamageModifier`, `unit_flags`, `dynamicflags`, `type_flags`, `flags_extra`, `CreatureImmunitiesId`, `lootid`, `AIName`, `VerifiedBuild`, `unit_class`, `BaseAttackTime`, `RangeAttackTime`, `unit_flags2`) VALUES
(254803, 'Crusader Stantz', 'The Argent Dawn', 60, 60, 814, 1, 24200, 7, 0, 2.5, 1, 512, 0, 0, 2, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(254801, 'Crusader Venkman', 'The Argent Dawn', 60, 60, 814, 1, 25700, 7, 0, 2.5, 1, 512, 0, 0, 2, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(254802, 'Crusader Spengler', 'The Argent Dawn', 60, 60, 814, 3, 25701, 7, 0, 2.5, 1, 512, 0, 0, 2, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(254798, 'Crusader Zeddemore', 'The Argent Dawn', 60, 60, 814, 1, 24201, 7, 0, 2.5, 1, 512, 0, 0, 2, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(254901, 'Jenine', NULL, 60, 60, 35, 0, 0, 1, 0, 2.5, 1, 768, 0, 0, 2, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(254900, 'Slimer', NULL, 60, 60, 35, 0, 0, 10, 0, 2.5, 1, 768, 0, 0, 2, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(512263, 'Sedated Assistant', NULL, 55, 55, 35, 0, 0, 10, 0, 2.016, 1, 768, 0, 0, 2, 0, 0, '', 12340, 1, 2000, 2000, 2048)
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

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (254798, 254801, 254802, 254803, 254900, 254901, 512263);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(254803, 0, 49, 1, 1.0),
(254801, 0, 49, 1, 1.0),
(254802, 0, 49, 1, 1.0),
(254798, 0, 49, 1, 1.0),
(254901, 0, 28918, 1, 1.0),
(254900, 0, 10029, 1, 1.0),
(512263, 0, 10972, 1, 1.0);

DELETE FROM `creature_display_preset` WHERE `entry` IN (254798, 254801, 254802, 254803);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(254803, 49, 1, 0, 1, 0, 1, 1, 2, 8, 0, 0, 25412, 0, 16692, 6317, 6318, 3474, 0, 14322, 11750, 10688),
(254801, 49, 1, 0, 1, 0, 3, 1, 1, 8, 0, 0, 25412, 0, 16692, 6317, 6318, 3474, 0, 14322, 11750, 10688),
(254802, 49, 1, 0, 1, 1, 2, 9, 0, 8, 0, 0, 25412, 0, 16692, 6317, 6318, 3474, 0, 14322, 11750, 10688),
(254798, 49, 1, 0, 1, 8, 1, 9, 0, 7, 0, 0, 25412, 0, 16692, 6317, 6318, 3474, 0, 14322, 11750, 10688);

DELETE FROM `creature_template_addon` WHERE `entry` IN (254802, 254803, 512263);
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`, `emote`, `auras`) VALUES
(254803, 0, 1, 378, NULL),
(254802, 0, 1, 69, NULL),
(512263, 7, 1, 0, '47923');

DELETE FROM `creature` WHERE `guid` IN (12830000, 12830001, 12830002, 12830003, 12830004, 12830005, 12830006, 12830007, 12830008);
INSERT INTO `creature` (`guid`, `id`, `map`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `Comment`) VALUES
(12830000, 254803, 0, 0, 2216.59, -4650.52, 73.842, 2.97, 120, 'Stantz at the fire'),
(12830001, 254801, 0, 0, 2214.6, -4650.18, 73.84, 6.09, 120, 'Venkman facing Stantz'),
(12830002, 254802, 0, 0, 2224.43, -4651.1, 73.848, 0.58, 120, 'Spengler at the campaign map, SuperTrack 8606'),
(12830003, 254798, 0, 0, 2216.92, -4655.6, 73.843, 1.87, 120, 'Zeddemore between the tents'),
(12830004, 254901, 0, 0, 2205.94, -4651.53, 73.791, 4.67, 120, 'Jenine at the hay beside the cart'),
(12830005, 254900, 0, 0, 2228.41, -4656.27, 73.988, 4.84, 120, 'Slimer behind the east tent'),
(12830006, 512263, 0, 0, 3300.74, -3620.31, 149.032, 1.16, 120, 'Sedated Assistant on the rear operating table'),
(12830007, 16378, 0, 1, 2256.055, -5306.968, 82.139, 6, 120, 'Argent Sentry beside the wanted notice'),
(12830008, 16509, 0, 0, 2254.48, -5298.78, 82.167, 0.24, 120, 'Argent Warhorse along the fence');

INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `size`, `Data1`, `Data8`, `VerifiedBuild`) VALUES
(836216, 2, 2491, 'Wanted: Construct Surgeon', 1, 550000, 1, 12340),
(97386, 5, 63354, 'Scourge Plague Barrel Green RPG Prop', 1, 0, 0, 12340),
(97389, 5, 84063, 'Undead Operating Table RPG Prop', 0.72, 0, 0, 12340),
(97390, 5, 85821, 'Undead Construct Table RPG Prop', 0.68, 0, 0, 12340),
(97391, 5, 8364, 'Forsaken Plague Cistern RPG Prop', 0.146, 0, 0, 12340)
ON DUPLICATE KEY UPDATE
  `type` = VALUES(`type`),
  `displayId` = VALUES(`displayId`),
  `name` = VALUES(`name`),
  `size` = VALUES(`size`),
  `Data1` = VALUES(`Data1`),
  `Data8` = VALUES(`Data8`),
  `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (836216);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(836216, 0, 4);

DELETE FROM `gameobject` WHERE `guid` IN (12830000, 12830001, 12830002, 12830003, 12830004, 12830005, 12830006);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(12830000, 836216, 0, 2255.754, -5308.587, 82.09, 6.23945, 0.02186591, -0.99976091, 0, 255, 1, 'Wanted notice beside the steps at Light’s Hope'),
(12830001, 97391, 0, 3297.59, -3619.52, 147.838, 3.18, 0.99981562, -0.01920249, 0, 255, 1, 'Cistern below the rear arch'),
(12830002, 97390, 0, 3294.16, -3619.86, 147.806, 4.81, 0.67176778, -0.7407618, 0, 255, 1, 'Unfinished construct left of cistern'),
(12830003, 97386, 0, 3302.44, -3620.27, 147.819, 0.1, 0.04997917, 0.99875026, 0, 255, 1, 'Sealed barrel beside the assistant'),
(12830004, 97389, 0, 3293.99, -3627.24, 147.819, 0.07, 0.03499285, 0.99938756, 0, 255, 1, 'Operating table by the left pillar'),
(12830005, 97389, 0, 3298.17, -3627.11, 147.819, 3.21, 0.99941511, -0.034197, 0, 255, 1, 'Operating table by the right pillar'),
(12830006, 97389, 0, 3300.55, -3620.47, 147.819, 2.95, 0.99541504, 0.09564987, 0, 255, 1, 'Rear table supporting the sedated assistant');

-- Level the tilted operating surface under the assistant.
UPDATE `gameobject` SET `rotation0` = 0.01248481, `rotation1` = 0.12992773, `rotation2` = 0.98689913, `rotation3` = 0.09483158
WHERE `guid` = 12830006 AND `id` = 97389 AND `map` = 0;

DELETE FROM `gameobject_queststarter` WHERE `quest` IN (550000);
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
(836216, 550000);

DELETE FROM `creature_queststarter` WHERE `quest` IN (550001);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(254802, 550001);

DELETE FROM `creature_questender` WHERE `quest` IN (550000, 550001);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(254802, 550001),
(11035, 550000);
