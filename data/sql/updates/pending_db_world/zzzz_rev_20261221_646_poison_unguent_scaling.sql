-- Poison Unguent Extract (#11836, #15813): the added Nature hits had no coefficient rows, so they missed the attack and
-- spell power terms of the item text: 0.1 each for 303083, 0.24 each for the level 60 ranks. The native
-- low-level spell penalty still reduces the spell power part of 303083 above level 16.
DELETE FROM `spell_bonus_data` WHERE `entry` IN (303083, 312912, 316912, 320912);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(303083, 0.1, 0, 0.1, 0, 'Poison Unguent Extract'),
(312912, 0.24, 0, 0.24, 0, 'Poison Unguent Extract (RPG T 1)'),
(316912, 0.24, 0, 0.24, 0, 'Poison Unguent Extract (RPG T 2)'),
(320912, 0.24, 0, 0.24, 0, 'Poison Unguent Extract (RPG T 3)');
