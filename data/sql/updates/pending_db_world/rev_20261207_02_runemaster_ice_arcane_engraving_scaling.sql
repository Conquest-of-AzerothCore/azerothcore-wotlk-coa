DELETE FROM `spell_bonus_data` WHERE `entry` IN (653217, 653263);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(653217, 0.36, 0, 0.24, 0, 'Ice Engraving: 36% Frost spell power and 24% attack power'),
(653263, 0.3, 0, 0.05, 0, 'Arcane Engraving: 30% Arcane spell power and 5% attack power');
