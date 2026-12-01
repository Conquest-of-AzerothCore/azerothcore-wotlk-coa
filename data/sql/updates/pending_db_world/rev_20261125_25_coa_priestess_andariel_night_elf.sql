-- Priestess Andariel (82339): night elf with purple hair (colour 7), same World Edit outfit and staff (user pick)
UPDATE `creature_template_model` SET `CreatureDisplayID` = 56 WHERE `CreatureID` = 82339 AND `Idx` = 0;

DELETE FROM `creature_display_preset` WHERE `entry` = 82339 AND `display_id` IN (50, 56);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(82339, 56, 4, 1, 1, 2, 2, 4, 7, 0, 0, 0, 146148, 0, 144305, 144307, 0, 166155, 0, 11471, 0, 0);
