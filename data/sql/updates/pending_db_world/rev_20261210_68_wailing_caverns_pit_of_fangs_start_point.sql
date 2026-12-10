-- Wailing Caverns - Pit of Fangs (1003, Mythic 3318), the wing that ends with Lord Cobrahn, had no start point, so the
-- Dungeon Finder put the group at the instance entrance. It starts at the foot of the ramp below Lady Anacondra.
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1003, 3318);
INSERT INTO `lfg_dungeon_template` (`dungeonId`, `name`, `position_x`, `position_y`, `position_z`, `orientation`, `VerifiedBuild`) VALUES
(1003, 'Wailing Caverns - Pit of Fangs', -76.18945, 336.1259, -106.16225, 1.3814921, 0),
(3318, 'Wailing Caverns - Pit of the Fangs', -76.18945, 336.1259, -106.16225, 1.3814921, 0);
