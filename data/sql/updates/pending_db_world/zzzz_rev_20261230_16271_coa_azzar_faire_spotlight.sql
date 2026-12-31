-- #16271: Faire Spotlight (364765) places gameobject 2300598, which had no template, so nothing appeared.
-- Values: client cache record captured on 2026-09-04 (hertigservices/ascension-data, fd87c2e5).
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `VerifiedBuild`)
VALUES
(2300598, 5, 300468, 'Faire Spotlight', 0.7, 12340)
ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`),
    `size` = VALUES(`size`), `VerifiedBuild` = VALUES(`VerifiedBuild`);
