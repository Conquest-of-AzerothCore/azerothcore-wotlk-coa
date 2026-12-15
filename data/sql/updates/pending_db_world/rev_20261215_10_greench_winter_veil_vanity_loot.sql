DROP TEMPORARY TABLE IF EXISTS `greench_red_vestments`, `greench_green_vestments`;
CREATE TEMPORARY TABLE `greench_red_vestments` SELECT * FROM `item_template` WHERE `entry` = 141493;
CREATE TEMPORARY TABLE `greench_green_vestments` SELECT * FROM `item_template` WHERE `entry` = 141493;
UPDATE `greench_red_vestments` SET `entry` = 9426003, `name` = 'Red Christmas Vestments', `displayid` = 68170;
UPDATE `greench_green_vestments` SET `entry` = 9426004, `name` = 'Green Christmas Vestments', `displayid` = 68166;
INSERT INTO `item_template` SELECT * FROM `greench_red_vestments`
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `displayid` = VALUES(`displayid`);
INSERT INTO `item_template` SELECT * FROM `greench_green_vestments`
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `displayid` = VALUES(`displayid`);
DROP TEMPORARY TABLE `greench_red_vestments`, `greench_green_vestments`;

DELETE FROM `item_dbc` WHERE `ID` IN (9426003, 9426004)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 9426003);
INSERT INTO `item_dbc` (`ID`, `ClassID`, `SubclassID`, `Sound_Override_Subclassid`, `Material`, `DisplayInfoID`, `InventoryType`,
    `SheatheType`)
SELECT `n`.`ID`, 15, 0, -1, 2, `n`.`DisplayInfoID`, 0, 0
FROM (SELECT 9426003 AS `ID`, 68170 AS `DisplayInfoID` UNION ALL SELECT 9426004, 68166) AS `n`
WHERE EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 9426003);

DELETE FROM `item_loot_template` WHERE `Entry` = 9426001
    AND `Item` IN (499187, 499188, 499189, 499190, 499191, 499192, 499679, 6300518, 9426003, 9426004);
INSERT INTO `item_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`,
    `MaxCount`, `Comment`)
SELECT 9426001, `n`.`Item`, 0, `n`.`Chance`, 0, 1, 0, 1, 1, `n`.`Comment`
FROM (
    SELECT 499679 AS `Item`, 5 AS `Chance`, 'Greench''s Returned Present - Minion of Grumpus' AS `Comment`
    UNION ALL SELECT 499192, 20, 'Greench''s Returned Present - Lump of Coal'
    UNION ALL SELECT 9426003, 10, 'Greench''s Returned Present - Red Christmas Vestments'
    UNION ALL SELECT 9426004, 10, 'Greench''s Returned Present - Green Christmas Vestments'
    UNION ALL SELECT 499187, 15, 'Greench''s Returned Present - Miniature Winter Veil Tree (Red)'
    UNION ALL SELECT 499188, 15, 'Greench''s Returned Present - Miniature Winter Veil Tree (Green)'
    UNION ALL SELECT 499189, 15, 'Greench''s Returned Present - Miniature Winter Veil Tree (Gold)'
    UNION ALL SELECT 499190, 15, 'Greench''s Returned Present - Miniature Winter Veil Tree (Blue)'
    UNION ALL SELECT 499191, 15, 'Greench''s Returned Present - Miniature Winter Veil Tree (White)'
    UNION ALL SELECT 6300518, 5, 'Greench''s Returned Present - Illusion: Rune of Razorice'
) AS `n`
WHERE EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = `n`.`Item`);

DELETE FROM `ethereal_bazaar_set_cache` WHERE `cache_item` IN (9426003, 9426004);
INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`)
SELECT `n`.`cache_item`, `n`.`member_item`, `n`.`idx`, 1
FROM (
    SELECT 9426003 AS `cache_item`, 499193 AS `member_item`, 0 AS `idx`
    UNION ALL SELECT 9426003, 499194, 1
    UNION ALL SELECT 9426003, 499195, 2
    UNION ALL SELECT 9426003, 499196, 3
    UNION ALL SELECT 9426003, 499197, 4
    UNION ALL SELECT 9426004, 499198, 0
    UNION ALL SELECT 9426004, 499199, 1
    UNION ALL SELECT 9426004, 499200, 2
    UNION ALL SELECT 9426004, 499201, 3
) AS `n`
WHERE EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = `n`.`cache_item`)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = `n`.`member_item`);
