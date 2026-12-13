-- The phase 1 Challenger's vendors sell Bloody Mark of War 1235070, which no spawned vendor offered while
-- Ascension.PvPVendors.ReleaseStage is 1: only the phase 2 PvP Rewards lists 9480535, 9490535, 9480664 and 9490664
-- carried it. Lieutenant Thorne 48052 and Captain Korgash 49051 sell it at the price of those lists, 1000 honor
-- (883), so both factions can buy it before phase 2, by maintainer decision on 2026-12-10.
DELETE FROM `npc_vendor` WHERE `entry` IN (48052, 49051) AND `item` = 1235070;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(48052, 63, 1235070, 0, 0, 883, NULL),
(49051, 63, 1235070, 0, 0, 883, NULL);
