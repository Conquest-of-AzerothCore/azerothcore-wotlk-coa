-- Sally Vernal (776782): spot, sitting pose and look set in game with World Edit
UPDATE `creature` SET `position_x` = -10575.159, `position_y` = 1213.902, `position_z` = 31.589, `orientation` = 3.2751,
  `Comment` = 'Sally Vernal (outside the town hall, sitting by the crates)' WHERE `guid` = 9950153 AND `id` = 776782;
UPDATE `creature_addon` SET `bytes1` = 1 WHERE `guid` = 9950153;
UPDATE `creature_template_model` SET `CreatureDisplayID` = 50 WHERE `CreatureID` = 776782 AND `Idx` = 0;

DELETE FROM `creature_display_preset` WHERE `entry` = 776782 AND `display_id` = 50;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(776782, 50, 1, 1, 1, 8, 0, 4, 0, 0, 0, 0, 0, 147960, 0, 13164, 6639, 12955, 0, 0, 0, 0);
