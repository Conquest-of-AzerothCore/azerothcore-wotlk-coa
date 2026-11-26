-- Auberdine: Nyadriss Verdantsong and Felitha Owlgaze moved, and Lorekeeper Elthare's look and Mystic Tome, set in game
-- with World Edit
UPDATE `creature` SET `position_x` = 6323.222, `position_y` = 478.865, `position_z` = 20.029, `orientation` = 0.6464
WHERE `guid` = 12140151 AND `id` = 256302;
UPDATE `creature` SET `position_x` = 6321.622, `position_y` = 481.874, `position_z` = 19.834, `orientation` = 0.2843
WHERE `guid` = 12140150 AND `id` = 256276;

DELETE FROM `creature_display_preset` WHERE `entry` = 255170 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(255170, 56, 4, 1, 1, 16, 2, 4, 4, 0, 0, 0, 128129, 0, 127698, 129790, 0, 0, 127696, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 255170;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(255170, 1, 0, 43515, 0);
