-- Dolanaar: a Nightsaber and two Strigid Owls removed, and Nyoma and Zarrin moved, in game with World Edit
DELETE FROM `creature_addon` WHERE `guid` IN (47377, 47383, 49897);
DELETE FROM `creature` WHERE (`guid` = 49897 AND `id` = 2042) OR (`guid` IN (47377, 47383) AND `id` = 1995);

UPDATE `creature` SET `position_x` = 9887.421, `position_y` = 904.554, `position_z` = 1306.082, `orientation` = 2.1735
WHERE `guid` = 46886 AND `id` = 4265;
UPDATE `creature` SET `position_x` = 9882.561, `position_y` = 908.994, `position_z` = 1306.1, `orientation` = 5.9646
WHERE `guid` = 46718 AND `id` = 6286;
