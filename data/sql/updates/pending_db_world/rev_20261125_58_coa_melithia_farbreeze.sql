-- Melithia Farbreeze (256285): spot, scale 0.9, look and sword set in game with World Edit
UPDATE `creature` SET `position_x` = 6339.188, `position_y` = 524.542, `position_z` = 17.825, `orientation` = 6.2769 WHERE `guid` = 12140160 AND `id` = 256285;
UPDATE `creature_template_model` SET `DisplayScale` = 0.9 WHERE `CreatureID` = 256285 AND `Idx` = 0 AND `CreatureDisplayID` = 56;

DELETE FROM `creature_display_preset` WHERE `entry` = 256285 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(256285, 56, 4, 1, 1, 3, 5, 7, 18, 0, 0, 0, 0, 1249, 11148, 0, 13298, 13328, 11145, 11066, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 256285;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(256285, 1, 18502, 0, 0, 0);
