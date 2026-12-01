-- Lorekeeper Thavia (255169): spot, size 1.2, seated on a high chair, look and empty hands, set in game with World Edit
UPDATE `creature` SET `position_x` = 6325.563, `position_y` = 447.051, `position_z` = 22.115, `orientation` = 1.3038,
    `equipment_id` = 0
WHERE `guid` = 12140159 AND `id` = 255169;
UPDATE `creature_addon` SET `bytes1` = 6, `emote` = 0 WHERE `guid` = 12140159;
UPDATE `creature_template_model` SET `DisplayScale` = 1.2 WHERE `CreatureID` = 255169 AND `Idx` = 0 AND `CreatureDisplayID` = 56;

DELETE FROM `creature_display_preset` WHERE `entry` = 255169 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(255169, 56, 4, 1, 1, 17, 3, 9, 18, 0, 0, 0, 0, 0, 21702, 0, 0, 0, 11368, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 255169;
