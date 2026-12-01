-- Amanda the Reaver (50295), Shadowglen trainer: a night elf woman with the look, blade and facing set in game with
-- World Edit, with her blade sheathed (her earlier human look was a stand-in)
UPDATE `creature` SET `orientation` = 4.6019 WHERE `guid` = 9004100 AND `id` = 50295;

DELETE FROM `creature_template_model` WHERE `CreatureID` = 50295;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(50295, 0, 56, 1, 1);

DELETE FROM `creature_display_preset` WHERE `entry` = 50295;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(50295, 56, 4, 1, 1, 10, 5, 1, 18, 4, 0, 72526, 72527, 72081, 72524, 72523, 72522, 72525, 7474, 72521, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 50295;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(50295, 1, 212994, 0, 0);

DELETE FROM `creature_addon` WHERE `guid` = 9004100;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9004100, 0, 0, 0, 0, 0, 0, '');
