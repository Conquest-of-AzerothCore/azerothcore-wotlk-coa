-- Stromgarde. Scale only the quest pickup. Its flat mesh extends 0.25237 yd
-- below the origin at full size. Keep it on the upstairs floor at 86.492.
START TRANSACTION;

UPDATE `gameobject_template` SET `size` = 0.4
WHERE `entry` = 255047 AND `displayId` = 63517 AND `type` = 3 AND `size` = 1;

UPDATE `gameobject` SET `position_z` = 86.593
WHERE `guid` = 12834001 AND `id` = 255047 AND `map` = 0
  AND `position_z` BETWEEN 86.7439 AND 86.7441;

-- Stephana's personal attacker uses the same display as all four lens apparitions (255383–255386).
UPDATE `creature_template_model` SET `CreatureDisplayID` = 4629
WHERE `CreatureID` = 1843403 AND `Idx` = 0 AND `CreatureDisplayID` = 1130;

COMMIT;
