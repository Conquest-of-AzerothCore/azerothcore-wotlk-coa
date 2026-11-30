-- Wraithblade 805258 and its ranks name ${$m2+0+$sp*0.625+$ap*0.18} Shadow damage; the bonus row of
-- rev_20261130_120 carried only the attack power term, so spell power added nothing to the Shadow part.
DELETE FROM `spell_bonus_data` WHERE `entry` = 805258;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(805258, 0.625, 0, 0.18, 0, 'Reaper - Wraithblade');
