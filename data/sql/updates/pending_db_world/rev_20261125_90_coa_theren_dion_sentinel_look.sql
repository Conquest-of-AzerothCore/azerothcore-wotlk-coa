-- Theren-Dion Sentinel (162873): live July 2026 footage shows a different outfit from the stock Teldrassil Sentinel
-- stand-in (her CoA display 652421 is not in the client); look, glaive and bow set in game with World Edit.
UPDATE `creature_template_model` SET `CreatureDisplayID` = 56 WHERE `CreatureID` = 162873 AND `Idx` = 0;

DELETE FROM `creature_display_preset` WHERE `entry` = 162873 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(162873, 56, 4, 1, 1, 0, 0, 0, 0, 0, 0, 20459, 0, 0, 21016, 21012, 21013, 21014, 0, 22038, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 162873;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(162873, 1, 14881, 0, 2550, 0);
