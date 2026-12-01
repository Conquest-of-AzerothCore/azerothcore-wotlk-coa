-- The three Miners under the Rockrend mine entrance lie dead on their blood pools and cannot be selected or attacked,
-- as the contributor's playtest report asks. Same corpse setup as the Ironbough Miners (rev_20261108_94).
UPDATE `creature` SET `unit_flags` = 33555202 WHERE `guid` IN (9960272, 9960273, 9960274) AND `id` = 164028;
DELETE FROM `creature_addon` WHERE `guid` IN (9960272, 9960273, 9960274);
INSERT INTO `creature_addon`
(`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9960272, 0, 0, 0, 1, 0, 0, '29266'),
(9960273, 0, 0, 0, 1, 0, 0, '29266'),
(9960274, 0, 0, 0, 1, 0, 0, '29266');
