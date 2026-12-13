UPDATE `creature_template` SET `ScriptName` = 'npc_azzar_rikky' WHERE `entry` = 371921;
UPDATE `creature_template` SET `ScriptName` = 'npc_azzar_bullet_romper_fel_reaver' WHERE `entry` = 99508;

DELETE FROM `creature_queststarter` WHERE `id` = 371921 AND `quest` IN (1650227, 1650266);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(371921, 1650227),
(371921, 1650266);

DELETE FROM `spell_script_names` WHERE `spell_id` = 255618 AND `ScriptName` = 'spell_azzar_bullet_romper_golden_flight';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(255618, 'spell_azzar_bullet_romper_golden_flight');

DELETE FROM `command` WHERE `name` LIKE 'azzar bulletromper%';
INSERT INTO `command` (`name`, `security`, `help`) VALUES
('azzar bulletromper', 3, 'Syntax: .azzar bulletromper session|round|spawn. Bullet Romper debug commands.'),
('azzar bulletromper session', 3, 'Syntax: .azzar bulletromper session start|stop|info.'),
('azzar bulletromper session start', 3, 'Syntax: .azzar bulletromper session start. Start Bullet Romper for you and your group without Rikky.'),
('azzar bulletromper session stop', 3, 'Syntax: .azzar bulletromper session stop. End the Bullet Romper session in this arena and send everyone back to the Faire.'),
('azzar bulletromper session info', 3, 'Syntax: .azzar bulletromper session info. Show the phase, round, time left, Fel Reaver health, each pilot and your mecha''s distance to the Fel Reaver.'),
('azzar bulletromper round', 3, 'Syntax: .azzar bulletromper round countdown|time|hp|kill.'),
('azzar bulletromper round countdown', 3, 'Syntax: .azzar bulletromper round countdown skip.'),
('azzar bulletromper round countdown skip', 3, 'Syntax: .azzar bulletromper round countdown skip. Start the countdown from the lobby, or start the fight now during the countdown.'),
('azzar bulletromper round time', 3, 'Syntax: .azzar bulletromper round time #seconds. While playing: set the time left.'),
('azzar bulletromper round hp', 3, 'Syntax: .azzar bulletromper round hp #percent. While playing: set the Fel Reaver''s health to that share of its maximum.'),
('azzar bulletromper round kill', 3, 'Syntax: .azzar bulletromper round kill. While playing: kill the Fel Reaver, which wins the round.'),
('azzar bulletromper spawn', 3, 'Syntax: .azzar bulletromper spawn pillar|vortex|floor|ring|rain|smash. While playing: send that attack now.'),
('azzar bulletromper spawn pillar', 3, 'Syntax: .azzar bulletromper spawn pillar. Start the air phase with its Fel Pillars now.'),
('azzar bulletromper spawn vortex', 3, 'Syntax: .azzar bulletromper spawn vortex. Send the next wave of red fires now.'),
('azzar bulletromper spawn floor', 3, 'Syntax: .azzar bulletromper spawn floor. Warn of the green floor and blast it 7 seconds later.'),
('azzar bulletromper spawn ring', 3, 'Syntax: .azzar bulletromper spawn ring. Send a fel shock ring from your position.'),
('azzar bulletromper spawn rain', 3, 'Syntax: .azzar bulletromper spawn rain. Fire a fel cannon shot at your position.'),
('azzar bulletromper spawn smash', 3, 'Syntax: .azzar bulletromper spawn smash. Destroy every standing Fel Pillar.');
