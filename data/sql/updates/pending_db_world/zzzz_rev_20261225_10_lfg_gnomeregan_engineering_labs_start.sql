-- Gnomeregan - Engineering Labs (Crowd Pummeler 9-60, Normal only): a Dungeon Finder group starts in the labs instead
-- of at the front door (#16629). The point is the reporter's, approved by the maintainer on 2026-12-25.
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` = 1037;
INSERT INTO `lfg_dungeon_template`
    (`dungeonId`, `name`, `position_x`, `position_y`, `position_z`, `orientation`, `VerifiedBuild`) VALUES
(1037, 'Gnomeregan - Engineering Labs', -664.274, 385.02136, -273.06302, 2.28182, 0);
