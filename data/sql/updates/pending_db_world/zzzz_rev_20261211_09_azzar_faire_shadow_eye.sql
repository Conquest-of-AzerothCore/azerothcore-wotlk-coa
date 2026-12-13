UPDATE `creature_template` SET `ScriptName` = 'npc_azzar_snagg' WHERE `entry` = 371922;

DELETE FROM `creature_queststarter` WHERE `id` = 371922 AND `quest` IN (1650228, 1650267);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(371922, 1650228),
(371922, 1650267);

DELETE FROM `command` WHERE `name` LIKE 'azzar shadoweye%';
INSERT INTO `command` (`name`, `security`, `help`) VALUES
('azzar shadoweye', 3, 'Syntax: .azzar shadoweye session|round|spawn. Shadow Eye debug commands.'),
('azzar shadoweye session', 3, 'Syntax: .azzar shadoweye session start|stop|info.'),
('azzar shadoweye session start', 3, 'Syntax: .azzar shadoweye session start. Start Shadow Eye for you and your group without Snagg.'),
('azzar shadoweye session stop', 3, 'Syntax: .azzar shadoweye session stop. Close the Shadow Eye session in this arena and send everyone back.'),
('azzar shadoweye session info', 3, 'Syntax: .azzar shadoweye session info. Show the state, round, time, crystals, revives, dwarfs and members.'),
('azzar shadoweye round', 3, 'Syntax: .azzar shadoweye round set|countdown|time|end.'),
('azzar shadoweye round set', 3, 'Syntax: .azzar shadoweye round set #round. In the lobby: this lobby leads into round #round (1-7).'),
('azzar shadoweye round countdown', 3, 'Syntax: .azzar shadoweye round countdown skip.'),
('azzar shadoweye round countdown skip', 3, 'Syntax: .azzar shadoweye round countdown skip. In the lobby: start the countdown now. During the countdown: start the round now.'),
('azzar shadoweye round time', 3, 'Syntax: .azzar shadoweye round time #seconds. While playing: set the time left.'),
('azzar shadoweye round end', 3, 'Syntax: .azzar shadoweye round end win|lose.'),
('azzar shadoweye round end win', 3, 'Syntax: .azzar shadoweye round end win. End the round now as survived.'),
('azzar shadoweye round end lose', 3, 'Syntax: .azzar shadoweye round end lose. End the round now as lost.'),
('azzar shadoweye spawn', 3, 'Syntax: .azzar shadoweye spawn crystal|mark|tentacle|wave. While playing: send that now.'),
('azzar shadoweye spawn crystal', 3, 'Syntax: .azzar shadoweye spawn crystal [big]. Drop one Light Crystal (worth 5 with big) on a random spot of the track.'),
('azzar shadoweye spawn mark', 3, 'Syntax: .azzar shadoweye spawn mark. Put the Void Meteor mark up now; the chasers and the cones follow.'),
('azzar shadoweye spawn tentacle', 3, 'Syntax: .azzar shadoweye spawn tentacle. Raise tentacles ahead of a random runner.'),
('azzar shadoweye spawn wave', 3, 'Syntax: .azzar shadoweye spawn wave. Send one Void Wave from the pit.');
