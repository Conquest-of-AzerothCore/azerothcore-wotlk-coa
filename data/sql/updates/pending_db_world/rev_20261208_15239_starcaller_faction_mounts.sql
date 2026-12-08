-- Starcaller level-40 mounts by faction: Huntress Saber (524643) for every Alliance race
-- and Moonchaser Kodo (525075) for every Horde race. Other fields keep the SkillLineAbility.dbc values.
DELETE FROM `skilllineability_dbc` WHERE `ID` IN (20077, 24763);
INSERT INTO `skilllineability_dbc` (`ID`, `SkillLine`, `Spell`, `RaceMask`, `ClassMask`, `ExcludeRace`, `ExcludeClass`, `MinSkillLineRank`, `SupercededBySpell`, `AcquireMethod`, `TrivialSkillLineRankHigh`, `TrivialSkillLineRankLow`, `CharacterPoints_1`, `CharacterPoints_2`) VALUES
(20077, 93, 524643, 1101, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(24763, 93, 525075, 690, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0);

DELETE FROM `trainer_spell` WHERE `TrainerId` = 900026 AND `SpellId` = 525075;
INSERT INTO `trainer_spell` (`TrainerId`, `SpellId`, `MoneyCost`, `ReqSkillLine`, `ReqSkillRank`, `ReqAbility1`, `ReqAbility2`, `ReqAbility3`, `ReqLevel`, `VerifiedBuild`) VALUES
(900026, 525075, 9600, 0, 0, 0, 0, 0, 40, 0);

DELETE FROM `spell_script_names` WHERE `spell_id` = 707752 AND `ScriptName` = 'aura_ascension_starcaller_lifecycle';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (707752, 'aura_ascension_starcaller_lifecycle');
