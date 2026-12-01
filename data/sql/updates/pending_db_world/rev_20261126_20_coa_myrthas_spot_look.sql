-- Myrthas (162867): spot and look set in game with World Edit
UPDATE `creature` SET `position_x` = 9833.426, `position_y` = 937.096, `position_z` = 1306.377, `orientation` = 2.5348 WHERE `guid` = 9007727 AND `id` = 162867;

DELETE FROM `creature_display_preset` WHERE `entry` = 162867 AND `display_id` = 55;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(162867, 55, 4, 0, 1, 36, 1, 9, 4, 0, 0, 0, 0, 0, 10039, 11159, 13109, 11160, 0, 0, 0, 0);
