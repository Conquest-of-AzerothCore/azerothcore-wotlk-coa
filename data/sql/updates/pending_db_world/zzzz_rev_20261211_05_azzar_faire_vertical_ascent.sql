UPDATE `creature_template` SET `ScriptName` = 'npc_azzar_belle_faire' WHERE `entry` = 371937;
UPDATE `creature_template` SET `ScriptName` = 'npc_azzar_belle_lobby' WHERE `entry` = 99640;

DELETE FROM `creature_queststarter` WHERE `id` = 371937 AND `quest` IN (1650231, 1650270);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(371937, 1650231),
(371937, 1650270);

DELETE FROM `command` WHERE `name` LIKE 'azzar verticalascent%';
INSERT INTO `command` (`name`, `security`, `help`) VALUES
('azzar verticalascent', 3, 'Syntax: .azzar verticalascent session|round|test|spawn. Vertical Ascent debug commands.'),
('azzar verticalascent session', 3, 'Syntax: .azzar verticalascent session start|stop|info.'),
('azzar verticalascent session start', 3, 'Syntax: .azzar verticalascent session start. Start Vertical Ascent for you and your group without Belle.'),
('azzar verticalascent session stop', 3, 'Syntax: .azzar verticalascent session stop. End the Vertical Ascent session in this lobby and send everyone back to the Faire.'),
('azzar verticalascent session info', 3, 'Syntax: .azzar verticalascent session info. Show the phase, round, course, time left and members.'),
('azzar verticalascent round', 3, 'Syntax: .azzar verticalascent round pick|start|time|end.'),
('azzar verticalascent round pick', 3, 'Syntax: .azzar verticalascent round pick $course. The next selection lands on that course (kultiran, mechagnome, titan, volcanic, emerald, naga, darkiron, zandalari, legion).'),
('azzar verticalascent round start', 3, 'Syntax: .azzar verticalascent round start. In the lobby: start the course selection without waiting for every player to be ready.'),
('azzar verticalascent round time', 3, 'Syntax: .azzar verticalascent round time #seconds. While running: set the time left.'),
('azzar verticalascent round end', 3, 'Syntax: .azzar verticalascent round end. End the running round now, as if the time ran out.'),
('azzar verticalascent test', 3, 'Syntax: .azzar verticalascent test. Toggle your test mode: checkpoints and the goal count without the suit and falls are ignored.'),
('azzar verticalascent spawn', 3, 'Syntax: .azzar verticalascent spawn themes.'),
('azzar verticalascent spawn themes', 3, 'Syntax: .azzar verticalascent spawn themes. In the lobby: show or clear the themes of all 9 course portals.');
