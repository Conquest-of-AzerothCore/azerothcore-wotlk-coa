-- Archdruid Taldren Featherroot (256294): look set in game with World Edit, unarmed
DELETE FROM `creature_display_preset` WHERE `entry` = 256294 AND `display_id` = 55;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(256294, 55, 4, 0, 1, 7, 0, 0, 2, 1, 0, 26114, 106213, 0, 0, 0, 106226, 0, 106192, 0, 0, 0);
