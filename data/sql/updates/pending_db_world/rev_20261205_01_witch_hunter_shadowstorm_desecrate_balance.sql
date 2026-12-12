-- Desecrate cone 90 degrees, plus streamed client tooltips aligned with Witch Hunter Shadowstorm/Noctis Blade/Night King updates.
DELETE FROM `spell_cone` WHERE `ID` = 680518;
INSERT INTO `spell_cone` (`ID`, `ConeDegrees`) VALUES (680518, 90);

DELETE FROM `coa_client_spell_description` WHERE `ID` IN (520277, 520278, 802280, 680612, 680613, 680614, 680615, 707067);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(520277, 'Damage dealt by |CffffffffPommel Smash|r now has a $h% chance to trigger a |cffffffffShadowstorm|r.\r\n\r\nCasting |cffffffffDesecrate|r triggers |cffffffffShadowstorm|r (3 sec cooldown).@s:520278:0@', ''),
(520278, 'Deals ${$m1*$<scalingbp>+$SP*0.3+$AP*.1} Shadow damage to enemies within $a1 yds and heals you for 25% of the damage dealt.', ''),
(802280, 'Strike an enemy, dealing $s2% Weapon Damage plus ${$m1+0}, scaling with your parry rating, and healing you for 70% of the damage dealt.', ''),
(680612, 'Strike an enemy, dealing $s2% Weapon Damage plus ${$m1+0}, scaling with your parry rating, and healing you for 70% of the damage dealt.', ''),
(680613, 'Strike an enemy, dealing $s2% Weapon Damage plus ${$m1+0}, scaling with your parry rating, and healing you for 70% of the damage dealt.', ''),
(680614, 'Strike an enemy, dealing $s2% Weapon Damage plus ${$m1+0}, scaling with your parry rating, and healing you for 70% of the damage dealt.', ''),
(680615, 'Strike an enemy, dealing $s2% Weapon Damage plus ${$m1+0}, scaling with your parry rating, and healing you for 70% of the damage dealt.', ''),
(707067, '|cffffffffNoctis Blade|r now consumes |cffffffffShadow Brand|r to deal 30% increased damage.', '');
