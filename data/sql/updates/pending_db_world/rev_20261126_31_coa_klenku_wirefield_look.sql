-- Klenku Wirefield (41715): look set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 41715 AND `display_id` = 1564;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(41715, 1564, 7, 1, 1, 12, 0, 2, 1, 0, 0, 15170, 0, 0, 8233, 0, 0, 11072, 0, 0, 0, 0);
