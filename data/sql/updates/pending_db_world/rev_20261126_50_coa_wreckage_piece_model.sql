-- Wreckage Piece (95531, a Worldforged pickup at the crash site south of the loch) showed a Shadowmoon chimera nest
-- (1017804). The realm pickup is an invisible cube (980926, realm cache and Exiles export) and the prop beside it is
-- unknown, so the pickup now shows the stock ruined steam tank gear (7000), chosen by the user as plane wreckage
UPDATE `gameobject_template` SET `displayId` = 7000 WHERE `entry` = 95531;
