-- Displays 22324 and its alternate 22325 scale the male Forest Troll mesh by 1.5.
-- Cancel that multiplier only on the Blackwood guards and their fallen mercenary.
UPDATE `creature_template_model` AS `m`
INNER JOIN `creature_template` AS `t` ON `t`.`entry` = `m`.`CreatureID`
SET `m`.`DisplayScale` = 0.666667
WHERE ((`t`.`entry` = 764582 AND `t`.`name` = 'Forest Troll')
    OR (`t`.`entry` = 254989 AND `t`.`name` = 'Dead Forest Troll Mercenary'))
  AND `m`.`Idx` = 0 AND `m`.`CreatureDisplayID` = 22324 AND `m`.`DisplayScale` = 1;
