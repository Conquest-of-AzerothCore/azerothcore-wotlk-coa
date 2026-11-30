-- Masochistic Rage 803030 deals its self damage through 570097 after its delay; the tooltip names
-- ${$570097m1+$570097ppl1+$AP*0.36}, but 570097 had no bonus row and EffectBonusMultiplier 0, so
-- Unit::SpellDamageBonusDone added no attack power.
DELETE FROM `spell_bonus_data` WHERE `entry` = 570097;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(570097, 0, 0, 0.36, 0, 'Reaper - Masochistic Rage self damage');
