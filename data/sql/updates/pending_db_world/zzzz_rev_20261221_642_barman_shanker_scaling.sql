-- Barman Shanker (#15249): Shanked! (13318) reads ${($M1+$PL*0.4286+$AP*0.13+$SP*0.2)*10} damage over its 10 ticks,
-- but had no coefficient row, so the bleed ignored attack power and spell power.
DELETE FROM `spell_bonus_data` WHERE `entry` = 13318;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(13318, 0, 0.2, 0, 0.13, 'Barman Shanker - Shanked!');
