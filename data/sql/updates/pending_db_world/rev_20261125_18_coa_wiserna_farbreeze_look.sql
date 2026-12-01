-- Wiserna Farbreeze (256284): the user picked design option 2 (grey Moon Robes of Elune, Alliance Cord), unarmed
DELETE FROM `creature_display_preset` WHERE `entry` = 256284 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(256284, 56, 4, 1, 1, 13, 14, 11, 5, 0, 0, 0, 0, 0, 21702, 2559, 0, 0, 0, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 256284;
UPDATE `creature` SET `equipment_id` = 0 WHERE `id` = 256284;
