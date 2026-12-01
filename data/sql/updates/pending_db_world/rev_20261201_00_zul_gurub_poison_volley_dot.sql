-- Zul'Gurub tester feedback of 2026-12-01 (round 13).

-- Razzashi Venombrood's Poison Volley (2118914) is a dummy carrier: each target it hits now takes its poison (2118915),
-- as in the live combat logs.
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 2118914 AND `spell_effect` = 2118915 AND `type` = 1;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`)
VALUES (2118914, 2118915, 1, 'Poison Volley - apply its poison on each target hit');

-- The poison had no difficulty row, so Heroic, Mythic and Ascended used the Normal spell.
DELETE FROM `spelldifficulty_dbc` WHERE `ID` = 72452;
INSERT INTO `spelldifficulty_dbc` (`ID`, `DifficultySpellID_1`, `DifficultySpellID_2`, `DifficultySpellID_3`,
`DifficultySpellID_4`) VALUES (72452, 2118915, 2118916, 2118917, 2118918);
