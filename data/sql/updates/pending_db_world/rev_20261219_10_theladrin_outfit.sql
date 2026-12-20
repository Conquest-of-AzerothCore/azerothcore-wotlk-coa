-- Groundskeeper Theladrin at the study, farewell, shrine and Heart.
-- Silver-thread Armor, Silver Embroidered Sash, Dusky Leather Leggings and Silver-thread Boots and Cuffs.
-- The local outfit is inferred. Keep the caretaker's mantle, hand wraps and original face.
UPDATE `creature_display_preset` AS `p`
INNER JOIN `creature_template` AS `t` ON `t`.`entry` = `p`.`entry` AND `t`.`name` = 'Groundskeeper Theladrin'
INNER JOIN `creature_template_model` AS `m` ON `m`.`CreatureID` = `p`.`entry` AND `m`.`Idx` = 0 AND `m`.`CreatureDisplayID` = 55
SET `p`.`item_chest` = 6032, `p`.`item_waist` = 165956, `p`.`item_legs` = 11493,
    `p`.`item_feet` = 8603, `p`.`item_wrists` = 2295
WHERE `p`.`entry` IN (916183, 916197, 916199, 916283) AND `p`.`display_id` = 55
    AND `p`.`race` = 4 AND `p`.`gender` = 0 AND `p`.`class` = 11
    AND `p`.`item_head` = 0 AND `p`.`item_shoulders` = 2679 AND `p`.`item_body` = 5260
    AND `p`.`item_chest` = 165955 AND `p`.`item_waist` = 8590 AND `p`.`item_legs` = 165961
    AND `p`.`item_feet` = 11704 AND `p`.`item_wrists` = 20635 AND `p`.`item_hands` = 157891
    AND `p`.`item_back` = 0 AND `p`.`item_tabard` = 0
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 7110 AND `displayid` = 6032 AND `InventoryType` = 5)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 500843 AND `displayid` = 165956 AND `InventoryType` = 6)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 7373 AND `displayid` = 11493 AND `InventoryType` = 7)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 6394 AND `displayid` = 8603 AND `InventoryType` = 8)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 4036 AND `displayid` = 2295 AND `InventoryType` = 9);
