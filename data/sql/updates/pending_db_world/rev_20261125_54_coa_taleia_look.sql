-- Taleia Featherroot (256289): look set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 256289 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(256289, 56, 4, 1, 1, 14, 3, 1, 0, 26, 0, 0, 0, 0, 9404, 5028, 7075, 2083, 13249, 7594, 31657, 0);
