-- #15255: the Pale Reach reward weapons and armour (rev_20261009_66) reached existing databases after the
-- DisenchantID backfill (rev_20261010_99) had already run there, so they kept DisenchantID 0 and Disenchant refused
-- them. Re-run the backfill's bracket choice for those entries only; rows that already have a bracket are untouched.
DROP TEMPORARY TABLE IF EXISTS `_coa_disenchant_donors_pale_reach_v1`;
CREATE TEMPORARY TABLE `_coa_disenchant_donors_pale_reach_v1` (
    `class` INT UNSIGNED NOT NULL,
    `subclass` INT NOT NULL,
    `slot` INT UNSIGNED NOT NULL,
    `Quality` INT UNSIGNED NOT NULL,
    `ItemLevel` INT UNSIGNED NOT NULL,
    `DisenchantID` INT UNSIGNED NOT NULL,
    `RequiredDisenchantSkill` INT NOT NULL,
    `donors` INT UNSIGNED NOT NULL,
    PRIMARY KEY (`class`, `subclass`, `slot`, `Quality`, `ItemLevel`, `DisenchantID`, `RequiredDisenchantSkill`)
) ENGINE=InnoDB;
DELETE FROM `_coa_disenchant_donors_pale_reach_v1`;
INSERT INTO `_coa_disenchant_donors_pale_reach_v1`
    (`class`, `subclass`, `slot`, `Quality`, `ItemLevel`, `DisenchantID`, `RequiredDisenchantSkill`, `donors`)
SELECT `donor`.`class`, `donor`.`subclass`, `donor`.`slot`, `donor`.`Quality`, `donor`.`ItemLevel`,
    `donor`.`DisenchantID`, `donor`.`RequiredDisenchantSkill`, COUNT(*)
FROM (
    SELECT `class`, `subclass`, IF(`InventoryType` = 20, 5, `InventoryType`) AS `slot`, `Quality`, `ItemLevel`,
        `DisenchantID`, `RequiredDisenchantSkill`
    FROM `item_template`
    WHERE `entry` < 60000 AND `DisenchantID` <> 0 AND `RequiredDisenchantSkill` >= 0
        AND `class` IN (2, 4) AND `Quality` <= 5 AND `InventoryType` NOT IN (0, 4, 19) AND `ItemLevel` > 0
        AND `ScalingStatDistribution` = 0 AND `startquest` = 0
    UNION ALL
    SELECT `class`, -1, IF(`InventoryType` = 20, 5, `InventoryType`), `Quality`, `ItemLevel`,
        `DisenchantID`, `RequiredDisenchantSkill`
    FROM `item_template`
    WHERE `entry` < 60000 AND `DisenchantID` <> 0 AND `RequiredDisenchantSkill` >= 0
        AND `class` IN (2, 4) AND `Quality` <= 5 AND `InventoryType` NOT IN (0, 4, 19) AND `ItemLevel` > 0
        AND `ScalingStatDistribution` = 0 AND `startquest` = 0
) AS `donor`
GROUP BY `donor`.`class`, `donor`.`subclass`, `donor`.`slot`, `donor`.`Quality`, `donor`.`ItemLevel`,
    `donor`.`DisenchantID`, `donor`.`RequiredDisenchantSkill`;

DROP TEMPORARY TABLE IF EXISTS `_coa_disenchant_brackets_pale_reach_v1`;
CREATE TEMPORARY TABLE `_coa_disenchant_brackets_pale_reach_v1` (
    `class` INT UNSIGNED NOT NULL,
    `subclass` INT NOT NULL,
    `slot` INT UNSIGNED NOT NULL,
    `Quality` INT UNSIGNED NOT NULL,
    `ItemLevel` INT UNSIGNED NOT NULL,
    `DisenchantID` INT UNSIGNED NOT NULL,
    PRIMARY KEY (`class`, `subclass`, `slot`, `Quality`, `ItemLevel`)
) ENGINE=InnoDB;
DELETE FROM `_coa_disenchant_brackets_pale_reach_v1`;
INSERT INTO `_coa_disenchant_brackets_pale_reach_v1` (`class`, `subclass`, `slot`, `Quality`, `ItemLevel`, `DisenchantID`)
SELECT `class`, `subclass`, `slot`, `Quality`, `ItemLevel`, `DisenchantID`
FROM (
    SELECT `class`, `subclass`, `slot`, `Quality`, `ItemLevel`, `DisenchantID`,
        ROW_NUMBER() OVER (PARTITION BY `class`, `subclass`, `slot`, `Quality`, `ItemLevel`
            ORDER BY `donors` DESC, `DisenchantID`, `RequiredDisenchantSkill`) AS `choice`
    FROM `_coa_disenchant_donors_pale_reach_v1`
) AS `ranked`
WHERE `choice` = 1;

