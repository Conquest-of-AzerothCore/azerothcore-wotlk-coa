-- Adrilia Soultemper (162880): spot and look set in game with World Edit, empty-handed as exported
UPDATE `creature` SET `position_x` = 10055.6, `position_y` = 910.91, `position_z` = 1416.837, `orientation` = 2.4449, `equipment_id` = 0 WHERE `guid` = 9007100 AND `id` = 162880;

DELETE FROM `creature_display_preset` WHERE `entry` = 162880 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(162880, 56, 4, 1, 1, 1, 1, 1, 4, 0, 0, 14585, 146407, 0, 147094, 0, 152016, 154236, 0, 156778, 133631, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 162880;
