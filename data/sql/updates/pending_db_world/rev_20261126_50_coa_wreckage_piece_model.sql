-- Wreckage Piece (95531, a Worldforged pickup south of the loch) showed a Shadowmoon chimera nest (1017804). The realm
-- pickup is an invisible cube (980926, realm cache and Exiles export) and the prop beside it is unknown, so the pickup
-- now shows the stock wrecked rowboat (223), chosen by the user
UPDATE `gameobject_template` SET `displayId` = 223 WHERE `entry` = 95531;
