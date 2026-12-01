-- Khara Deepwater, Lemma Brasscog and Klack Powderkeg spots and Brother Bran's look set in game with World Edit
UPDATE `creature` SET `position_x` = -5207.282, `position_y` = -3101.115, `position_z` = 303.364, `orientation` = 4.6094 WHERE `guid` = 8298 AND `id` = 1684;
UPDATE `creature` SET `position_x` = -5226.145, `position_y` = -3107.022, `position_z` = 301.992, `orientation` = 4.633 WHERE `guid` = 12142111 AND `id` = 41710;
UPDATE `creature` SET `position_x` = -5228.286, `position_y` = -3108.664, `position_z` = 302.056, `orientation` = 5.6305 WHERE `guid` = 12142112 AND `id` = 41712;

DELETE FROM `creature_display_preset` WHERE `entry` = 991487 AND `display_id` = 53;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(991487, 53, 3, 0, 1, 1, 0, 3, 4, 1, 0, 0, 0, 12457, 32724, 11062, 6639, 13465, 0, 9925, 0, 0);
