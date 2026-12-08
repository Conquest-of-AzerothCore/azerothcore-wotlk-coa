-- A boss can hold one coa_dungeon_boss_control row per set of dungeon modes (the modes of its rows do not overlap).
ALTER TABLE `coa_dungeon_boss_control` DROP PRIMARY KEY, ADD PRIMARY KEY (`entry`, `modes`);

-- Archmage Arugal (4275), Normal: his curses never charm a player who fights him alone (#15275), so the solo
-- Ironman - Dungeon Delver challenge can kill him. With two or more players engaged they take anyone, tanks and
-- healers included. Manastorm keeps rules 4 on modes 8; Heroic and Mythic have no row, so his curses take any player.
DELETE FROM `coa_dungeon_boss_control` WHERE `entry` = 4275 AND `modes` = 1;
INSERT INTO `coa_dungeon_boss_control` (`entry`, `rules`, `modes`, `comment`) VALUES
(4275, 2, 1, 'Archmage Arugal, Normal: his curses never charm a lone player');
