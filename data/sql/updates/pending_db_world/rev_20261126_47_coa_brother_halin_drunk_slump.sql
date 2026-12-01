-- Brother Halin (991489) outside the Tapworks outhouse: the incapacitated drunk slump (emote state 64) instead of a
-- kneel, chosen in game by the user; the sleep Zzz aura stays
DELETE FROM `creature_addon` WHERE `guid` = 12142100;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12142100, 0, 0, 0, 1, 64, 0, '55474');
