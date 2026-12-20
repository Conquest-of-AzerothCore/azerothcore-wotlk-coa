-- The Shattered Strand. Reposition the existing refinery and its own sentries as one group.
-- ADT 834793, Altartidalmastery01. Top at 3.9724, the three altar feet start at local -0.174.
-- The inset seats the feet on the bevel. A three-yard focus accommodates the height from the sand.
-- The spell, recipe, models, drops, respawn times and phase are unchanged.
UPDATE `gameobject` AS `g`
INNER JOIN `gameobject_template` AS `t` ON `t`.`entry` = `g`.`id`
INNER JOIN `creature` AS `a` ON `a`.`guid` = 12101003 AND `a`.`map` = `g`.`map`
INNER JOIN `creature` AS `b` ON `b`.`guid` = 12101004 AND `b`.`map` = `g`.`map`
LEFT JOIN `gameobject` AS `other` ON `other`.`id` = `g`.`id` AND `other`.`guid` <> `g`.`guid`
SET `g`.`position_x` = 4114.29,
    `g`.`position_y` = -6933.06,
    `g`.`position_z` = 4.052,
    `t`.`Data1` = 3,
    `a`.`position_x` = 4118.84,
    `a`.`position_y` = -6931.991,
    `a`.`position_z` = 1.654,
    `a`.`orientation` = 3.37256,
    `b`.`position_x` = 4109.65,
    `b`.`position_y` = -6931.9,
    `b`.`position_z` = 1.621,
    `b`.`orientation` = 6.038207
WHERE `g`.`guid` = 12101006 AND `g`.`id` = 395912 AND `g`.`map` = 1 AND `other`.`guid` IS NULL
    AND `t`.`type` = 8 AND `t`.`displayId` = 402 AND `t`.`Data0` = 1670 AND `t`.`Data1` = 1
    AND `g`.`orientation` = 0 AND `g`.`rotation3` = 1 AND `g`.`phaseMask` = 1 AND `g`.`spawnMask` = 1
    AND `a`.`id` = 918578 AND `b`.`id` = 918578 AND `a`.`MovementType` = 0 AND `b`.`MovementType` = 0
    AND `a`.`phaseMask` = 1 AND `b`.`phaseMask` = 1 AND `a`.`spawnMask` = 1 AND `b`.`spawnMask` = 1
    AND ABS(`g`.`position_x` - 4123.84) < 0.0006
    AND ABS(`g`.`position_y` + 6933.991) < 0.0006
    AND ABS(`g`.`position_z` - 1.665) < 0.0006
    AND ABS(`a`.`position_x` - 4128.84) < 0.0006
    AND ABS(`a`.`position_y` + 6931.991) < 0.0006
    AND ABS(`a`.`position_z` - 2.625) < 0.0006
    AND ABS(`a`.`orientation` - 3.5221) < 0.0006
    AND ABS(`b`.`position_x` - 4118.84) < 0.0006
    AND ABS(`b`.`position_y` + 6931.991) < 0.0006
    AND ABS(`b`.`position_z` - 1.654) < 0.0006
    AND ABS(`b`.`orientation` - 5.9027) < 0.0006;
