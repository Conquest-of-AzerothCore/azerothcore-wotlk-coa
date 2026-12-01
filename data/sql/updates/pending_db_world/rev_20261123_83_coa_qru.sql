-- Q'ru (502772), Shadowglen trainer: look and staff set in game with World Edit, staff sheathed (her earlier look was
-- a stand-in)
DELETE FROM `creature_display_preset` WHERE `entry` = 502772 AND `display_id` = 16126;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(502772, 16126, 11, 1, 1, 8, 7, 8, 6, 2, 0, 27499, 27537, 0, 27364, 27361, 27367, 27366, 27362, 27365, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 502772;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(502772, 1, 116640, 0, 0);

DELETE FROM `creature_addon` WHERE `guid` = 9004103;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9004103, 0, 0, 0, 0, 0, 0, '');
