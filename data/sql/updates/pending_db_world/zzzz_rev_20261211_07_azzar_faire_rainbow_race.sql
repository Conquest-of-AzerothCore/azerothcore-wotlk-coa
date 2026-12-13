UPDATE `creature_template` SET `ScriptName` = 'npc_azzar_brumm' WHERE `entry` = 371923;

DELETE FROM `creature_queststarter` WHERE `id` = 371923 AND `quest` IN (1650229, 1650268);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(371923, 1650229),
(371923, 1650268);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (255695, 255698, 255699, 255700, 255705, 255711, 255713, 255715, 255716,
    255718, 255702, 257217);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(255695, 'spell_azzar_rainbow_race_bar'),
(255698, 'spell_azzar_rainbow_race_bar'),
(255699, 'spell_azzar_rainbow_race_bar'),
(255700, 'spell_azzar_rainbow_race_bar'),
(255705, 'spell_azzar_rainbow_race_bar'),
(255711, 'spell_azzar_rainbow_race_bar'),
(255713, 'spell_azzar_rainbow_race_bar'),
(255715, 'spell_azzar_rainbow_race_bar'),
(255716, 'spell_azzar_rainbow_race_bar'),
(255718, 'spell_azzar_rainbow_race_bar'),
(255702, 'spell_azzar_rainbow_race_bar'),
(257217, 'spell_azzar_rainbow_race_bar');

DELETE FROM `command` WHERE `name` LIKE 'azzar rainbowrace%';
INSERT INTO `command` (`name`, `security`, `help`) VALUES
('azzar rainbowrace', 3, 'Syntax: .azzar rainbowrace session|round|racer\nRainbow Race test commands.'),
('azzar rainbowrace session', 3, 'Syntax: .azzar rainbowrace session start|stop|info'),
('azzar rainbowrace session start', 3, 'Syntax: .azzar rainbowrace session start\nStart a Rainbow Race for you and your group without Brumm.'),
('azzar rainbowrace session stop', 3, 'Syntax: .azzar rainbowrace session stop\nClose the race in this instance and send every racer back to the Faire.'),
('azzar rainbowrace session info', 3, 'Syntax: .azzar rainbowrace session info\nShow the race state and every racer\'s lap, point, progress, place, coins, items and falls.'),
('azzar rainbowrace round', 3, 'Syntax: .azzar rainbowrace round ready|countdown|end|podium'),
('azzar rainbowrace round ready', 3, 'Syntax: .azzar rainbowrace round ready\nIn the lobby: mark every racer ready.'),
('azzar rainbowrace round countdown', 3, 'Syntax: .azzar rainbowrace round countdown skip'),
('azzar rainbowrace round countdown skip', 3, 'Syntax: .azzar rainbowrace round countdown skip\nOnce everyone is ready: seat the racers and start the race now.'),
('azzar rainbowrace round end', 3, 'Syntax: .azzar rainbowrace round end\nWhile racing: end the race with "Time\'s up!"; racers who have not finished get no place or reward.'),
('azzar rainbowrace round podium', 3, 'Syntax: .azzar rainbowrace round podium skip'),
('azzar rainbowrace round podium skip', 3, 'Syntax: .azzar rainbowrace round podium skip\nDuring the podium: drop the karts and open the exit portal now.'),
('azzar rainbowrace racer', 3, 'Syntax: .azzar rainbowrace racer item|coins|use|horn|return|finish|tp'),
('azzar rainbowrace racer item', 3, 'Syntax: .azzar rainbowrace racer item oil|acc1|acc2|acc3|bomb|static|shrink|bullet|first|target|mortar\nPut that item in your next free kart slot.'),
('azzar rainbowrace racer coins', 3, 'Syntax: .azzar rainbowrace racer coins #coins\nSet your coins (0 to 10).'),
('azzar rainbowrace racer use', 3, 'Syntax: .azzar rainbowrace racer use\nUse the item in your first slot.'),
('azzar rainbowrace racer horn', 3, 'Syntax: .azzar rainbowrace racer horn\nSound your kart\'s klaxon.'),
('azzar rainbowrace racer return', 3, 'Syntax: .azzar rainbowrace racer return\nPut yourself back on the track at your last point in a new kart.'),
('azzar rainbowrace racer finish', 3, 'Syntax: .azzar rainbowrace racer finish\nWhile racing: cross the finish line now and take the next place and its rewards.'),
('azzar rainbowrace racer tp', 3, 'Syntax: .azzar rainbowrace racer tp #point\nTeleport to track point #point (1 to 253).');
