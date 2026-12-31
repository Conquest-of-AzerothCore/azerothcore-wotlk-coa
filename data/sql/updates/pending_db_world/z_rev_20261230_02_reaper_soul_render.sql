-- Soul Render 570338 (Reaper, Soul, level 20): replaces Spirit Render, which is now class spell 570340. The row
-- overrides Spell.dbc: 25% critical strike damage bonus (aura 163, all schools), icon 1436 5_paladinskill31_Border.
DELETE FROM `spell_dbc` WHERE `ID` = 570338;
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `AttributesEx2`, `AttributesEx3`, `CastingTimeIndex`, `ProcChance`,
    `BaseLevel`, `SpellLevel`, `DurationIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `EffectDieSides_1`,
    `EffectBasePoints_1`, `ImplicitTargetA_1`, `EffectAura_1`, `EffectMiscValue_1`, `SpellIconID`, `Name_Lang_enUS`,
    `NameSubtext_Lang_enUS`, `SpellClassSet`, `SchoolMask`) VALUES
(570338, 262464, 1073741824, 67109376, 1, 101, 20, 20, 21, 1, -1, 6, 1, 24, 1, 163, 127, 1436, 'Soul Render',
    'Specialization', 36, 32);

DELETE FROM `coa_client_spell_description` WHERE `ID` = 570338;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(570338, '|cFF66DDFFLevel 20 Passive|r\r\nIncreases your critical strike damage bonus by $s1%.', NULL);
