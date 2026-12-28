-- Barrens caravan carts pull the Pack Kodo on seat 2 like the Mulgore and Durotar carts (#14762)
DELETE FROM `vehicle_accessory`
WHERE `guid` IN (9006200, 9006201, 9006202) AND `seat_id` = 2 AND `accessory_entry` IN (9303000, 9303001);
INSERT INTO `vehicle_accessory`
    (`guid`, `accessory_entry`, `seat_id`, `minion`, `description`, `summontype`, `summontimer`) VALUES
(9006200, 9303001, 2, 1, 'Pack Kodo', 8, 0),
(9006201, 9303001, 2, 1, 'Pack Kodo', 8, 0),
(9006202, 9303001, 2, 1, 'Pack Kodo', 8, 0);
