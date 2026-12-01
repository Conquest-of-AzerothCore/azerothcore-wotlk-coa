-- Deaths in Theren-Dion Sanctuary (area 10213) return to Dolanaar instead of the Aldrassil (Shadowglen) spirit healer,
-- which was the closest Teldrassil graveyard in a straight line but a long run back up
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 10213;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(91, 10213, 0, 'Theren-Dion Sanctuary, Dolanaar GY');
