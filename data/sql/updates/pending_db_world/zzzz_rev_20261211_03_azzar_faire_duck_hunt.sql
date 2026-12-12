UPDATE `instance_template` SET `script` = 'instance_azzar_faire_minigames' WHERE `map` = 960;

UPDATE `creature_template` SET `ScriptName` = 'npc_azzar_takk_faire' WHERE `entry` = 371936;
UPDATE `creature_template` SET `ScriptName` = 'npc_azzar_takk_arena', `npcflag` = 1 WHERE `entry` = 99532;

DELETE FROM `creature_queststarter` WHERE `id` = 371936 AND `quest` IN (1650230, 1650269);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(371936, 1650230),
(371936, 1650269);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (255638, 256462, 255639, 256463, 255641);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(255638, 'spell_azzar_duck_hunt_shot'),
(256462, 'spell_azzar_duck_hunt_shot'),
(255639, 'spell_azzar_duck_hunt_shot_hit'),
(256463, 'spell_azzar_duck_hunt_shot_hit');

DELETE FROM `command` WHERE `name` LIKE 'azzar duckhunt%';
INSERT INTO `command` (`name`, `security`, `help`) VALUES
('azzar duckhunt', 3, 'Syntax: .azzar duckhunt session|round|spawn. Duck Hunt debug commands.'),
('azzar duckhunt session', 3, 'Syntax: .azzar duckhunt session start|stop|info.'),
('azzar duckhunt session start', 3, 'Syntax: .azzar duckhunt session start. Start Duck Hunt for you and your group without Takk.'),
('azzar duckhunt session stop', 3, 'Syntax: .azzar duckhunt session stop. End the Duck Hunt session in this arena and send everyone back to the Faire.'),
('azzar duckhunt session info', 3, 'Syntax: .azzar duckhunt session info. Show the phase, round, score, time, targets, cannons and members.'),
('azzar duckhunt round', 3, 'Syntax: .azzar duckhunt round set|countdown|time|end.'),
('azzar duckhunt round set', 3, 'Syntax: .azzar duckhunt round set #round. In the lobby: the next countdown starts #round.'),
('azzar duckhunt round countdown', 3, 'Syntax: .azzar duckhunt round countdown skip.'),
('azzar duckhunt round countdown skip', 3, 'Syntax: .azzar duckhunt round countdown skip. Start the round now (from the lobby or the countdown).'),
('azzar duckhunt round time', 3, 'Syntax: .azzar duckhunt round time #seconds. While playing: set the time left.'),
('azzar duckhunt round end', 3, 'Syntax: .azzar duckhunt round end win|lose.'),
('azzar duckhunt round end win', 3, 'Syntax: .azzar duckhunt round end win. End the round now as a victory.'),
('azzar duckhunt round end lose', 3, 'Syntax: .azzar duckhunt round end lose. End the round now as a defeat.'),
('azzar duckhunt spawn', 3, 'Syntax: .azzar duckhunt spawn golden|frogs|bear|bomb. While playing: send that target now.'),
('azzar duckhunt spawn golden', 3, 'Syntax: .azzar duckhunt spawn golden. Send a golden duck.'),
('azzar duckhunt spawn frogs', 3, 'Syntax: .azzar duckhunt spawn frogs. Send a frog group at the cannons.'),
('azzar duckhunt spawn bear', 3, 'Syntax: .azzar duckhunt spawn bear. Send bears at the cannons, in any round.'),
('azzar duckhunt spawn bomb', 3, 'Syntax: .azzar duckhunt spawn bomb. Send a bomb into the swarm.');
