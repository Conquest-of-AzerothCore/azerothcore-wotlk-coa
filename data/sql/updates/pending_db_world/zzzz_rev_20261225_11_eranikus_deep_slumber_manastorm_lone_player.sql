-- Shade of Eranikus (5709): in Manastorm his Deep Slumber never lands on a player who fights him alone (#13881).
-- Normal, Heroic and Mythic keep the default rule, which only spares tanks and healers.
DELETE FROM `coa_dungeon_boss_control` WHERE `entry` = 5709;
INSERT INTO `coa_dungeon_boss_control` (`entry`, `rules`, `modes`, `comment`) VALUES
(5709, 1, 7, 'Shade of Eranikus: Deep Slumber spares tanks and healers'),
(5709, 3, 8, 'Shade of Eranikus, Manastorm: Deep Slumber spares tanks, healers and a lone player');
