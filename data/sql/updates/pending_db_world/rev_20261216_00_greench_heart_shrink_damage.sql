UPDATE `spell_dbc` SET `Effect_3` = 6, `EffectAura_3` = 89, `EffectAuraPeriod_3` = 2000, `EffectBasePoints_3` = 1,
    `EffectDieSides_3` = 1, `ImplicitTargetA_3` = 6
WHERE `ID` = 9426002;

UPDATE `coa_client_spell_description`
SET `ToolTip` = 'Size reduced, damage taken increased by $s2% and taking $s3% of maximum health as Physical damage every $t3 sec.'
WHERE `ID` = 9426002;

DELETE FROM `spell_script_names` WHERE `spell_id` = 9426002 AND `ScriptName` = 'spell_greench_heart_shrink';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(9426002, 'spell_greench_heart_shrink');
