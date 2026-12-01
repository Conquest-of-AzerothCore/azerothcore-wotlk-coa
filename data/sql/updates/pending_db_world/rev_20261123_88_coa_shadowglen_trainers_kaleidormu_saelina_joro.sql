-- Shadowglen trainers set in game with World Edit (their earlier looks were stand-ins): Kaleidormu (502821) a high
-- elf man at 1.25 size with the Time-Lost Scythe sheathed, Saelina Shedana (502831) and Joro Rapidspyre (502871) new
-- looks, and Joro and Huntress Naalia (50326) placed
UPDATE `creature` SET `orientation` = 1.9095 WHERE `guid` = 9004114 AND `id` = 502871;
UPDATE `creature` SET `position_x` = 10529.184, `position_y` = 781.232, `position_z` = 1329.599, `orientation` = 2.9368
WHERE `guid` = 9004112 AND `id` = 50326;

DELETE FROM `creature_template_model` WHERE `CreatureID` = 502821;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(502821, 0, 15476, 1.25, 1);

DELETE FROM `creature_display_preset` WHERE `entry` IN (502821, 502831, 502871);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(502821, 15476, 10, 0, 1, 22, 3, 10, 22, 1, 0, 0, 135970, 53683, 50870, 140543, 0, 135967, 0, 136011, 0, 0),
(502831, 56, 4, 1, 1, 5, 1, 0, 7, 20, 0, 0, 14753, 147671, 148602, 15579, 152145, 2431, 7474, 0, 0, 0),
(502871, 1563, 7, 0, 1, 3, 0, 1, 5, 4, 0, 83065, 83073, 8998, 83070, 83067, 83072, 83069, 83074, 83071, 83066, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (502821, 502831);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(502821, 1, 6064647, 0, 0),
(502831, 1, 5529444, 0, 0);

DELETE FROM `creature_addon` WHERE `guid` = 9004109;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9004109, 0, 0, 0, 0, 0, 0, '');
