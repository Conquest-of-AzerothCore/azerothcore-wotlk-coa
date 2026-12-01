-- Pak Thunderhoof (602772): look set in game with World Edit, empty-handed as exported
DELETE FROM `creature_display_preset` WHERE `entry` = 602772 AND `display_id` = 16125;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(602772, 16125, 11, 0, 1, 6, 5, 7, 1, 0, 0, 74292, 146872, 0, 64577, 64576, 0, 0, 0, 165928, 0, 0);

UPDATE `creature` SET `equipment_id` = 0 WHERE `id` = 602772;
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 602772;
