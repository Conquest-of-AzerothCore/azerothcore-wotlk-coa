-- Oko'dai (502941): spot and look set in game with World Edit
UPDATE `creature` SET `position_x` = 9708.976, `position_y` = 937.608, `position_z` = 1290.678, `orientation` = 2.6224, `Comment` = 'Oko''dai: Dolanaar graveyard (World Edit)' WHERE `guid` = 12142419 AND `id` = 502941;
UPDATE `creature_template_model` SET `CreatureDisplayID` = 56 WHERE `CreatureID` = 502941 AND `Idx` = 0;

DELETE FROM `creature_display_preset` WHERE `entry` = 502941 AND `display_id` IN (55, 56);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(502941, 56, 4, 1, 1, 10, 0, 2, 4, 0, 0, 0, 0, 0, 14973, 0, 0, 74328, 0, 0, 0, 0);
