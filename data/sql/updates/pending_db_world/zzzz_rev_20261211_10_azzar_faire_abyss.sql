UPDATE `creature_template` SET `ScriptName` = 'npc_azzar_mizzle' WHERE `entry` = 371920;

DELETE FROM `command` WHERE `name` LIKE 'azzar abyss%';
INSERT INTO `command` (`name`, `security`, `help`) VALUES
('azzar abyss', 3, 'Syntax: .azzar abyss session|round|spawn. A.B.Y.S.S. debug commands.'),
('azzar abyss session', 3, 'Syntax: .azzar abyss session start|stop|info.'),
('azzar abyss session start', 3, 'Syntax: .azzar abyss session start. Start A.B.Y.S.S. for you and your group without Mizzle.'),
('azzar abyss session stop', 3, 'Syntax: .azzar abyss session stop. End the match in this instance without rewards and send everyone back.'),
('azzar abyss session info', 3, 'Syntax: .azzar abyss session info. Show the state, cycle, phase, time left, tiles and members with lives and falls.'),
('azzar abyss round', 3, 'Syntax: .azzar abyss round skip|time|next|lives|field.'),
('azzar abyss round skip', 3, 'Syntax: .azzar abyss round skip. On the temple: start the countdown now.'),
('azzar abyss round time', 3, 'Syntax: .azzar abyss round time #seconds. While playing: set the time left.'),
('azzar abyss round next', 3, 'Syntax: .azzar abyss round next. While playing: start the next serpent cycle now.'),
('azzar abyss round lives', 3, 'Syntax: .azzar abyss round lives #lives [$name]. Set the lives of a match member (default: yourself).'),
('azzar abyss round field', 3, 'Syntax: .azzar abyss round field #style #pattern. The tile style and hole pattern (1-4, 0 = random) of the next matches.'),
('azzar abyss spawn', 3, 'Syntax: .azzar abyss spawn meteor|starfall|orbs|pursuit|portals|fx. While playing: run that serpent phase now.'),
('azzar abyss spawn meteor', 3, 'Syntax: .azzar abyss spawn meteor. Start a Meteor Cross now.'),
('azzar abyss spawn starfall', 3, 'Syntax: .azzar abyss spawn starfall. Start a Starfall volley now.'),
('azzar abyss spawn orbs', 3, 'Syntax: .azzar abyss spawn orbs. Start the celestial orbs now.'),
('azzar abyss spawn pursuit', 3, 'Syntax: .azzar abyss spawn pursuit. Start the pursuit now.'),
('azzar abyss spawn portals', 3, 'Syntax: .azzar abyss spawn portals. Open the exit portals of the running pursuit now.'),
('azzar abyss spawn fx', 3, 'Syntax: .azzar abyss spawn fx #spellId. Show a spell on a marker 8 yards in front of you for 12 seconds.');
