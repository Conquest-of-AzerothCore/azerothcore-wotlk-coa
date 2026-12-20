-- Aerithel's three appearances share a book. Change only her offhand.
-- This is a local visual choice. The Book of Highborne Hymns reward is unchanged.
UPDATE `creature_equip_template` AS `e`
INNER JOIN `creature_template` AS `t` ON `t`.`entry` = `e`.`CreatureID`
SET `e`.`ItemID2` = 62235
WHERE ((`t`.`entry` IN (916188, 916288) AND `t`.`name` = 'High Priestess Aerithel Sorrowsong')
    OR (`t`.`entry` = 97530 AND `t`.`name` = 'Aerithel Sorrowsong'))
    AND `e`.`ID` = 1 AND `e`.`ItemID1` = 0 AND `e`.`ItemID2` = 34206 AND `e`.`ItemID3` = 0
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 62235 AND `displayid` = 130413 AND `InventoryType` = 23);
