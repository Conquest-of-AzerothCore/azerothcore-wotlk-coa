-- Reaper's Pact 804001 (Reaper): the spell works but players cannot learn it for now. 12 sec link to one ally, 60 sec
-- cooldown. The row overrides Spell.dbc, which has 10 min and no cooldown: 20% of the damage the ally takes goes to the
-- Reaper (aura 81), the ally takes 5% less (aura 87), one ally at a time (AttributesEx5 32). AscensionReaperPact.cpp
-- ends it beyond 30 yards, below 20% health and after a redirected hit of more than 12% of the Reaper's maximum health.
DELETE FROM `spell_dbc` WHERE `ID` = 804001;
INSERT INTO `spell_dbc` (`ID`, `AttributesEx`, `AttributesEx2`, `AttributesEx5`, `FacingCasterFlags`,
    `CastingTimeIndex`, `RecoveryTime`, `InterruptFlags`, `ProcChance`, `BaseLevel`, `SpellLevel`, `DurationIndex`,
    `PowerType`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `Effect_2`, `Effect_3`, `EffectDieSides_1`,
    `EffectDieSides_2`, `EffectBasePoints_1`, `EffectBasePoints_2`, `ImplicitTargetA_1`, `ImplicitTargetA_2`,
    `ImplicitTargetA_3`, `EffectAura_1`, `EffectAura_2`, `EffectAura_3`, `EffectAuraPeriod_3`, `EffectMiscValue_1`,
    `EffectMiscValue_2`, `SpellVisualID_1`, `SpellIconID`, `Name_Lang_enUS`, `StartRecoveryCategory`,
    `StartRecoveryTime`, `SpellClassSet`, `DefenseType`, `PreventionType`, `SchoolMask`) VALUES
(804001, 524288, 1073741824, 32, 1, 1, 60000, 15, 101, 40, 40, 29, 6, 4, -1, 6, 6, 6, 1, 1, 19, -6, 21, 21, 21, 81, 87,
    226, 1000, 127, 127, 886, 28376, 'Reaper''s Pact', 133, 1250, 36, 1, 1, 32);

DELETE FROM `spell_script_names` WHERE `spell_id` = 804001 AND `ScriptName` = 'aura_ascension_reaper_pact';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(804001, 'aura_ascension_reaper_pact');

DELETE FROM `coa_client_spell_description` WHERE `ID` = 804001;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(804001, 'You link yourself with an ally, reducing all damage they take by $s2% and redirecting $s1% of all damage they take to you. Lasts $d.\r\n\r\nThe link breaks if you are more than 30 yds from the ally, if you fall below 20% health, or if a redirected hit costs you more than 12% of your maximum health.', 'You are linked to a Reaper, causing $s1% of all damage you take to be redirected to them.\r\n\r\nIn addition, you suffer $s2% less damage from all sources.');
