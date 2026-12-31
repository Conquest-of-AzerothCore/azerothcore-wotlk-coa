-- Soultaker 707135 (Reaper, Domination talent 704356): the buff each Reap hit stacks on the Reaper. 1% less chance to
-- be hit by melee (aura 184) and ranged (aura 185) attacks per stack, 9 stacks, 8 sec, icon 775
-- 5_blackwater_Border. AscensionReaperTalentProcs.cpp casts it.
DELETE FROM `spell_dbc` WHERE `ID` = 707135;
INSERT INTO `spell_dbc` (`ID`, `CastingTimeIndex`, `DurationIndex`, `RangeIndex`, `CumulativeAura`, `EquippedItemClass`,
    `Effect_1`, `Effect_2`, `EffectDieSides_1`, `EffectDieSides_2`, `EffectBasePoints_1`, `EffectBasePoints_2`,
    `ImplicitTargetA_1`, `ImplicitTargetA_2`, `EffectAura_1`, `EffectAura_2`, `SpellIconID`, `Name_Lang_enUS`,
    `AuraDescription_Lang_enUS`, `SpellClassSet`, `SchoolMask`) VALUES
(707135, 1, 31, 1, 9, -1, 6, 6, 1, 1, -2, -2, 1, 1, 184, 185, 775, 'Soultaker',
    'The sensation of their soul being reaped causes the enemies'' attacks to miss.', 36, 32);
