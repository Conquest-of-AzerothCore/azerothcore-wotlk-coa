-- #15845 Summoning Obelisk (1200011): the ritual 194110 completes into Summoning Obelisk Completion (1200013), which
-- places the reusable obelisk 194113, instead of casting Ritual of Summoning Effect (7720) once. 194113 takes type,
-- display, name, size and level range from the live client's gameobject cache (hertigservices ascension-data
-- cachedata, conquest-of-azeroth mode, captured 2026-09-04), which agrees with the exiles-db-export of 2026-09-13.
UPDATE `gameobject_template` SET `Data1` = 1200013 WHERE `entry` = 194110 AND `type` = 18;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`,
`Data0`, `Data1`) VALUES
(194113, 23, 1058194, 'Eldritch Obelisk', 0.15, 15, 255)
ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`),
`size` = VALUES(`size`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`);
