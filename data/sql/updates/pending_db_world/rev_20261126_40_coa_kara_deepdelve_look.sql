-- Kara Deepdelve (41701): look set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 41701 AND `display_id` = 54;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(41701, 54, 3, 1, 1, 1, 5, 9, 3, 3, 0, 0, 0, 590, 1638, 0, 3775, 11071, 2161, 0, 0, 0);
