-- Ranger (class 21) attack power coefficients from the Spell.dbc tooltips (Ranger ADR 0003).
-- Keyed on the first rank of each chain; SpellMgr::GetSpellBonusData falls back to it for later ranks.
-- No tooltip names a spell power term, so direct_bonus and dot_bonus stay 0.
-- Quel'dorei Poison 586212 also selects ranged attack power in ranger_secondary_contracts.
DELETE FROM `spell_bonus_data` WHERE `entry` IN (500071, 524870, 586212, 800360, 804712, 806342, 806368, 803851);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(500071, 0, 0, 0.360687, 0, 'Ranger: Neurotoxin Arrow ranged attack power per the tooltip'),
(524870, 0, 0, 0.27, 0, 'Ranger: Incendiary Shot ranged attack power per the tooltip'),
(586212, 0, 0, 0, 0.15, 'Ranger: Quel''dorei Poison ranged attack power per tick per the 560802 tooltip'),
(800360, 0, 0, 0.4785, 0, 'Ranger: Hookshot attack power per the tooltip'),
(804712, 0, 0, 0.2, 0, 'Ranger: Emerald Arrow ranged attack power per the tooltip'),
(806342, 0, 0, 0.33, 0, 'Ranger: Whipvine Arrow ranged attack power per the tooltip'),
(806368, 0, 0, 0.35, 0, 'Ranger: Woodland Arrow ranged attack power per the tooltip'),
(803851, 0, 0, 0, 0.080055, 'Ranger: Ravage attack power per tick per the tooltip');
