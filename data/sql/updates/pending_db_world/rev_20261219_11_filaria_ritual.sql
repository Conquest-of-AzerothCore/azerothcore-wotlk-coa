-- Priestess Filaria at the study of the spirits. A Focused Mind (85004) describes an ongoing ritual.
-- She faces the eventual private apparition at 4468.70, -6962.90 in Voices Beyond the Veil (85024).
-- Visual only. Two blue hand effects, no spell cast, quest credit or extra spirit. The effect is inferred.
UPDATE `creature` AS `c`
INNER JOIN `creature_template_addon` AS `a` ON `a`.`entry` = `c`.`id`
INNER JOIN `creature_template` AS `t` ON `t`.`entry` = `c`.`id` AND `t`.`name` = 'Priestess Filaria'
LEFT JOIN `creature_addon` AS `own` ON `own`.`guid` = `c`.`guid`
SET `c`.`orientation` = 1.258, `a`.`auras` = '900901'
WHERE `c`.`guid` = 12840004 AND `c`.`id` = 916181 AND `c`.`map` = 1 AND `c`.`MovementType` = 0
    AND ABS(`c`.`position_x` - 4467.63) < 0.006 AND ABS(`c`.`position_y` + 6966.21) < 0.006
    AND ABS(`c`.`position_z` - 110.012) < 0.001 AND ABS(`c`.`orientation` - 2.56) < 0.0001
    AND `a`.`emote` = 468 AND `a`.`auras` IS NULL AND `own`.`guid` IS NULL
    AND `t`.`AIName` = 'SmartAI' AND `a`.`path_id` = 0
    AND EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 916181 AND `source_type` = 0
        AND `action_type` = 12 AND `action_param1` = 916176 AND `action_param2` = 3 AND `action_param3` = 44000);
