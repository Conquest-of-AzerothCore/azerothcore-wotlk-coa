-- Groundskeeper Dalenian at the cave, groundskeeper's post and farewell.
-- Dark Leather Tunic, Silver Embroidered Sash, Forestwalker Kilt and Silver-thread Boots and Cuffs.
-- The local outfit is inferred. Keep the unarmored shoulders, hand wraps and original face.
UPDATE `creature_display_preset` AS `p`
INNER JOIN `creature_template` AS `t` ON `t`.`entry` = `p`.`entry` AND `t`.`name` = 'Groundskeeper Dalenian'
INNER JOIN `creature_template_model` AS `m` ON `m`.`CreatureID` = `p`.`entry` AND `m`.`Idx` = 0 AND `m`.`CreatureDisplayID` = 55
SET `p`.`item_chest` = 13514, `p`.`item_waist` = 165956, `p`.`item_legs` = 35315,
    `p`.`item_feet` = 8603, `p`.`item_wrists` = 2295
WHERE `p`.`entry` IN (916177, 916192, 916277) AND `p`.`display_id` = 55
    AND `p`.`race` = 4 AND `p`.`gender` = 0 AND `p`.`class` = 11
    AND `p`.`item_head` = 0 AND `p`.`item_shoulders` = 0 AND `p`.`item_body` = 5260
    AND `p`.`item_chest` = 165955 AND `p`.`item_waist` = 8590 AND `p`.`item_legs` = 165879
    AND `p`.`item_feet` = 3797 AND `p`.`item_wrists` = 14382 AND `p`.`item_hands` = 157891
    AND `p`.`item_back` = 0 AND `p`.`item_tabard` = 0
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 2317 AND `displayid` = 13514 AND `InventoryType` = 5)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 500843 AND `displayid` = 165956 AND `InventoryType` = 6)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 30535 AND `displayid` = 35315 AND `InventoryType` = 7)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 6394 AND `displayid` = 8603 AND `InventoryType` = 8)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 4036 AND `displayid` = 2295 AND `InventoryType` = 9);
