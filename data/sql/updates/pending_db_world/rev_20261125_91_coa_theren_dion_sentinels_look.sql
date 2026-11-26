-- Every Theren-Dion Sentinel (162856, 162870-162872, 162970) takes the look, glaive and bow the user set on 162873 from
-- the live July 2026 footage; the stock Teldrassil Sentinel stand-ins go.
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (162856, 162870, 162871, 162872, 162970);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(162856, 0, 56, 1, 1, 0),
(162870, 0, 56, 1, 1, 0),
(162871, 0, 56, 1, 1, 0),
(162872, 0, 56, 1, 1, 0),
(162970, 0, 56, 1, 1, 0);

DELETE FROM `creature_display_preset` WHERE `entry` IN (162856, 162870, 162871, 162872, 162970) AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(162856, 56, 4, 1, 1, 0, 0, 0, 0, 0, 0, 20459, 0, 0, 21016, 21012, 21013, 21014, 0, 22038, 0, 0),
(162870, 56, 4, 1, 1, 0, 0, 0, 0, 0, 0, 20459, 0, 0, 21016, 21012, 21013, 21014, 0, 22038, 0, 0),
(162871, 56, 4, 1, 1, 0, 0, 0, 0, 0, 0, 20459, 0, 0, 21016, 21012, 21013, 21014, 0, 22038, 0, 0),
(162872, 56, 4, 1, 1, 0, 0, 0, 0, 0, 0, 20459, 0, 0, 21016, 21012, 21013, 21014, 0, 22038, 0, 0),
(162970, 56, 4, 1, 1, 0, 0, 0, 0, 0, 0, 20459, 0, 0, 21016, 21012, 21013, 21014, 0, 22038, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (162856, 162870, 162871, 162872, 162970);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(162856, 1, 14881, 0, 2550, 0),
(162870, 1, 14881, 0, 2550, 0),
(162871, 1, 14881, 0, 2550, 0),
(162872, 1, 14881, 0, 2550, 0),
(162970, 1, 14881, 0, 2550, 0);
