-- Nests and Feathers (175065): Nests 2300669 kept sparkling after 5/5 Nests cleaned and Gryphon Feathers 2300670
-- after 7/7, until the whole quest was done. Without the goober/chest quest ids each sparkles only while its own
-- objective is short (realm footage: feathers dark at 7/7 with nests unfinished, 9elvxh9Fct0 00:44:39).
UPDATE `gameobject_template` SET `Data1` = 0 WHERE `entry` = 2300669;
UPDATE `gameobject_template` SET `Data8` = 0 WHERE `entry` = 2300670;

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (2300669, 2300670);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`,
    `artkit2`, `artkit3`) VALUES
(2300669, 0, 4, 0, 0, 0, 0, 0, 0),
(2300670, 0, 4, 0, 0, 0, 0, 0, 0);

-- The Nest's quest gate moves from its goober data to the Opening (3365) Nest branch: the quest must be taken and
-- Nests cleaned below 5.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0 AND `SourceEntry` = 3365
    AND `ElseGroup` = 2 AND `ConditionTypeOrReference` IN (9, 48) AND `ConditionValue1` = 175065;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 3365, 0, 2, 9, 0, 175065, 0, 0, 0, 173, 0, '', 'Opening on a Nest needs Nests and Feathers taken'),
(17, 0, 3365, 0, 2, 48, 0, 175065, 0, 5, 1, 173, 0, '', 'Opening on a Nest needs Nests cleaned below 5');

-- 16 Gryphon Feathers for 7 needed were too many (user); nine stay, spread around the bastion.
DELETE FROM `gameobject` WHERE `id` = 2300670
    AND `guid` IN (9983016, 9983019, 9983020, 9983023, 9983025, 9983027, 9983030);
