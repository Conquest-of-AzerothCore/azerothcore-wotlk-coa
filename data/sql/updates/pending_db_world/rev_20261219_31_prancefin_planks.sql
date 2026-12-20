-- Un'Goro, Kalimdor 35/46. The tree and seven rotated ADT planks stay untouched.
-- The flat paired variant uses the same finished wood. Two overlapping halves
-- follow each slope below the original surface, including both ends.
START TRANSACTION;

INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `VerifiedBuild`) VALUES
(1845320, 5, 1009827, 'Timber Footing', 0.508, 12340),
(1845321, 5, 1009827, 'Timber Footing', 0.355203, 12340),
(1845322, 5, 1009827, 'Timber Footing', 0.329902, 12340) ON DUPLICATE KEY UPDATE `displayId` = `displayId`;

DELETE FROM `gameobject`
WHERE `guid` BETWEEN 12845100 AND 12845113 AND `id` IN (1845320, 1845321, 1845322)
  AND `map` = 1 AND `Comment` LIKE 'Prancefin - landing support for ADT %';
INSERT INTO `gameobject`
    (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
     `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`)
VALUES
(12845100, 1845320, 1, 490, 1942, 1, 1, -7467.56418, -1798.3482, -252.8942, 5.97027391, 0, 0, 0.155818182, -0.987785753, 120, 255, 1, 'Prancefin - landing support for ADT 797053'),
(12845101, 1845320, 1, 490, 1942, 1, 1, -7465.78067, -1792.9007, -252.86293, 5.97027391, 0, 0, 0.155818182, -0.987785753, 120, 255, 1, 'Prancefin - landing support for ADT 797053'),
(12845102, 1845321, 1, 490, 1942, 1, 1, -7469.98279, -1784.48307, -241.37898, 0.7954104, 0, 0, 0.387303668, 0.921952205, 120, 255, 1, 'Prancefin - landing support for ADT 797061'),
(12845103, 1845321, 1, 490, 1942, 1, 1, -7472.83526, -1781.66758, -241.37553, 0.7954104, 0, 0, 0.387303668, 0.921952205, 120, 255, 1, 'Prancefin - landing support for ADT 797061'),
(12845104, 1845321, 1, 490, 1942, 1, 1, -7485.52311, -1779.98047, -233.30426, 1.56347144, 0, 0, 0.704512306, 0.709691772, 120, 255, 1, 'Prancefin - landing support for ADT 797064'),
(12845105, 1845321, 1, 490, 1942, 1, 1, -7489.53082, -1779.93713, -233.36839, 1.56347144, 0, 0, 0.704512306, 0.709691772, 120, 255, 1, 'Prancefin - landing support for ADT 797064'),
(12845106, 1845321, 1, 490, 1942, 1, 1, -7494.4918, -1782.52672, -217.12626, 2.2429461, 0, 0, 0.900741247, 0.434356081, 120, 255, 1, 'Prancefin - landing support for ADT 797068'),
(12845107, 1845321, 1, 490, 1942, 1, 1, -7497.63665, -1785.01139, -217.1904, 2.2429461, 0, 0, 0.900741247, 0.434356081, 120, 255, 1, 'Prancefin - landing support for ADT 797068'),
(12845108, 1845321, 1, 490, 1942, 1, 1, -7499.80289, -1790.48048, -204.85839, 2.83552742, 0, 0, 0.988313343, 0.152436004, 120, 255, 1, 'Prancefin - landing support for ADT 797071'),
(12845109, 1845321, 1, 490, 1942, 1, 1, -7501.02385, -1794.29792, -204.92253, 2.83552742, 0, 0, 0.988313343, 0.152436004, 120, 255, 1, 'Prancefin - landing support for ADT 797071'),
(12845110, 1845322, 1, 490, 1942, 1, 1, -7497.19763, -1807.89668, -189.80456, 4.12934383, 0, 0, 0.880502285, -0.474041904, 120, 255, 1, 'Prancefin - landing support for ADT 797074'),
(12845111, 1845322, 1, 490, 1942, 1, 1, -7494.09733, -1809.95698, -189.86461, 4.12934383, 0, 0, 0.880502285, -0.474041904, 120, 255, 1, 'Prancefin - landing support for ADT 797074'),
(12845112, 1845321, 1, 490, 1942, 1, 1, -7496.38152, -1806.58235, -189.80758, 4.12934383, 0, 0, 0.880502285, -0.474041904, 120, 255, 1, 'Prancefin - landing support for ADT 797073'),
(12845113, 1845321, 1, 490, 1942, 1, 1, -7493.04345, -1808.80066, -189.8717, 4.12934383, 0, 0, 0.880502285, -0.474041904, 120, 255, 1, 'Prancefin - landing support for ADT 797073');
COMMIT;
