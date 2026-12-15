UPDATE `spell_dbc` SET `DurationIndex` = 31, `EffectAura_1` = 89, `EffectAuraPeriod_1` = 1000, `EffectBasePoints_1` = 19, `EffectDieSides_1` = 1 WHERE `ID` = 9426016;

UPDATE `coa_client_spell_description`
SET `Description` = 'Ice falls from the sky over the area, dealing $s1% of maximum health as Frost damage every $t1 sec to enemies within 8 yards.',
    `ToolTip` = 'Taking $s1% of maximum health as Frost damage every $t1 sec.'
WHERE `ID` = 9426016;

DELETE FROM `spell_script_names` WHERE `spell_id` = 9426016 AND `ScriptName` = 'spell_greench_blizzard';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(9426016, 'spell_greench_blizzard');
