-- Mydira (50248): spot, sheathed weapon, look and weapon set in game with World Edit
UPDATE `creature` SET `position_x` = 9958.695, `position_y` = 887.523, `position_z` = 1316.619, `orientation` = 2.1393 WHERE `guid` = 9007722 AND `id` = 50248;

DELETE FROM `creature_addon` WHERE `guid` = 9007722;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9007722, 0, 0, 0, 0, 0, 0, '');

DELETE FROM `creature_display_preset` WHERE `entry` = 50248 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(50248, 56, 4, 1, 8, 5, 0, 5, 7, 6, 0, 0, 146149, 0, 9676, 0, 0, 154342, 0, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 50248;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(50248, 1, 18571, 0, 0, 0);
