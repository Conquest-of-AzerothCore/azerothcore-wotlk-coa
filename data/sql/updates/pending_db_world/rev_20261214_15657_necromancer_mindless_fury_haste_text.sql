-- Mindless Fury (#15657, owner ruling 2026-12-14: keep the 10% spell haste, fix the text). The buff 805786 gives
-- 1% melee and ranged haste (effect 1, aura 192) and 10% spell haste (effect 2, aura 216) per stack. The talent
-- 805674 and the buff tooltip named effect 1; they now name effect 2, the rest of each Spell.dbc text unchanged.
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (805674, 805786);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(805674, 'Casting |cffffffffAnimate|r or |cff90ee90Command|r spells now increases your haste by $805786s2% for $805786d, stacking $805786u times.', NULL),
(805786, '', 'Haste increased by ${$w2}%.');
