-- Taldren's room as in AscenSS 072426-180312: Taldren and Taleia at the bedside, the Injured Sentinel asleep on the bed,
-- and two students studying a healthy bear by the east windows (unowned cache gossip 51 and 52).
UPDATE `creature` SET `position_x` = 6377.0, `position_y` = 445.2, `position_z` = 64.21, `orientation` = 2.45 WHERE `guid` = 12140142 AND `id` = 256294;
UPDATE `creature` SET `position_x` = 6376.3, `position_y` = 447.4, `position_z` = 64.39, `orientation` = 3.6 WHERE `guid` = 12140143 AND `id` = 256289;
UPDATE `creature` SET `position_x` = 6377.2, `position_y` = 430.4, `position_z` = 64.18, `orientation` = 3.24 WHERE `guid` = 12140144 AND `id` = 256292;
UPDATE `creature` SET `position_x` = 6373.8, `position_y` = 430.7, `position_z` = 64.18, `orientation` = 5.98 WHERE `guid` = 12140146 AND `id` = 256291;

DELETE FROM `npc_text` WHERE `ID` IN (9900051, 9900052);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`, `em0_0`, `VerifiedBuild`) VALUES
(9900051, 'I''m unconvinced. We’re just looking at a bear that hasn’t been unlucky yet.$B$BI’ve seen ‘clean’ ones turn overnight—no wounds, no warning, just… gone. We can prod it, measure it, write our notes, but the rot always finds a way in.$B$BBest we can do is be ready for when it does.', 'I''m unconvinced. We’re just looking at a bear that hasn’t been unlucky yet.$B$BI’ve seen ‘clean’ ones turn overnight—no wounds, no warning, just… gone. We can prod it, measure it, write our notes, but the rot always finds a way in.$B$BBest we can do is be ready for when it does.', 0, 0, 1, 0, 0),
(9900052, 'Look at its eyes—clear, steady. That’s always the first place the corruption shows, a dulling of the spirit before the body follows.$B$BIf we can learn what keeps it untouched, truly untouched, we might yet shield the others.', 'Look at its eyes—clear, steady. That’s always the first place the corruption shows, a dulling of the spirit before the body follows.$B$BIf we can learn what keeps it untouched, truly untouched, we might yet shield the others.', 0, 0, 1, 0, 0);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (9900051, 9900052);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(9900051, 9900051),
(9900052, 9900052);

UPDATE `creature_template` SET `gossip_menu_id` = 9900052, `npcflag` = `npcflag` | 1 WHERE `entry` = 256292;
UPDATE `creature_template` SET `gossip_menu_id` = 9900051, `npcflag` = `npcflag` | 1 WHERE `entry` = 256291;

-- The bear has no cached entry; a local non-combat template with the stock Thistle Bear display.
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `rank`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `lootid`, `mingold`, `maxgold`, `BaseAttackTime`, `RangeAttackTime`, `detection_range`, `AIName`, `HealthModifier`, `ManaModifier`, `flags_extra`)
VALUES
(9925600, 'Thistle Bear', NULL, 0, 11, 11, 35, 0, 0, 1, 768, 2048, 1, 0, 0, 0, 2000, 2000, 20, '', 1, 1, 2)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `subname` = VALUES(`subname`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `rank` = VALUES(`rank`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `type` = VALUES(`type`), `lootid` = VALUES(`lootid`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`), `detection_range` = VALUES(`detection_range`), `AIName` = VALUES(`AIName`), `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`), `flags_extra` = VALUES(`flags_extra`);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 9925600;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9925600, 0, 1006, 1, 1, 0);

DELETE FROM `creature` WHERE `guid` IN (12142415, 12142416);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142415, 255175, 1, 0, 0, 1, 1, 0, 6374.94, 446.91, 65.18, 1.81, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Injured Sentinel: asleep on the bed in Taldren''s room (SS 180312)'),
(12142416, 9925600, 1, 0, 0, 1, 1, 0, 6375.4, 430.2, 64.18, 0.11, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Thistle Bear: studied by Lethilas and Garethan (SS 180312)');

DELETE FROM `creature_addon` WHERE `guid` IN (12142415, 12142416);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12142415, 0, 0, 3, 1, 0, 0, NULL),
(12142416, 0, 0, 0, 1, 0, 0, NULL);
