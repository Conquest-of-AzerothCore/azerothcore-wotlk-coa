-- Alasha'anir Vilebite (50243): look set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 50243 AND `display_id` = 55;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(50243, 55, 4, 0, 1, 21, 0, 1, 0, 0, 0, 0, 22811, 0, 20484, 13524, 0, 0, 7300, 0, 0, 0);
