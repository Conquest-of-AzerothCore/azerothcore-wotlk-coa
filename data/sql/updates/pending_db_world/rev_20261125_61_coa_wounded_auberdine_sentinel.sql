-- Wounded Auberdine Sentinel (99100): spot and bandaged look set in game with World Edit
UPDATE `creature` SET `position_x` = 6403.429, `position_y` = 530.943, `position_z` = 24.775, `orientation` = 5.9486 WHERE `guid` = 12140155 AND `id` = 99100;
UPDATE `creature_template_model` SET `CreatureDisplayID` = 56 WHERE `CreatureID` = 99100 AND `Idx` = 0;

DELETE FROM `creature_display_preset` WHERE `entry` = 99100 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(99100, 56, 4, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 49652, 0, 0, 152016, 154236, 0, 0, 0, 0);
