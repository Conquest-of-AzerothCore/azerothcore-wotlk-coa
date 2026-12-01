-- Volaris Duskwalker (256297): look set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 256297 AND `display_id` = 55;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(256297, 55, 4, 0, 1, 20, 2, 0, 10, 0, 0, 0, 0, 0, 12930, 7472, 7075, 17001, 10831, 0, 0, 0);