DROP TEMPORARY TABLE IF EXISTS `_coa_disenchant_targets_pale_reach_v1`;
CREATE TEMPORARY TABLE `_coa_disenchant_targets_pale_reach_v1` (
    `entry` INT UNSIGNED NOT NULL PRIMARY KEY,
    `class` INT UNSIGNED NOT NULL,
    `subclass` INT NOT NULL,
    `slot` INT UNSIGNED NOT NULL,
    `Quality` INT UNSIGNED NOT NULL,
    `ItemLevel` INT UNSIGNED NOT NULL,
    `subclassLevel` INT UNSIGNED DEFAULT NULL,
    `slotLevel` INT UNSIGNED DEFAULT NULL
) ENGINE=InnoDB;
DELETE FROM `_coa_disenchant_targets_pale_reach_v1`;
INSERT INTO `_coa_disenchant_targets_pale_reach_v1` (`entry`, `class`, `subclass`, `slot`, `Quality`, `ItemLevel`)
SELECT `entry`, `class`, `subclass`, IF(`InventoryType` = 20, 5, `InventoryType`), `Quality`, `ItemLevel`
FROM `item_template`
WHERE `entry` IN (559970, 559972, 559974, 559975, 559976, 559977, 559978, 559979, 559980, 559981, 559982, 559983,
    559984, 559985, 559986, 559987, 559989, 559990, 559991, 559992, 559994, 559995, 559996, 559997, 559998, 560135,
    560138, 560139, 560140, 560141, 560142, 560143, 560144, 560145, 560146, 560147, 560148, 560150, 560151, 560152,
    560153, 560154, 560155, 560156, 560157, 560158, 560159, 560160, 560161, 560162, 560163, 560164, 560165, 560167,
    560169, 560170, 560171, 560172, 560173, 560175, 560177, 560178, 560180, 560181, 560182, 560183, 560184, 560185,
    560186, 2587501)
    AND `DisenchantID` = 0 AND `RequiredDisenchantSkill` >= 0
    AND `class` IN (2, 4) AND `Quality` BETWEEN 2 AND 4 AND `InventoryType` NOT IN (0, 4, 19) AND `ItemLevel` > 0
    AND `ScalingStatDistribution` = 0 AND `startquest` = 0;

DELETE `target`
FROM `_coa_disenchant_targets_pale_reach_v1` AS `target`
INNER JOIN (
    SELECT `item` FROM `npc_vendor` WHERE `ExtendedCost` = 0
    UNION
    SELECT `item` FROM `game_event_npc_vendor` WHERE `ExtendedCost` = 0
) AS `goldVendor` ON `goldVendor`.`item` = `target`.`entry`;

UPDATE `_coa_disenchant_targets_pale_reach_v1` AS `target`
SET `target`.`subclassLevel` = (
    SELECT `bracket`.`ItemLevel`
    FROM `_coa_disenchant_brackets_pale_reach_v1` AS `bracket`
    WHERE `bracket`.`class` = `target`.`class` AND `bracket`.`subclass` = `target`.`subclass`
        AND `bracket`.`slot` = `target`.`slot` AND `bracket`.`Quality` = `target`.`Quality`
        AND `bracket`.`ItemLevel` <= `target`.`ItemLevel`
    ORDER BY `bracket`.`ItemLevel` DESC
    LIMIT 1);

UPDATE `_coa_disenchant_targets_pale_reach_v1` AS `target`
SET `target`.`slotLevel` = (
    SELECT `bracket`.`ItemLevel`
    FROM `_coa_disenchant_brackets_pale_reach_v1` AS `bracket`
    WHERE `bracket`.`class` = `target`.`class` AND `bracket`.`subclass` = -1
        AND `bracket`.`slot` = `target`.`slot` AND `bracket`.`Quality` = `target`.`Quality`
        AND `bracket`.`ItemLevel` <= `target`.`ItemLevel`
    ORDER BY `bracket`.`ItemLevel` DESC
    LIMIT 1);

UPDATE `_coa_disenchant_targets_pale_reach_v1`
SET `subclassLevel` = IF(`subclassLevel` IS NULL, 0, `subclassLevel`),
    `slotLevel` = IF(`slotLevel` IS NULL, 0, `slotLevel`);

UPDATE `item_template` AS `item`
INNER JOIN `_coa_disenchant_targets_pale_reach_v1` AS `target` ON `target`.`entry` = `item`.`entry`
INNER JOIN `_coa_disenchant_brackets_pale_reach_v1` AS `bracket` ON `bracket`.`class` = `target`.`class`
    AND `bracket`.`subclass` = IF(`target`.`slotLevel` > `target`.`subclassLevel`, -1, `target`.`subclass`)
    AND `bracket`.`slot` = `target`.`slot` AND `bracket`.`Quality` = `target`.`Quality`
    AND `bracket`.`ItemLevel` = GREATEST(`target`.`slotLevel`, `target`.`subclassLevel`)
SET `item`.`DisenchantID` = `bracket`.`DisenchantID`
WHERE `item`.`DisenchantID` = 0;

DROP TEMPORARY TABLE IF EXISTS `_coa_disenchant_targets_pale_reach_v1`;
DROP TEMPORARY TABLE IF EXISTS `_coa_disenchant_brackets_pale_reach_v1`;
DROP TEMPORARY TABLE IF EXISTS `_coa_disenchant_donors_pale_reach_v1`;
