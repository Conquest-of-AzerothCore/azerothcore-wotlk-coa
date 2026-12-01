-- Flowzie the Fel-Touched (50344) and Aheravara (502780), Shadowglen trainers: turned, and Flowzie given her look and
-- weapons in game with World Edit (her old look was a stand-in)
UPDATE `creature` SET `orientation` = 0.4251 WHERE `guid` = 9004101 AND `id` = 50344;
UPDATE `creature` SET `orientation` = 6.1788 WHERE `guid` = 9004104 AND `id` = 502780;

DELETE FROM `creature_display_preset` WHERE `entry` = 50344 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(50344, 56, 4, 1, 1, 19, 1, 3, 8, 10, 0, 145528, 108257, 138409, 114107, 33540, 142322, 155561, 114619, 81604, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 50344;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(50344, 1, 109646, 65791, 0);
