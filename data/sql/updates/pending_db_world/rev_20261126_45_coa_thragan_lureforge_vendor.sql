-- Thragan Lureforge (41698) <Fishing Supplies> on the Loch Modan docks sells the stock Loch Modan fishing list of Khara
-- Deepwater (1684); no source records his own list
UPDATE `creature_template` SET `npcflag` = 128 WHERE `entry` = 41698;
DELETE FROM `npc_vendor` WHERE `entry` = 41698;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(41698, 0, 787, 0, 0, 0, 0),
(41698, 0, 4592, 0, 0, 0, 0),
(41698, 0, 4593, 0, 0, 0, 0),
(41698, 0, 4594, 0, 0, 0, 0),
(41698, 0, 6256, 0, 0, 0, 0),
(41698, 0, 6325, 0, 0, 0, 0),
(41698, 0, 6328, 0, 0, 0, 0),
(41698, 0, 6329, 0, 0, 0, 0),
(41698, 0, 6365, 1, 9000, 0, 0),
(41698, 0, 6529, 0, 0, 0, 0),
(41698, 0, 6530, 0, 0, 0, 0),
(41698, 0, 6532, 0, 0, 0, 0),
(41698, 0, 6533, 2, 43200, 0, 0),
(41698, 0, 8957, 0, 0, 0, 0),
(41698, 0, 21552, 0, 0, 0, 0);
