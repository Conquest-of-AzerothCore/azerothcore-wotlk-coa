--
-- Lithic Lance: keep 180% Nature spell power and add 17.8% attack power.
DELETE FROM `spell_bonus_data` WHERE `entry` IN (681251);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(681251, 1.8, 0, 0.178, 0, 'Primalist - Lithic Lance: Nature spell power and attack power');

-- Primal Rush: its Nature damage adds 12.8% spell power and 8.9% attack power. The rank chain 500696-502724 is in
-- spell_ranks, so the first rank's row serves ranks 2-7.
DELETE FROM `spell_bonus_data` WHERE `entry` IN (500696);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(500696, 0.128, 0, 0.089, 0, 'Primalist - Primal Rush: spell power and attack power');

-- Mend Animal Spirit: the whole heal adds 109% spell power and 81% attack power, spread over its five ticks.
DELETE FROM `spell_bonus_data` WHERE `entry` IN (570335);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(570335, 0, 0.218, 0, 0.162, 'Primalist - Mend Animal Spirit: spell power and attack power per tick');
