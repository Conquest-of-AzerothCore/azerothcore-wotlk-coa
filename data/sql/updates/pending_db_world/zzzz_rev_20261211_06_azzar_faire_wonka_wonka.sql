UPDATE `creature_template` SET `ScriptName` = 'npc_azzar_otto_wonka' WHERE `entry` = 99730;

DELETE FROM `creature_queststarter` WHERE `id` = 99730 AND `quest` IN (1650232, 1650273);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(99730, 1650232),
(99730, 1650273);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (255758, 256056, 256058, 256059);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(255758, 'spell_azzar_wonka_banana_landing'),
(256056, 'spell_azzar_wonka_air_blast'),
(256058, 'spell_azzar_wonka_hand_grenade'),
(256059, 'spell_azzar_wonka_grenade_land');

DELETE FROM `command` WHERE `name` LIKE 'azzar wonkawonka%';
INSERT INTO `command` (`name`, `security`, `help`) VALUES
('azzar wonkawonka', 3, 'Syntax: .azzar wonkawonka session|round|spawn. Wonka Wonka! debug commands.'),
('azzar wonkawonka session', 3, 'Syntax: .azzar wonkawonka session start|stop|info.'),
('azzar wonkawonka session start', 3, 'Syntax: .azzar wonkawonka session start. Start Wonka Wonka! for you and your group without Otto Wonka.'),
('azzar wonkawonka session stop', 3, 'Syntax: .azzar wonkawonka session stop. End the Wonka Wonka! session in this tent and send everyone back to the Faire.'),
('azzar wonkawonka session info', 3, 'Syntax: .azzar wonkawonka session info. Show the phase, round, time, wonkas, hazards and members.'),
('azzar wonkawonka round', 3, 'Syntax: .azzar wonkawonka round countdown|time|end.'),
('azzar wonkawonka round countdown', 3, 'Syntax: .azzar wonkawonka round countdown skip.'),
('azzar wonkawonka round countdown skip', 3, 'Syntax: .azzar wonkawonka round countdown skip. Start the round now (from the ready check or the countdown).'),
('azzar wonkawonka round time', 3, 'Syntax: .azzar wonkawonka round time #seconds. While playing: set the time left.'),
('azzar wonkawonka round end', 3, 'Syntax: .azzar wonkawonka round end. While playing: end the round now and pay the round rewards.'),
('azzar wonkawonka spawn', 3, 'Syntax: .azzar wonkawonka spawn storm|hydras|bomb|grenade.'),
('azzar wonkawonka spawn storm', 3, 'Syntax: .azzar wonkawonka spawn storm. While playing: bring the storm on now.'),
('azzar wonkawonka spawn hydras', 3, 'Syntax: .azzar wonkawonka spawn hydras. While playing: bring the hydras out now.'),
('azzar wonkawonka spawn bomb', 3, 'Syntax: .azzar wonkawonka spawn bomb. While playing: place a land bomb 12 yards from you.'),
('azzar wonkawonka spawn grenade', 3, 'Syntax: .azzar wonkawonka spawn grenade. Give yourself 3 hand grenades (game members only).');
