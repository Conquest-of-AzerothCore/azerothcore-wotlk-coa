-- Fix Worldforged pickups and misplaced/duplicate spawns (Batch 5)
-- Issues: #15789, #13542, #14611, #14623, #12824, #14257, #15553, #15554, #15713,
--         #14625, #14616, #15743, #15937, #15938, #15009, #15975, #15872, #15154, #14363

-- #15789: Restore Memento Ring (entry 254495, drops Faded Promise Ring 354447) at its Deadwind Pass sighting; keep 6940453 as Forgotten Flower (254026).
DELETE FROM `gameobject` WHERE `guid` = 6900232;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `Comment`) VALUES
(6900232, 254495, 0, 0, 0, 1, 1, -11082.000, -2169.570, 29.108, 6.05000, 0, 0, 0.116327, -0.993211, 0, 0, 1, 'worldforged_pickup', 'AscensionWorldforged Memento Ring | catalog | atlas-objects | DeadwindPass | Z observed');

-- #13542: Hide buried Shadowglen duplicate 6941971 (90626); keep editor-placed 6941970 (1344099).
UPDATE `gameobject` SET `spawnMask` = 0 WHERE `guid` = 6941971 AND `id` = 90626 AND `map` = 1;

-- #14611: Hide buried Hinterlands duplicate 6940953 (95795); keep grounded 6940621.
UPDATE `gameobject` SET `spawnMask` = 0 WHERE `guid` = 6940953 AND `id` = 95795 AND `map` = 0;

-- #14623: Hide open-road duplicate 6940644 (1345075) and ground alcove spawn 6941052 in Jintha'Alor.
UPDATE `gameobject` SET `spawnMask` = 0 WHERE `guid` = 6940644 AND `id` = 1345075 AND `map` = 0;
UPDATE `gameobject` SET `position_z` = 174.840 WHERE `guid` = 6941052 AND `id` = 1345075 AND `map` = 0;

-- #12824: Raise Grunir's Mug (1345064) in Bluegill Marsh, Wetlands to terrain height.
UPDATE `gameobject` SET `position_z` = 10.039 WHERE `guid` = 6975033 AND `id` = 1345064 AND `map` = 0;

-- #14257: Restore grounded cave sighting 6901260 on Heavy Tempered Blade (95854) in Arathi Highlands.
UPDATE `gameobject` SET `position_x` = -1160.160, `position_y` = -1986.623, `position_z` = 29.568 WHERE `guid` = 6940615 AND `id` = 95854 AND `map` = 0;

-- #15553: Lower Ritual Tome (95909) in The Hinterlands to terrain height.
UPDATE `gameobject` SET `position_z` = 215.841 WHERE `guid` = 6941266 AND `id` = 95909 AND `map` = 0;

-- #15554, #15713: Lower Vilebranch Ritual Dagger (1345162) in The Hinterlands to terrain height.
UPDATE `gameobject` SET `position_z` = 229.171 WHERE `guid` = 6941303 AND `id` = 1345162 AND `map` = 0;

-- #14625: Lower Vilebranch Warthrower (95906) in The Hinterlands to terrain height.
UPDATE `gameobject` SET `position_z` = 195.345 WHERE `guid` = 6941304 AND `id` = 95906 AND `map` = 0;

-- #14616: Lower Vilebranch Beastlance (95791) in The Hinterlands to terrain height.
UPDATE `gameobject` SET `position_z` = 117.673 WHERE `guid` = 6941302 AND `id` = 95791 AND `map` = 0;

-- #15743: Lower Throwing Rock (95677) in Dun Morogh to terrain height.
UPDATE `gameobject` SET `position_z` = 400.492 WHERE `guid` = 6941238 AND `id` = 95677 AND `map` = 0;

-- #15937: Restore grounded sighting 6900652 on Tattered Sack (518060) in Badlands.
UPDATE `gameobject` SET `position_x` = -7298.100, `position_y` = -3193.770, `position_z` = 296.390 WHERE `guid` = 6940406 AND `id` = 518060 AND `map` = 0;

-- #15938: Restore grounded sighting 6900643 on Real Big Bone (518030) in Badlands.
UPDATE `gameobject` SET `position_x` = -6954.932, `position_y` = -4059.449, `position_z` = 265.195 WHERE `guid` = 6940941 AND `id` = 518030 AND `map` = 0;

-- #15009: Raise Winkey's Misplaced Wrench (515823) in Tanaris to terrain height.
UPDATE `gameobject` SET `position_z` = 2.466 WHERE `guid` = 6942432 AND `id` = 515823 AND `map` = 1;

-- #15975: Move Climbing Pick (356443) in Winterspring from cliff edge to reporter's grounded ruins spot.
UPDATE `gameobject` SET `position_x` = 6175.950, `position_y` = -4091.930, `position_z` = 758.744 WHERE `guid` = 6941419 AND `id` = 356443 AND `map` = 1;

-- #15872: Move Discarded Belongings (518172) in Silithus to grounded sighting 6900674.
UPDATE `gameobject` SET `position_x` = -6244.424, `position_y` = 67.717, `position_z` = 17.261 WHERE `guid` = 6941638 AND `id` = 518172 AND `map` = 1;

-- #15154: Lower Carapace Carver (515775) in Tanaris to terrain height.
UPDATE `gameobject` SET `position_z` = 40.417 WHERE `guid` = 6941525 AND `id` = 515775 AND `map` = 1;

-- #14363: Move Stolen Caravan Crate (515902) in Tanaris to grounded sighting 6900558.
UPDATE `gameobject` SET `position_x` = -7719.572, `position_y` = -4635.582, `position_z` = 10.535 WHERE `guid` = 6941660 AND `id` = 515902 AND `map` = 1;
