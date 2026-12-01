-- Moonpriest Ty'lera (650326): look and paired glaives set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 650326 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(650326, 56, 4, 1, 1, 0, 2, 4, 22, 3, 0, 0, 164031, 0, 143965, 67308, 143963, 2006, 0, 141881, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 650326;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(650326, 1, 14882, 14882, 0, 0);
