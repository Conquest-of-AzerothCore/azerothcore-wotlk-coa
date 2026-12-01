-- Auberdine saber pen: Gilaria and Volaris Duskwalker and their three sabers set in game with World Edit
UPDATE `creature` SET `position_x` = 6451.926, `position_y` = 506.112, `position_z` = 6.686, `orientation` = 2.5189
WHERE `guid` = 12140147 AND `id` = 256299;
UPDATE `creature` SET `position_x` = 6452.968, `position_y` = 515.504, `position_z` = 6.295, `orientation` = 3.5242
WHERE `guid` = 12140148 AND `id` = 256297;
UPDATE `creature` SET `position_x` = 6449.670, `position_y` = 517.193, `position_z` = 6.438, `orientation` = 4.2429
WHERE `guid` = 12140173 AND `id` = 12358;
UPDATE `creature` SET `position_x` = 6453.136, `position_y` = 508.694, `position_z` = 6.422, `orientation` = 2.7074
WHERE `guid` = 12140176 AND `id` = 12360;
UPDATE `creature` SET `position_x` = 6454.767, `position_y` = 514.963, `position_z` = 6.206, `orientation` = 3.4535
WHERE `guid` = 12140175 AND `id` = 454723;
-- Frostsaber sleeping, Nightsaber sitting
UPDATE `creature_addon` SET `bytes1` = 3, `emote` = 0 WHERE `guid` = 12140173;
UPDATE `creature_addon` SET `bytes1` = 1, `emote` = 0 WHERE `guid` = 12140176;
