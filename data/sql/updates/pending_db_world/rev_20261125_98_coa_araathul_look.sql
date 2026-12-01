-- Araathul (162964): look set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 162964 AND `display_id` = 16125;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(162964, 16125, 11, 0, 2, 2, 1, 4, 4, 0, 0, 0, 147046, 0, 21637, 150989, 32037, 32040, 24922, 32039, 0, 0);
