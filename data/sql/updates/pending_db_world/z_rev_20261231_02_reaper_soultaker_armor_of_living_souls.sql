-- Reaper (Domination) tank tuning, owner design of 2026-12-31.
-- Soultaker buff 707135: 6 stacks instead of 9, 9 sec (SpellDuration 105) instead of 8, icon 638
-- 5_assassinskill11_Border instead of 775 5_blackwater_Border.
DELETE FROM `spell_dbc` WHERE `ID` = 707135;
INSERT INTO `spell_dbc` (`ID`, `CastingTimeIndex`, `DurationIndex`, `RangeIndex`, `CumulativeAura`, `EquippedItemClass`,
    `Effect_1`, `Effect_2`, `EffectDieSides_1`, `EffectDieSides_2`, `EffectBasePoints_1`, `EffectBasePoints_2`,
    `ImplicitTargetA_1`, `ImplicitTargetA_2`, `EffectAura_1`, `EffectAura_2`, `SpellIconID`, `Name_Lang_enUS`,
    `AuraDescription_Lang_enUS`, `SpellClassSet`, `SchoolMask`) VALUES
(707135, 1, 105, 1, 6, -1, 6, 6, 1, 1, -2, -2, 1, 1, 184, 185, 638, 'Soultaker',
    'The sensation of their soul being reaped causes the enemies'' attacks to miss.', 36, 32);

DELETE FROM `coa_client_spell_description` WHERE `ID` = 704356;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(704356, 'Damage dealt with |cffffffffDreadwake|r now reduces the cooldown of |cFFFFFFFFTormented Souls|r by $/1000;582751s1 sec. |cffffffffReap|r now causes enemy attacks to miss you by 1% for 9 seconds, stacking up to 6 times.', NULL);

-- Dark Soul 706784: Armor of Living Souls takes 30% of the overhealing instead of 25% (AscensionReaperDarkSoul.cpp).
DELETE FROM `coa_client_spell_description` WHERE `ID` = 706784;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(706784, '|cFF66DDFFLevel 40 Passive|r\r\nIncreases your Stamina equal to your Armor penetration rating, excluding the bonus from |cffffffffSpectre Strength|r.\r\n\r\n|cffffffffArmor of Living Souls|r\r\nYour overheals bind stray soul-fragments to your frame, thickening your lifeblood with every strike.\r\n\r\n30% of the overhealing from your own Reaper abilities and your |cffffffffSpectral Warden|r is added to your maximum health for 25 sec. Each gain has its own duration.\r\n\r\nThis bonus health cannot exceed your Armor penetration percentage of your maximum health, and does not increase healing based on maximum or missing health.', NULL);
