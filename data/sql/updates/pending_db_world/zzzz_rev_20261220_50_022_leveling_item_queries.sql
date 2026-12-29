-- Include each objective in client queries. Preserve the existing 6991 entry on 2760.
-- Ordinary Stag Meat is saleable loot, so its ordinary drops stay independent of quests.
DELETE FROM `creature_questitem` WHERE (`CreatureEntry`, `Idx`, `ItemId`) IN ((2592, 0, 487292), (2762, 0, 487293), (2760, 1, 487294), (2761, 0, 487295));
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`) VALUES
(2592, 0, 487292),
(2762, 0, 487293),
(2760, 1, 487294),
(2761, 0, 487295);

DELETE FROM `gameobject_questitem` WHERE (`GameObjectEntry`, `Idx`, `ItemId`) IN ((10003, 0, 900551), (254687, 0, 354662), (254688, 0, 354664), (255033, 0, 355076), (255035, 0, 355086), (255036, 0, 355087), (255037, 0, 355084), (255038, 0, 355088), (255044, 0, 355100), (255051, 0, 900560), (255058, 0, 900563));
INSERT INTO `gameobject_questitem` (`GameObjectEntry`, `Idx`, `ItemId`) VALUES
(10003, 0, 900551),
(254687, 0, 354662),
(254688, 0, 354664),
(255033, 0, 355076),
(255035, 0, 355086),
(255036, 0, 355087),
(255037, 0, 355084),
(255038, 0, 355088),
(255044, 0, 355100),
(255051, 0, 900560),
(255058, 0, 900563);
