-- Native Parry (3127) for the Primalist (classmask 1073741824, trainer 900031) per owner ruling OD-05, as
-- Bloodmage ADR 0004 did for class 20. AscensionCompatData::ClassSpells and AscensionLiveBaseline::Spells
-- carry the same grant.
DELETE FROM `playercreateinfo_spell_custom` WHERE `racemask` = 0 AND `classmask` = 1073741824 AND `Spell` = 3127;
INSERT INTO `playercreateinfo_spell_custom` (`racemask`, `classmask`, `Spell`, `Note`) VALUES
(0, 1073741824, 3127, 'Primalist: Parry');

DELETE FROM `trainer_spell` WHERE `TrainerId` = 900031 AND `SpellId` = 3127;
INSERT INTO `trainer_spell` (`TrainerId`, `SpellId`, `MoneyCost`, `ReqSkillLine`, `ReqSkillRank`, `ReqAbility1`,
`ReqAbility2`, `ReqAbility3`, `ReqLevel`) VALUES
(900031, 3127, 2, 0, 0, 0, 0, 0, 1);
