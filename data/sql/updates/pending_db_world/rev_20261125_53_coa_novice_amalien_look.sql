-- Novice Amalien (256293): look set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 256293 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(256293, 56, 4, 1, 1, 6, 3, 10, 27, 26, 0, 0, 0, 0, 32393, 4194, 7075, 2083, 13249, 0, 21952, 0);
