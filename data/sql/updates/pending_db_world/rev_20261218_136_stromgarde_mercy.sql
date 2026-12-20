-- Mace of Mercy still uses its original explicit enemy, melee range, health limit and visual.
-- The native melee check can always miss with untrained weapon skill. Copy the 355633 DBC row
-- and add only AttributesEx3 ALWAYS_HIT. Retain any existing server fields on reapplication.
INSERT IGNORE INTO `spell_dbc` (`ID`, `Attributes`, `AttributesEx2`, `AttributesEx3`, `FacingCasterFlags`,
  `TargetAuraState`, `CastingTimeIndex`, `InterruptFlags`, `AuraInterruptFlags`, `ProcChance`, `MaxLevel`,
  `BaseLevel`, `SpellLevel`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `EffectDieSides_1`,
  `EffectBasePoints_1`, `ImplicitTargetA_1`, `SpellVisualID_1`, `SpellIconID`, `SpellPriority`, `Name_Lang_enUS`,
  `Name_Lang_Mask`, `NameSubtext_Lang_Mask`, `Description_Lang_enUS`, `Description_Lang_Mask`,
  `AuraDescription_Lang_enUS`, `AuraDescription_Lang_Mask`, `DefenseType`, `PreventionType`,
  `EffectChainAmplitude_1`, `EffectChainAmplitude_2`, `EffectChainAmplitude_3`, `SchoolMask`,
  `EffectBonusMultiplier_1`) VALUES
(355633, 262160, 4, 262144, 1, 13, 1, 14, 524288, 101, 83, 1, 1, 2, -1, 3, 1, 149, 6, 1165, 559, 50, 'Mace of Mercy', 16712190, 16712190, 'Incapacitates an injured Hammerfall Grunt.\r\n\r\nOnly usable on creatures below 35% Health.', 16712190, 'Incapacitates an injured Hammerfall Grunt.\r\n\r\nOnly usable on creatures below 35% Health.', 16712190, 2, 2, 1, 1, 1, 1, 1);

UPDATE `spell_dbc` SET `AttributesEx3` = `AttributesEx3` | 262144 WHERE `ID` = 355633 AND (`AttributesEx3` & 262144) = 0;
