-- Shandrisar (162955): spot, sitting pose and look set in game with World Edit
UPDATE `creature` SET `position_x` = 9823.984, `position_y` = 851.135, `position_z` = 1302.86, `orientation` = 4.6736 WHERE `guid` = 9007734 AND `id` = 162955;

DELETE FROM `creature_addon` WHERE `guid` = 9007734;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9007734, 0, 0, 1, 1, 0, 0, '');

DELETE FROM `creature_display_preset` WHERE `entry` = 162955 AND `display_id` = 55;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(162955, 55, 4, 0, 1, 5, 3, 5, 22, 2, 0, 0, 0, 0, 23759, 0, 11492, 23767, 0, 6522, 0, 0);
