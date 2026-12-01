-- Nymira (162869): spot, sitting pose and look set in game with World Edit
UPDATE `creature` SET `position_x` = 9784.511, `position_y` = 973.214, `position_z` = 1304.936, `orientation` = 2.2422 WHERE `guid` = 9007728 AND `id` = 162869;

DELETE FROM `creature_addon` WHERE `guid` = 9007728;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9007728, 0, 0, 1, 1, 0, 0, '');

DELETE FROM `creature_display_preset` WHERE `entry` = 162869 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(162869, 56, 4, 1, 1, 8, 0, 9, 3, 0, 0, 0, 0, 0, 6643, 11062, 11192, 11072, 0, 11063, 0, 0);
