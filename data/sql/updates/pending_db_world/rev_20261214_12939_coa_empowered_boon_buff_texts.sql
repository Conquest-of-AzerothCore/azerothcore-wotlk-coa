-- Empowered Boons (#12939, owner ruling 2026-12-14): the buff texts disagree with the effects the server applies.
-- Empowered Boon of the Bear 523524 (Effect[0] aura 108 SPELLMOD_DAMAGE +10% on Wildclaw and Rylak's Bite) said
-- it reduced their Rage cost; Empowered Boon of the Turtle 523523 (Effect[0] aura 87 MiscValue 127, all schools,
-- -10%) said Physical damage only. Each ToolTip now follows its own Spell.dbc Description; the Descriptions stay.
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (523524, 523523);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(523524, 'Increases the damage of |cffffffffWildclaw|r and |cffffffffRylak''s Bite|r by $s1% for $d.', 'Increases the damage of |cffffffffWildclaw|r and |cffffffffRylak''s Bite|r by ${$w1}% for $d.'),
(523523, 'Reduces damage taken by $s1% for $d.', 'Damage taken reduced by ${$w1}%.');
