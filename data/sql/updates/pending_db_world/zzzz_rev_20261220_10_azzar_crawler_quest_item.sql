-- Crab Skewers (1650262, 1650218): the Azzar Crawler 372016 drops the quest-required item 558515, but its creature
-- query listed no quest item, so the client never marked the crabs as quest targets
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 372016 AND `Idx` = 0;
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`, `VerifiedBuild`) VALUES
(372016, 0, 558515, 0);
