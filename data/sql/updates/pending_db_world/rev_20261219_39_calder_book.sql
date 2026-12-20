-- Calder Verass, Feralas. Off-hand choice B from the Descension HD comparison.
UPDATE `creature_equip_template` AS `e`
INNER JOIN `creature_template` AS `t` ON `t`.`entry` = `e`.`CreatureID`
SET `e`.`ItemID2` = 12860
WHERE `t`.`entry` = 930005 AND `t`.`name` = 'Calder Verass'
  AND `e`.`ID` = 1 AND `e`.`ItemID1` = 0 AND `e`.`ItemID2` = 34206 AND `e`.`ItemID3` = 0
  AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 12860 AND `displayid` = 18031 AND `InventoryType` = 23);
