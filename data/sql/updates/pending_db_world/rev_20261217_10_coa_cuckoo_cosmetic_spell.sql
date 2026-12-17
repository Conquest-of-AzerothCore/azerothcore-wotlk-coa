-- Cuckoo (item 262673, appearance 2992) teaches and shows spell 84387, which no client Spell.dbc holds.
-- The record is the one the other engine backpacks share (985235), with Cuckoo's own visual 61006 and icon 381.
DELETE FROM `spell_dbc` WHERE `ID` = 84387;
INSERT INTO `spell_dbc` (
    `ID`, `Attributes`, `AttributesEx`, `AttributesEx3`, `AttributesEx7`, `ShapeshiftExclude`,
    `CastingTimeIndex`, `ProcChance`, `DurationIndex`, `RangeIndex`, `CumulativeAura`, `EquippedItemClass`,
    `Effect_1`, `EffectDieSides_1`, `EffectBasePoints_1`, `ImplicitTargetA_1`, `EffectAura_1`,
    `SpellVisualID_1`, `SpellIconID`, `Name_Lang_enUS`, `Name_Lang_Mask`, `NameSubtext_Lang_Mask`,
    `Description_Lang_Mask`, `AuraDescription_Lang_Mask`, `EffectChainAmplitude_1`, `EffectChainAmplitude_2`,
    `EffectChainAmplitude_3`, `SchoolMask`)
VALUES
(84387, 687865856, 1024, 1114112, 268435456, 335544320, 1, 101, 21, 1, 1, -1, 6, 1, -1, 1, 4, 61006, 381,
    'Cuckoo', 16712190, 16712190, 16712190, 16712190, 1, 1, 1, 1);
