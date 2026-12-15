-- #15845 Summoning Obelisk (1200011): the ritual 194110 completes into Summoning Obelisk Completion (1200013), which
-- places the reusable obelisk 194113, instead of casting Ritual of Summoning Effect (7720) once. 194113 takes type,
-- display and name from the live gameobject export (exiles-db-export gameobject.csv, 2026-09-13); the export has no
-- data or size columns, so the level range 1-300 follows the stock summoning stone 194097 and the size stays 1.
UPDATE `gameobject_template` SET `Data1` = 1200013 WHERE `entry` = 194110 AND `type` = 18;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`,
`Data0`, `Data1`) VALUES
(194113, 23, 1058194, 'Eldritch Obelisk', 1, 1, 300)
ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`),
`size` = VALUES(`size`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`);
