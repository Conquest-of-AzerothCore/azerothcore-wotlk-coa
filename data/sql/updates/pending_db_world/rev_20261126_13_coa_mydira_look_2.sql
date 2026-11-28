-- Mydira (50248): updated look set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 50248 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(50248, 56, 4, 1, 8, 20, 1, 1, 25, 9, 0, 0, 146149, 0, 9676, 0, 0, 154342, 0, 143607, 0, 163699);
