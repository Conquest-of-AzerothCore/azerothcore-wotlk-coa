-- EX creature_loot gives each chief one ordinary, ungrouped fragment per kill.
-- Check each chief independently. Leave an existing drop, custom condition or shared loot table alone.
INSERT IGNORE INTO `creature_loot_template`
    (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT `c`.`lootid`, `i`.`entry`, 0, 100, 0, 1, 0, 1, 1,
    CASE `c`.`entry`
        WHEN 9462 THEN 'Rod of Ursol - Chieftain Bloodmaw - Carved Fang'
        WHEN 10738 THEN 'Rod of Ursol - High Chief Winterfall - Inscribed Claw'
    END
FROM `creature_template` AS `c`
INNER JOIN `item_template` AS `i` ON
    (`c`.`entry` = 9462 AND `c`.`name` = 'Chieftain Bloodmaw' AND `c`.`rank` = 0
        AND `c`.`minlevel` = 56 AND `c`.`maxlevel` = 56 AND `i`.`entry` = 355108 AND `i`.`name` = 'Carved Fang')
    OR (`c`.`entry` = 10738 AND `c`.`name` = 'High Chief Winterfall' AND `c`.`rank` = 1
        AND `c`.`minlevel` = 59 AND `c`.`maxlevel` = 59 AND `i`.`entry` = 355110 AND `i`.`name` = 'Inscribed Claw')
LEFT JOIN `creature_template` AS `other` ON `other`.`lootid` = `c`.`lootid` AND `other`.`entry` <> `c`.`entry`
LEFT JOIN `creature_loot_template` AS `l` ON `l`.`Entry` = `c`.`lootid` AND `l`.`Item` = `i`.`entry`
LEFT JOIN `conditions` AS `k` ON `k`.`SourceTypeOrReferenceId` = 1
    AND `k`.`SourceGroup` = `c`.`lootid` AND `k`.`SourceEntry` = `i`.`entry`
WHERE `c`.`lootid` = `c`.`entry` AND `other`.`entry` IS NULL AND `l`.`Entry` IS NULL AND `k`.`SourceGroup` IS NULL
    AND `i`.`class` = 15 AND `i`.`subclass` = 0 AND `i`.`Quality` = 1 AND `i`.`bonding` = 1
    AND `i`.`Flags` = 0 AND `i`.`FlagsExtra` = 8192 AND `i`.`startquest` = 0
    AND `i`.`maxcount` = 0 AND `i`.`stackable` = 1
    AND NOT EXISTS (SELECT 1 FROM `reference_loot_template` AS `r` WHERE `r`.`Item` = `i`.`entry`);
