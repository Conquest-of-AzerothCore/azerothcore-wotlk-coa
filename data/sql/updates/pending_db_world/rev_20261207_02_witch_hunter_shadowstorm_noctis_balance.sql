-- Remove Desecrate->Shadowstorm 3s ICD (restore 520277 to Spell.dbc), rework Shadowstorm (520278) heal to 100% of damage dealt up to 25% max HP, and restore Noctis Blade heal to 80%.
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (520277, 520278, 802280, 680612, 680613, 680614, 680615);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(520278, 'Deals ${$m1*$<scalingbp>*0.8+$SP*0.24+$AP*0.08} Shadow damage to enemies within $a1 yds and heals you for 100% of the damage dealt, up to 25% of your maximum health.', ''),
(802280, 'Strike an enemy, dealing $s2% Weapon Damage plus ${$m1+0}, scaling with your parry rating, and healing you for 80% of the damage dealt.', ''),
(680612, 'Strike an enemy, dealing $s2% Weapon Damage plus ${$m1+0}, scaling with your parry rating, and healing you for 80% of the damage dealt.', ''),
(680613, 'Strike an enemy, dealing $s2% Weapon Damage plus ${$m1+0}, scaling with your parry rating, and healing you for 80% of the damage dealt.', ''),
(680614, 'Strike an enemy, dealing $s2% Weapon Damage plus ${$m1+0}, scaling with your parry rating, and healing you for 80% of the damage dealt.', ''),
(680615, 'Strike an enemy, dealing $s2% Weapon Damage plus ${$m1+0}, scaling with your parry rating, and healing you for 80% of the damage dealt.', '');
