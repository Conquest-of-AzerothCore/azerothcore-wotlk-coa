-- Reaper (Domination) damage scaling, owner design of 2026-12-31. The server values are in AscensionReaperSpellContracts,
-- AscensionReaperTalents, AscensionReaperTalentProcs and AscensionReaperSpectralScythe.
-- Soul Splinter 805720: 13% attack power per tick instead of 5% (the Stamina part, 8%, is in the base-value hook).
DELETE FROM `spell_bonus_data` WHERE `entry` = 805720;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(805720, 0, 0, 0, 0.13, 'Reaper - Soul Splinter: 13% AP per tick; 8% Stamina in the base-value hook');

DELETE FROM `coa_client_spell_description` WHERE `ID` = 805719;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(805719, 'Erupt with ghastly force whenever you harvest a |cff5ee2ffReaped Soul|r, dealing ${($805720d*1000/$805720T1+1)*($805720m1+$805720ppl1+$STA*0.08+$AP*0.13)} Spellshadow Damage to nearby enemies over $805720d.', NULL);

-- Jailer's Will 524939: 40% of Strength instead of 30%, and the text names the percentage instead of the amount.
DELETE FROM `coa_client_spell_description` WHERE `ID` = 524939;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(524939, '|cFFFFFFFFSoul Strike|r now deals increased damage equal to 40% of your Strength.', NULL);

-- Soul Strike, every rank: 85% weapon damage. $m1 is the 75% of Spell.dbc, so the text adds 10.
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (500517, 500518, 500519, 500520, 500521, 500646);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(500517, '|cff5ee2ffGenerates 1 Reaped Soul|r\r\nStrikes an enemy for ${$m1+10}% Weapon Damage plus $s2 as Shadow damage, healing for $573293s1% of the damage dealt, plus $500574s1% of your missing health.', NULL),
(500518, '|cff5ee2ffGenerates 1 Reaped Soul|r\r\nStrikes an enemy for ${$m1+10}% Weapon Damage plus $s2 as Shadow damage, healing for $573293s1% of the damage dealt, plus $500574s1% of your missing health.', NULL),
(500519, '|cff5ee2ffGenerates 1 Reaped Soul|r\r\nStrikes an enemy for ${$m1+10}% Weapon Damage plus $s2 as Shadow damage, healing for $573293s1% of the damage dealt, plus $500574s1% of your missing health.', NULL),
(500520, '|cff5ee2ffGenerates 1 Reaped Soul|r\r\nStrikes an enemy for ${$m1+10}% Weapon Damage plus $s2 as Shadow damage, healing for $573293s1% of the damage dealt, plus $500574s1% of your missing health.', NULL),
(500521, '|cff5ee2ffGenerates 1 Reaped Soul|r\r\nStrikes an enemy for ${$m1+10}% Weapon Damage plus $s2 as Shadow damage, healing for $573293s1% of the damage dealt, plus $500574s1% of your missing health.', NULL),
(500646, '|cff5ee2ffGenerates 1 Reaped Soul|r\r\nStrikes an enemy for ${$m1+10}% Weapon Damage plus $s2 as Shadow damage, healing for $573293s1% of the damage dealt, plus $500574s1% of your missing health.', NULL);
