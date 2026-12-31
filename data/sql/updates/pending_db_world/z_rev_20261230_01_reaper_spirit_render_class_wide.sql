-- Spirit Render 570340 (Reaper, every specialization, level 20): spell penetration (aura 123, all magic schools) of 20
-- plus 0.5 per level above 20, so 40 at level 60, icon 83149 as before. AscensionReaperSpiritRender.cpp adds 20% of the
-- armor penetration rating; the second effect (aura 226, every second) keeps it up to date.
DELETE FROM `spell_dbc` WHERE `ID` = 570340;
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `AttributesEx2`, `AttributesEx3`, `CastingTimeIndex`, `ProcChance`,
    `BaseLevel`, `SpellLevel`, `DurationIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `Effect_2`,
    `EffectDieSides_1`, `EffectRealPointsPerLevel_1`, `EffectBasePoints_1`, `ImplicitTargetA_1`, `ImplicitTargetA_2`,
    `EffectAura_1`, `EffectAura_2`, `EffectAuraPeriod_2`, `EffectMiscValue_1`, `SpellIconID`, `Name_Lang_enUS`,
    `NameSubtext_Lang_enUS`, `SpellClassSet`, `SchoolMask`) VALUES
(570340, 262464, 1073741824, 67109376, 1, 101, 20, 20, 21, 1, -1, 6, 6, 1, -0.5, -21, 1, 1, 123, 226, 1000, 126, 83149,
    'Spirit Render', 'Passive', 36, 2);

DELETE FROM `spell_script_names` WHERE `spell_id` = 570340 AND `ScriptName` = 'aura_ascension_reaper_spirit_render';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(570340, 'aura_ascension_reaper_spirit_render');

-- A spell with a spellbook tab already has its level scaling in the client's $m1, so $m1+$ppl1 would count it twice (60
-- instead of 40 at level 60). The base is written out and only $ppl1 (-0.5 per level above 20) is read.
DELETE FROM `coa_client_spell_description` WHERE `ID` = 570340;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(570340, 'Increases your spell penetration by ${20-($ppl1)}, scaling with your level and 20% of your Armor penetration rating.', NULL);

-- Reaper trainer 900030: the price of the other level 20 spells.
DELETE FROM `trainer_spell` WHERE `TrainerId` = 900030 AND `SpellId` = 570340;
INSERT INTO `trainer_spell` (`TrainerId`, `SpellId`, `MoneyCost`, `ReqSkillLine`, `ReqSkillRank`, `ReqAbility1`,
    `ReqAbility2`, `ReqAbility3`, `ReqLevel`) VALUES
(900030, 570340, 2000, 0, 0, 0, 0, 0, 20);

-- Spellbook tab and Book of Ascension group: Soul (SkillLine 107). The client lists a class spell only with a
-- SkillLineAbility row and only patches rows it already has, so row 91074 is reused: its spell Umbral Wanderer 705431
-- is a talent for the unused ability Possess that no tree, trainer or item gives.
DELETE FROM `skilllineability_dbc` WHERE `ID` = 91074;
INSERT INTO `skilllineability_dbc` (`ID`, `SkillLine`, `Spell`, `RaceMask`, `ClassMask`, `ExcludeRace`,
    `ExcludeClass`, `MinSkillLineRank`, `SupercededBySpell`, `AcquireMethod`, `TrivialSkillLineRankHigh`,
    `TrivialSkillLineRankLow`, `CharacterPoints_1`, `CharacterPoints_2`) VALUES
(91074, 107, 570340, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0);

DELETE FROM `coa_client_skill_line_ability` WHERE `ID` = 91074;
INSERT INTO `coa_client_skill_line_ability` (`ID`, `SkillLine`) VALUES
(91074, 107);
