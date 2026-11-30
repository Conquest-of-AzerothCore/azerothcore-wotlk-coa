-- Bloodshatter and Ghastly Screech name an attack power term in their tooltips (${$m1+0+$AP*.2},
-- ${$m3+0+$AP*.25} at the end of the duration), but neither damage spell had a bonus row and every effect has
-- EffectBonusMultiplier 0, so Unit::SpellDamageBonusDone added no attack power. Every Ghastly Screech rank deals its
-- end damage through 806147, triggered by its periodic aura with the rank's value, so the row sits on 806147.
DELETE FROM `spell_bonus_data` WHERE `entry` IN (505326, 806147);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(505326, 0, 0, 0.2, 0, 'Reaper - Bloodshatter'),
(806147, 0, 0, 0.25, 0, 'Reaper - Ghastly Screech end damage');
