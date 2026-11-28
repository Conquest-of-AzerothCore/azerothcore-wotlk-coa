-- Aelyndra (162868) spot and Ysildora (603420) look and Riverside Staff, set in game with World Edit
UPDATE `creature` SET `position_x` = 9853.74, `position_y` = 944.068, `position_z` = 1307.466, `orientation` = 4.7469 WHERE `guid` = 9007730 AND `id` = 162868;

DELETE FROM `creature_display_preset` WHERE `entry` = 603420 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(603420, 56, 4, 1, 1, 2, 3, 2, 3, 0, 0, 0, 0, 0, 20337, 0, 0, 106197, 15584, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 603420;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(603420, 1, 1473, 0, 0, 0);
