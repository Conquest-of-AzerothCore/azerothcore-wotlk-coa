-- Sacred Vulture (161789): perched, wings folded (stand state sit), on the Eyrie perches CoA footage shows.
DELETE FROM `creature_template_addon` WHERE `entry` = 161789;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`)
VALUES
(161789, 0, 0, 1, 0, 0, 0, NULL);

DELETE FROM `creature` WHERE `guid` IN (9007070, 9007071, 9007072, 9007073, 9007074);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`)
VALUES
(9007070, 161789, 1, 0, 0, 1, 1, 0, 10715.5, 564, 1395.82, 2.2485, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Vulture Cult: Sacred Vulture; outer Eyrie gate, on the inner beam end of the south-west satyr totem above its lantern'),
(9007071, 161789, 1, 0, 0, 1, 1, 0, 10835, 550.75, 1403.42, 5.99, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Vulture Cult: Sacred Vulture; Eyrie moonwell, on the crossbar of the west T-post'),
(9007072, 161789, 1, 0, 0, 1, 1, 0, 10744.5, 438.75, 1412.32, 0.8466, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Vulture Cult: Sacred Vulture; Eyrie graveyard, on the rim of the broken urn column by the arch ruin'),
(9007073, 161789, 1, 0, 0, 1, 1, 0, 10692.6, 527.3, 1438.88, 1.9681, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Vulture Cult: Sacred Vulture; west guard tower, on the north rail of Eldya''s platform'),
(9007074, 161789, 1, 0, 0, 1, 1, 0, 10686.1, 527.5, 1438.89, 0.3973, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Vulture Cult: Sacred Vulture; west guard tower, on the south rail of Eldya''s platform');
