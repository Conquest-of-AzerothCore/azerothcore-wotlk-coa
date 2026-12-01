-- Loch Modan looks set in game with World Edit: Greta Emberstone, Thorgrim Kegbeard and Balgrun Heavyhand at the shore
-- hut, Brothers Grimnor and Morin at the Tapworks; Wreckage Piece (95531) tilted and set to 0.8 size
DELETE FROM `creature_display_preset` WHERE (`entry` = 41706 AND `display_id` = 54) OR (`entry` IN (41708, 991488, 41705, 991486) AND `display_id` = 53);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(41706, 54, 3, 1, 1, 1, 2, 5, 3, 0, 0, 52113, 0, 590, 78248, 21471, 13184, 541, 0, 0, 0, 78206),
(41708, 53, 3, 0, 1, 1, 4, 6, 15, 1, 0, 0, 0, 5258, 0, 21471, 4208, 11071, 0, 0, 0, 78206),
(991488, 53, 3, 0, 1, 3, 6, 0, 5, 4, 0, 0, 0, 0, 66158, 66148, 66168, 66153, 0, 0, 0, 0),
(41705, 53, 3, 0, 1, 4, 2, 2, 1, 2, 0, 0, 0, 0, 66198, 21471, 66203, 66193, 66208, 0, 0, 78206),
(991486, 53, 3, 0, 1, 1, 3, 4, 1, 2, 0, 40104, 0, 0, 66155, 66145, 66165, 66150, 0, 0, 0, 0);

UPDATE `gameobject_template` SET `size` = 0.8 WHERE `entry` = 95531;
UPDATE `gameobject` SET `position_x` = -5370.213, `position_y` = -3730.6, `position_z` = 299.837, `orientation` = 1.5504, `rotation0` = 0.151466, `rotation1` = -0.154587, `rotation2` = -0.683272, `rotation3` = -0.697352 WHERE `guid` = 6941035 AND `id` = 95531;
