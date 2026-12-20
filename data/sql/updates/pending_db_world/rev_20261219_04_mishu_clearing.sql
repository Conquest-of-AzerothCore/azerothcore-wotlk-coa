-- The original five-yard grazing circle crossed the sleeping bear.
-- Keep this stag on the gentler shelf below Mishu, with the same movement and loot.
UPDATE `creature` AS `c`
INNER JOIN `creature` AS `bear` ON `bear`.`guid` = 12820002 AND `bear`.`id` = 255340 AND `bear`.`map` = 1
LEFT JOIN `creature_addon` AS `a` ON `a`.`guid` = `c`.`guid`
LEFT JOIN `creature_movement_override` AS `m` ON `m`.`SpawnId` = `c`.`guid`
SET `c`.`position_x` = 2389.5, `c`.`position_y` = -858.75, `c`.`position_z` = 146.6652
WHERE `c`.`guid` = 34634 AND `c`.`id` = 3817 AND `c`.`map` = 1
  AND `c`.`spawnMask` = 1 AND `c`.`phaseMask` = 1
  AND `c`.`MovementType` = 1 AND `c`.`wander_distance` = 5 AND `c`.`currentwaypoint` = 0
  AND `a`.`guid` IS NULL AND `m`.`SpawnId` IS NULL
  AND ABS(`c`.`position_x` - 2391.41) < 0.0051 AND ABS(`c`.`position_y` + 880.808) < 0.00055
  AND ABS(`c`.`position_z` - 150.454) < 0.00055 AND ABS(`c`.`orientation` - 3.76321) < 0.000006
  AND ABS(`bear`.`position_x` - 2391.33) < 0.0051 AND ABS(`bear`.`position_y` + 876.639) < 0.00055
  AND ABS(`bear`.`position_z` - 149.214) < 0.00055;
