-- Owner-approved world SQL batch 5: #9475 (Refs #15352), #11368, #11377, #11408

-- #9475 (Refs #15352): align Maraudine Scout and Dustwallow Firemane HealthModifier with Normal rank = 0 (1.192x, matching 4655)
UPDATE `creature_template` SET `HealthModifier` = 1.192 WHERE `entry` IN (4654, 4328, 4329, 4331, 4334) AND `rank` = 0;

-- #11377: add Tailoring dyes (Green 2605, Blue 6260, Orange 6261) to Book of Artisans (57500) and Beginner's Book of Artisans (57524)
DELETE FROM `npc_vendor` WHERE `entry` IN (57500, 57524) AND `item` IN (2605, 6260, 6261) AND `ExtendedCost` = 0;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(57500, 30, 2605, 0, 0, 0),
(57500, 31, 6260, 0, 0, 0),
(57500, 32, 6261, 0, 0, 0),
(57524, 30, 2605, 0, 0, 0),
(57524, 31, 6260, 0, 0, 0),
(57524, 32, 6261, 0, 0, 0);

-- #11408: remove the 45 level 35+ Swamp Stump (244625) spawns overlapping Redridge Trees in Redridge
DELETE FROM `gameobject` WHERE `guid` BETWEEN 8000450 AND 8000494 AND `id` = 244625;

-- #11368: open the Night Elf Hunter pet chain (6063..6722) to Draenei hunters and hide the Azuremyst Isle chain (9757)
UPDATE `quest_template` SET `AllowableRaces` = (`AllowableRaces` | 1024) WHERE `ID` IN (6063, 6071, 6072, 6073, 6101, 6102, 6103, 6721, 6722) AND `AllowableRaces` > 0;
DELETE FROM `creature_queststarter` WHERE `quest` = 9757;
