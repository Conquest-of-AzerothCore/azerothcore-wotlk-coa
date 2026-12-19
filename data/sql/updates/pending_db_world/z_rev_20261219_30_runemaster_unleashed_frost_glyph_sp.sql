-- Unleashed Frost Glyph 520096: 0.25 spell power on its direct hit, 0.35 with Unleashed Power 807504's flat +0.10
-- (Ascension live combat logs from late August 2026, reported by the class reviewer on 2026-12-19).
DELETE FROM `spell_bonus_data` WHERE `entry` = 520096;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(520096, 0.25, 0, 0, 0, 'Ascension Runemaster Unleashed Frost Glyph');
