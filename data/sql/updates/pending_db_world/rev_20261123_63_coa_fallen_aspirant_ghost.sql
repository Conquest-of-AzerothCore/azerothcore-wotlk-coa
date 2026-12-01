-- Fallen Aspirant (161782): look and weapon set in game with World Edit, and the translucent blue Ghost Visual (22650)
-- the risen Aspirants show in CoA live footage (fGNEWbBTCIk 00:16:52). Each rises as a night elf man or woman with
-- random skin, face, hair and facial features from the standard night elf options.
DELETE FROM `creature_template_model` WHERE `CreatureID` = 161782;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(161782, 0, 55, 1, 1),
(161782, 1, 56, 1, 1);

DELETE FROM `creature_display_preset` WHERE `entry` = 161782;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(161782, 55, 4, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 148802, 0, 32562, 155798, 75646, 0, 0, 0),
(161782, 56, 4, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 148802, 0, 32562, 155798, 75646, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 161782;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(161782, 1, 2497, 0, 0);

DELETE FROM `creature_template_addon` WHERE `entry` = 161782;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(161782, 0, 0, 0, 1, 0, 0, '22650');

DELETE FROM `creature_display_preset_variety` WHERE `entry` = 161782;
INSERT INTO `creature_display_preset_variety` (`entry`, `gender`, `skins`, `faces`, `hair_styles`, `hair_colors`, `facial_hairs`) VALUES
(161782, 0, '0-8', '0-8', '0-6', '0-7', '0-5'),
(161782, 1, '0-8', '0-8', '0-6', '0-7', '0-9');
