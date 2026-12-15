--
-- Torn to Shreds 560313 deals its tooltip amount on every tick, as on the original CoA server.
DELETE FROM `spell_bonus_data` WHERE `entry` = 560313;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`)
VALUES (560313, 0, 0, 0, 0.045, 'Primalist Torn to Shreds: 4.5% AP per tick');
