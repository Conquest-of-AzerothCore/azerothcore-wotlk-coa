-- Challenger Ildrailya 10157256 <Leveling Challenges and Trials>, mounted on Ildrailya's Warsaber in Shadowglen (#11509).
--   name, title, rank, type flags, health  SOURCED-CACHE (creaturecache 10157256); her mount Ildrailya's Warsaber
--     200198 is display 48640 (creaturecache). Level 60 elite from the reporter's Ascension screenshot.
--   role  CoA's client sends gossip with 10157256 to its Challenges window (Interface\FrameXML\UIParent.lua,
--     C_Gossip:MakeGroup with Stony Tark 10157257 and Vilria 10157358), so she copies Vilria's npcflag.
--   place  the client's map marker challenger-shadowglen (10313.30, 819.55) (Ascension_POI GameObjectPOIs.lua),
--     beside the camp props of rev_20261125_11 (banner guid 9007710), on the map ground; she faces Conservator
--     Ilthalaine (guid 46205) as in the screenshot (INFERRED).
--   look  her CoA display 213967 is not in the server DBC: stand-in Teldrassil Sentinel 4849 (INFERRED).
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `IconName`, `minlevel`, `maxlevel`, `faction`, `npcflag`,
`rank`, `unit_class`, `unit_flags`, `type`, `type_flags`, `HealthModifier`)
VALUES
(10157256, 'Challenger Ildrailya', 'Leveling Challenges and Trials', 'Speak', 60, 60, 35, 3, 1, 1, 0, 7, 134217728, 1.6406)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `subname` = VALUES(`subname`), `IconName` = VALUES(`IconName`),
`minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`),
`npcflag` = VALUES(`npcflag`), `rank` = VALUES(`rank`), `unit_class` = VALUES(`unit_class`),
`unit_flags` = VALUES(`unit_flags`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`),
`HealthModifier` = VALUES(`HealthModifier`);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 10157256;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(10157256, 0, 4849, 1, 1);
DELETE FROM `creature_template_addon` WHERE `entry` = 10157256;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(10157256, 0, 48640, 0, 0, 0, 0, '');
DELETE FROM `creature` WHERE `guid` = 9013516 AND `id` = 10157256;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(9013516, 10157256, 1, 0, 0, 1, 1, 0, 10313.3, 819.55, 1326.47, 1.5, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Shadowglen: Challenger Ildrailya on her map marker by the camp banner, facing Ilthalaine');
