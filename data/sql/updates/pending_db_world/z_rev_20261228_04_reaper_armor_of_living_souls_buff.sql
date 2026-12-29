-- Armor of Living Souls 707099: the buff on the bar while Dark Soul 706784 holds bonus health. A dummy aura on the
-- Reaper (25 sec, icon 25778 ability_bastion_monk, not cancellable); AscensionReaperDarkSoul.cpp applies
-- the health.
DELETE FROM `spell_dbc` WHERE `ID` = 707099;
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `DurationIndex`, `RangeIndex`, `EquippedItemClass`,
    `Effect_1`, `ImplicitTargetA_1`, `EffectAura_1`, `SpellIconID`, `Name_Lang_enUS`, `AuraDescription_Lang_enUS`,
    `SpellClassSet`, `SchoolMask`) VALUES
(707099, 2147483648, 1, 63, 1, -1, 6, 1, 4, 25778, 'Armor of Living Souls',
    'Healing while at maximum health increases your health pool.', 36, 32);
