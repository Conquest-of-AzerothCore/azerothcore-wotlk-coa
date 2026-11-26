-- Zarrin (6286): spot and working emote set in game with World Edit
UPDATE `creature` SET `position_x` = 9883.897, `position_y` = 907.942, `position_z` = 1306.102, `orientation` = 5.8943 WHERE `guid` = 46718 AND `id` = 6286;
UPDATE `creature_addon` SET `emote` = 69 WHERE `guid` = 46718;
