-- Shayla Runewander (602911): look and paired blades set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 602911 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(602911, 56, 4, 1, 1, 2, 7, 3, 6, 0, 0, 0, 146379, 0, 15532, 13209, 36167, 36169, 65576, 15535, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 602911;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(602911, 1, 30749, 30749, 0, 0);
