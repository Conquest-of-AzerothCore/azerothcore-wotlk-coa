-- Backfill DisenchantID on Classic (RequiredLevel <= 60) Bloodforged weapons and armor that already carry
-- RequiredDisenchantSkill >= 0 but missed rev_20261010_99 because no stock donor existed at or below their
-- item level for the same slot (for example, 97 level-60 ilvl 61-74 catalogue epics in legs, back, main-hand,
-- off-hand, thrown and relic slots). Uses the standard Classic disenchant brackets by quality and item level;
-- excludes gold-vendor items and the placeholder Art Template entry 6054774.
UPDATE `item_template` AS `it`
SET `it`.`DisenchantID` = CASE
    WHEN `it`.`Quality` = 2 AND `it`.`class` = 2 AND `it`.`ItemLevel` <= 15 THEN 21
    WHEN `it`.`Quality` = 3 AND `it`.`ItemLevel` BETWEEN 1 AND 25 THEN 41
    WHEN `it`.`Quality` = 3 AND `it`.`ItemLevel` BETWEEN 26 AND 30 THEN 42
    WHEN `it`.`Quality` = 3 AND `it`.`ItemLevel` BETWEEN 31 AND 35 THEN 43
    WHEN `it`.`Quality` = 3 AND `it`.`ItemLevel` BETWEEN 36 AND 40 THEN 44
    WHEN `it`.`Quality` = 3 AND `it`.`ItemLevel` BETWEEN 41 AND 45 THEN 45
    WHEN `it`.`Quality` = 3 AND `it`.`ItemLevel` BETWEEN 46 AND 50 THEN 46
    WHEN `it`.`Quality` = 3 AND `it`.`ItemLevel` BETWEEN 51 AND 55 THEN 47
    WHEN `it`.`Quality` = 3 AND `it`.`ItemLevel` BETWEEN 56 AND 65 THEN 48
    WHEN `it`.`Quality` = 3 AND `it`.`ItemLevel` BETWEEN 66 AND 80 THEN 49
    WHEN `it`.`Quality` = 3 AND `it`.`ItemLevel` BETWEEN 81 AND 92 THEN 50
    WHEN `it`.`Quality` = 4 AND `it`.`ItemLevel` BETWEEN 1 AND 45 THEN 61
    WHEN `it`.`Quality` = 4 AND `it`.`ItemLevel` BETWEEN 46 AND 50 THEN 62
    WHEN `it`.`Quality` = 4 AND `it`.`ItemLevel` BETWEEN 51 AND 55 THEN 63
    WHEN `it`.`Quality` = 4 AND `it`.`ItemLevel` BETWEEN 56 AND 60 THEN 64
    WHEN `it`.`Quality` = 4 AND `it`.`ItemLevel` BETWEEN 61 AND 92 THEN 65
    ELSE 0
END
WHERE `it`.`entry` >= 6000000
    AND `it`.`name` LIKE 'Bloodforged %'
    AND `it`.`entry` <> 6054774
    AND `it`.`class` IN (2, 4)
    AND `it`.`InventoryType` NOT IN (0, 4, 18, 19)
    AND `it`.`RequiredLevel` <= 60
    AND `it`.`Quality` BETWEEN 2 AND 4
    AND `it`.`DisenchantID` = 0
    AND `it`.`RequiredDisenchantSkill` >= 0
    AND `it`.`startquest` = 0
    AND `it`.`ScalingStatDistribution` = 0
    AND `it`.`ItemLevel` BETWEEN 1 AND 92
    AND NOT EXISTS (
        SELECT 1 FROM `npc_vendor` AS `nv`
        WHERE `nv`.`item` = `it`.`entry` AND `nv`.`ExtendedCost` = 0
    )
    AND NOT EXISTS (
        SELECT 1 FROM `game_event_npc_vendor` AS `gnv`
        WHERE `gnv`.`item` = `it`.`entry` AND `gnv`.`ExtendedCost` = 0
    );
