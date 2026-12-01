-- Gravesite 572213 names ${$300979m1*$<scalingbp>+$AP*0.36} Shadow damage, but its hit 300979 had no bonus row and
-- Effect[0] has EffectBonusMultiplier 0, so Unit::SpellDamageBonusDone added no attack power: a hit at 394 attack
-- power read 533, the scaled base alone, against about 676 with the 0.36 x AP term.
DELETE FROM `spell_bonus_data` WHERE `entry` = 300979;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(300979, 0, 0, 0.36, 0, 'Reaper - Gravesite');
